#ifndef FOX_STR_ARDUINO_H
#define FOX_STR_ARDUINO_H

#include <Arduino.h>
#include <vector>
#include <stdint.h>
#include <limits.h>
#include <type_traits>
#include <math.h>
#include <stdlib.h>
#include <errno.h>

// A large invalid size must not exhaust the ESP heap. Override before inclusion
// if necessary; the platform's int/unsigned int bounds still apply.
#ifndef FOX_STR_MAX_LENGTH
#define FOX_STR_MAX_LENGTH 32767UL
#endif

namespace fox {
inline bool is_fox_space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

namespace detail {
inline bool validSize(uint64_t n) {
    return n <= static_cast<uint64_t>(FOX_STR_MAX_LENGTH) && n < static_cast<uint64_t>(INT_MAX);
}
inline bool reserve(String& out, uint64_t n) {
    return validSize(n) && (n == 0 || out.reserve(static_cast<unsigned int>(n)));
}
inline bool upper(char c) { return c >= 'A' && c <= 'Z'; }
inline bool lower(char c) { return c >= 'a' && c <= 'z'; }
inline bool digit(char c) { return c >= '0' && c <= '9'; }
inline char toUpper(char c) { return lower(c) ? static_cast<char>(c - 'a' + 'A') : c; }
inline char toLower(char c) { return upper(c) ? static_cast<char>(c - 'A' + 'a') : c; }
inline bool equal(char a, char b, bool ignoreCase) {
    return ignoreCase ? toLower(a) == toLower(b) : a == b;
}
inline bool matches(const String& s, unsigned int pos, const String& needle, bool ignoreCase = false) {
    if (pos > s.length() || needle.length() > s.length() - pos) return false;
    for (unsigned int i = 0; i < needle.length(); ++i)
        if (!equal(s.charAt(pos + i), needle.charAt(i), ignoreCase)) return false;
    return true;
}
inline bool appendString(String& out, const String& s) { return !s.length() || out.concat(s); }
inline bool appendRange(String& out, const String& s, unsigned int begin, unsigned int end) {
    for (unsigned int i = begin; i < end; ++i)
        if (!out.concat(s.charAt(i))) return false;
    return true;
}
inline bool appendPad(String& out, uint64_t n, const String& pattern) {
    if (pattern.length() == 0) return n == 0;
    for (uint64_t i = 0; i < n; ++i)
        if (!out.concat(pattern.charAt(static_cast<unsigned int>(i % pattern.length())))) return false;
    return true;
}
inline unsigned int findNth(const String& needle, const String& s, int64_t nth, bool ignoreCase, bool reverse) {
    const unsigned int n = needle.length(), len = s.length();
    if (nth <= 0 || n == 0 || n > len) return 0;
    if (!reverse) {
        for (unsigned int i = 0; i <= len - n;) {
            if (matches(s, i, needle, ignoreCase)) {
                if (--nth == 0) return i + 1;
                i += n;
            } else ++i;
        }
    } else {
        unsigned int i = len - n;
        for (;;) {
            if (matches(s, i, needle, ignoreCase)) {
                if (--nth == 0) return i + 1;
                if (i < n) break;
                i -= n;
            } else {
                if (i == 0) break;
                --i;
            }
        }
    }
    return 0;
}
inline int hexDigit(char c) {
    if (digit(c)) return c - '0';
    c = toUpper(c);
    return c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
}
inline bool properBoundary(char c) { return is_fox_space(c) || c == '-' || c == '_'; }
// Return 1=upper, 2=lower, 3=proper, 0=mixed or no letters.
inline int caseStyle(const String& s, unsigned int begin, unsigned int end) {
    bool allUpper = true, allLower = true, proper = true, newWord = true, hasLetter = false;
    for (unsigned int i = begin; i < end; ++i) {
        char c = s.charAt(i);
        if (upper(c) || lower(c)) {
            hasLetter = true;
            allUpper &= upper(c);
            allLower &= lower(c);
            proper &= newWord ? upper(c) : lower(c);
            newWord = false;
        } else newWord = properBoundary(c);
    }
    if (!hasLetter) return 0;
    return allUpper ? 1 : allLower ? 2 : proper ? 3 : 0;
}
inline bool appendCase(String& out, const String& s, int style) {
    bool newWord = true;
    for (unsigned int i = 0; i < s.length(); ++i) {
        char c = s.charAt(i);
        if (style == 1) c = toUpper(c);
        else if (style == 2) c = toLower(c);
        else if (style == 3) {
            if (upper(c) || lower(c)) {
                c = newWord ? toUpper(c) : toLower(c);
                newWord = false;
            } else newWord = properBoundary(c);
        }
        if (!out.concat(c)) return false;
    }
    return true;
}
inline String unsignedDigits(uint64_t value, unsigned int base) {
    const char* digits = "0123456789ABCDEF";
    char buf[21]; // 20 decimal digits for uint64_t, plus terminator
    char* p = buf + sizeof(buf) - 1;
    *p = '\0';
    do { *--p = digits[value % base]; value /= base; } while (value);
    return String(p);
}
} // namespace detail

// Vágás és igazítás (byte-based; ASCII whitespace).
inline unsigned int LEN(const String& s) { return s.length(); }
inline String LTRIM(const String& s) {
    unsigned int i = 0;
    while (i < s.length() && is_fox_space(s.charAt(i))) ++i;
    return s.substring(i);
}
inline String RTRIM(const String& s) {
    unsigned int end = s.length();
    while (end && is_fox_space(s.charAt(end - 1))) --end;
    return s.substring(0, end);
}
inline String TRIM(const String& s) { return RTRIM(s); }
inline String ALLTRIM(const String& s) {
    unsigned int begin = 0, end = s.length();
    while (begin < end && is_fox_space(s.charAt(begin))) ++begin;
    while (end > begin && is_fox_space(s.charAt(end - 1))) --end;
    return s.substring(begin, end);
}
// Optional exact trim pattern(s): remove repeated matching strings, not a set of bytes.
inline String LTRIM(const String& s, int flags, const String& pattern) {
    unsigned int begin = 0, n = pattern.length();
    if (!n) return s;
    while (detail::matches(s, begin, pattern, flags == 1)) begin += n;
    return s.substring(begin);
}
inline String RTRIM(const String& s, int flags, const String& pattern) {
    unsigned int end = s.length(), n = pattern.length();
    if (!n) return s;
    while (end >= n && detail::matches(s, end - n, pattern, flags == 1)) end -= n;
    return s.substring(0, end);
}
inline String TRIM(const String& s, int flags, const String& pattern) { return RTRIM(s, flags, pattern); }
inline String ALLTRIM(const String& s, int flags, const String& pattern) {
    return RTRIM(LTRIM(s, flags, pattern), flags, pattern);
}
inline String LEFT(const String& s, int64_t n) {
    if (n <= 0) return "";
    return n >= s.length() ? s : s.substring(0, static_cast<unsigned int>(n));
}
inline String RIGHT(const String& s, int64_t n) {
    if (n <= 0) return "";
    return n >= s.length() ? s : s.substring(s.length() - static_cast<unsigned int>(n));
}
inline String SUBSTR(const String& s, int64_t start, int64_t count = -1) {
    if (start <= 0 || start > s.length() || count < -1) return "";
    unsigned int idx = static_cast<unsigned int>(start - 1), remaining = s.length() - idx;
    unsigned int n = count == -1 || count >= remaining ? remaining : static_cast<unsigned int>(count);
    return s.substring(idx, idx + n);
}

// Keresés, 1-es bázis, nem átfedő találatok.
inline unsigned int AT(const String& needle, const String& haystack, int64_t occurrence = 1) {
    return detail::findNth(needle, haystack, occurrence, false, false);
}
inline unsigned int ATC(const String& needle, const String& haystack, int64_t occurrence = 1) {
    return detail::findNth(needle, haystack, occurrence, true, false);
}
inline unsigned int RAT(const String& needle, const String& haystack, int64_t occurrence = 1) {
    return detail::findNth(needle, haystack, occurrence, false, true);
}
inline unsigned int OCCURS(const String& needle, const String& haystack) {
    unsigned int n = needle.length(), len = haystack.length(), count = 0;
    if (!n || n > len) return 0;
    for (unsigned int i = 0; i <= len - n;) {
        if (detail::matches(haystack, i, needle)) { ++count; i += n; }
        else ++i;
    }
    return count;
}
inline bool STARTSWITH(const String& s, const String& prefix, bool ignoreCase = false) {
    return detail::matches(s, 0, prefix, ignoreCase);
}
inline bool ENDSWITH(const String& s, const String& suffix, bool ignoreCase = false) {
    return suffix.length() <= s.length() && detail::matches(s, s.length() - suffix.length(), suffix, ignoreCase);
}
inline bool CONTAINS(const String& s, const String& needle, bool ignoreCase = false) {
    return needle.length() == 0 || detail::findNth(needle, s, 1, ignoreCase, false) != 0;
}

// FoxPro flags: 1 = case-insensitive, 2 = adapt replacement case, 3 = both.
// Two passes over the original data: no overlapping or re-matching replacement text.
inline String STRTRAN(const String& s, const String& from, const String& to = "",
                      int64_t start = 1, int64_t count = -1, int flags = 0) {
    if (start == -1) start = 1;
    if (flags == -1) flags = 0;
    unsigned int n = from.length(), len = s.length();
    if (!n || n > len || start <= 0 || count == 0 || count < -1 || flags < 0 || flags > 3) return s;
    bool ignoreCase = (flags & 1) != 0;
    uint64_t finalSize = len;
    int64_t seen = 0, replaced = 0;
    for (unsigned int i = 0; i <= len - n;) {
        if (detail::matches(s, i, from, ignoreCase)) {
            if (++seen >= start && (count == -1 || replaced < count)) {
                ++replaced;
                finalSize = finalSize - n + to.length();
                if (!detail::validSize(finalSize) && to.length() >= n) return "";
            }
            i += n;
        } else ++i;
    }
    if (!replaced) return s;
    String result;
    if (!detail::reserve(result, finalSize)) return "";
    seen = replaced = 0;
    for (unsigned int i = 0; i < len;) {
        if (detail::matches(s, i, from, ignoreCase)) {
            if (++seen >= start && (count == -1 || replaced < count)) {
                ++replaced;
                int style = (flags & 2) ? detail::caseStyle(s, i, i + n) : 0;
                if (!detail::appendCase(result, to, style)) return "";
            } else if (!detail::appendRange(result, s, i, i + n)) return "";
            i += n;
        } else if (!result.concat(s.charAt(i++))) return "";
    }
    return result;
}
inline String CHRTRAN(const String& s, const String& search_chars, const String& replace_chars) {
    if (search_chars.length() == 0 || s.length() == 0) return s;
    String result;
    if (!detail::reserve(result, s.length())) return "";
    for (unsigned int i = 0; i < s.length(); ++i) {
        char c = s.charAt(i);
        int idx = search_chars.indexOf(c);
        if (idx >= 0) {
            if (static_cast<unsigned int>(idx) >= replace_chars.length()) continue;
            c = replace_chars.charAt(idx);
        }
        if (!result.concat(c)) return "";
    }
    return result;
}
inline String STUFF(const String& s, int64_t start, int64_t delete_count, const String& insert_str) {
    if (start < 0 || delete_count < 0) return "";
    if (start == 0) start = 1; // legacy v1.0 convention
    unsigned int len = s.length();
    unsigned int idx = start - 1 >= len ? len : static_cast<unsigned int>(start - 1);
    unsigned int remaining = len - idx;
    unsigned int tail = idx + (delete_count >= remaining ? remaining : static_cast<unsigned int>(delete_count));
    String result;
    if (!detail::reserve(result, static_cast<uint64_t>(idx) + insert_str.length() + len - tail)) return "";
    if (!detail::appendRange(result, s, 0, idx) || !detail::appendString(result, insert_str) ||
        !detail::appendRange(result, s, tail, len)) return "";
    return result;
}
inline String STREXTRACT(const String& s, const String& begin, const String& end = "",
                         int64_t occurrence = 1, int flags = 0) {
    if (occurrence <= 0 || flags < 0 || flags > 7) return "";
    bool ignoreCase = (flags & 1) != 0;
    unsigned int pos = begin.length() ? detail::findNth(begin, s, occurrence, ignoreCase, false) : 1;
    if (!pos || (!begin.length() && occurrence != 1)) return "";
    unsigned int from = pos - 1 + begin.length(), till = s.length();
    bool foundEnd = false;
    if (end.length() && end.length() <= s.length() - from) {
        for (unsigned int i = from; i <= s.length() - end.length(); ++i) {
            if (detail::matches(s, i, end, ignoreCase)) { till = i; foundEnd = true; break; }
        }
    }
    if (end.length() && !foundEnd && !(flags & 2)) return "";
    if (flags & 4) {
        from = pos - 1;
        if (foundEnd) till += end.length();
    }
    return s.substring(from, till);
}

// ASCII case transformations: UTF-8 bytes are not case-folded.
inline String UPPER(String s) {
    for (unsigned int i = 0; i < s.length(); ++i) s.setCharAt(i, detail::toUpper(s.charAt(i)));
    return s;
}
inline String LOWER(String s) {
    for (unsigned int i = 0; i < s.length(); ++i) s.setCharAt(i, detail::toLower(s.charAt(i)));
    return s;
}
inline String PROPER(String s) {
    bool newWord = true;
    for (unsigned int i = 0; i < s.length(); ++i) {
        char c = s.charAt(i);
        if (detail::upper(c) || detail::lower(c)) {
            s.setCharAt(i, newWord ? detail::toUpper(c) : detail::toLower(c));
            newWord = false;
        } else newWord = detail::properBoundary(c);
    }
    return s;
}
inline String REVERSE(const String& s) {
    String result;
    if (!detail::reserve(result, s.length())) return "";
    for (unsigned int i = s.length(); i > 0; --i) if (!result.concat(s.charAt(i - 1))) return "";
    return result;
}
inline unsigned int ASC(const String& s) { return s.length() ? static_cast<unsigned char>(s.charAt(0)) : 0; }
inline String CHR(int64_t code) {
    // Embedded NUL is not portable across Arduino String implementations.
    if (code <= 0 || code > 255) return "";
    String result;
    if (!result.concat(static_cast<char>(code))) return "";
    return result;
}

// Ismétlés és kitöltés.
inline String REPLICATE(const String& s, int64_t n) {
    if (n <= 0 || !s.length() || !detail::validSize(static_cast<uint64_t>(n)) ||
        static_cast<uint64_t>(n) > static_cast<uint64_t>(FOX_STR_MAX_LENGTH) / s.length()) return "";
    String result;
    if (!detail::reserve(result, static_cast<uint64_t>(s.length()) * n)) return "";
    for (int64_t i = 0; i < n; ++i) if (!result.concat(s)) return "";
    return result;
}
inline String SPACE(int64_t n) { return REPLICATE(" ", n); }
namespace detail {
inline String pad(const String& s, int64_t n, const String& pattern, int mode) {
    if (n <= 0 || !validSize(static_cast<uint64_t>(n))) return "";
    if (n <= s.length()) return s.substring(0, static_cast<unsigned int>(n));
    uint64_t extra = n - s.length(), left = mode == 0 ? extra : mode == 1 ? 0 : extra / 2;
    String result;
    if (!reserve(result, n) || !appendPad(result, left, pattern) ||
        !appendString(result, s) || !appendPad(result, extra - left, pattern)) return "";
    return result;
}
}
inline String PADL(const String& s, int64_t n, const String& pattern) { return detail::pad(s, n, pattern, 0); }
inline String PADR(const String& s, int64_t n, const String& pattern) { return detail::pad(s, n, pattern, 1); }
inline String PADC(const String& s, int64_t n, const String& pattern) { return detail::pad(s, n, pattern, 2); }
inline String PADL(const String& s, int64_t n, char pad = ' ') { return PADL(s, n, CHR(static_cast<unsigned char>(pad))); }
inline String PADR(const String& s, int64_t n, char pad = ' ') { return PADR(s, n, CHR(static_cast<unsigned char>(pad))); }
inline String PADC(const String& s, int64_t n, char pad = ' ') { return PADC(s, n, CHR(static_cast<unsigned char>(pad))); }

// Számkonverzió: integer overload keeps all 64 bits, no conversion to double.
inline String STR(double num, int64_t length = 10, int decimals = 0) {
    if (length <= 0 || !detail::validSize(static_cast<uint64_t>(length))) return "";
    if (decimals < 0 || decimals > 18 || !isfinite(num) || decimals >= length)
        return REPLICATE("*", length);
    String s = ALLTRIM(String(num, static_cast<unsigned int>(decimals)));
    if (!s.length() || s == "nan" || s == "inf" || s == "-inf" || s.length() > length)
        return REPLICATE("*", length);
    return PADL(s, length);
}
template <typename T>
inline typename std::enable_if<std::is_integral<T>::value, String>::type
STR(T num, int64_t length = 10, int decimals = 0) {
    if (length <= 0 || !detail::validSize(static_cast<uint64_t>(length))) return "";
    if (decimals < 0 || decimals > 18 || decimals >= length) return REPLICATE("*", length);
    bool negative = std::is_signed<T>::value && num < 0;
    uint64_t value = static_cast<uint64_t>(num);
    if (negative) value = uint64_t(0) - value; // works for INT64_MIN
    String digits = detail::unsignedDigits(value, 10);
    if (!digits.length()) return "";
    uint64_t needed = digits.length() + (negative ? 1 : 0) + (decimals ? decimals + 1 : 0);
    if (needed > static_cast<uint64_t>(length)) return REPLICATE("*", length);
    String result;
    if (!detail::reserve(result, length) || !detail::appendPad(result, length - needed, " ")) return "";
    if (negative && !result.concat('-')) return "";
    if (!result.concat(digits)) return "";
    if (decimals && (!result.concat('.') || !detail::appendPad(result, decimals, "0"))) return "";
    return result;
}
template <typename T>
inline String STRZERO(T num, int64_t length = 10, int decimals = 0) {
    String s = STR(num, length, decimals);
    if (!s.length() || s.charAt(0) == '*') return s;
    unsigned int i = 0;
    while (i < s.length() && s.charAt(i) == ' ') { s.setCharAt(i, '0'); ++i; }
    if (i < s.length() && s.charAt(i) == '-' && i > 0) {
        s.setCharAt(i, '0'); s.setCharAt(0, '-');
    }
    return s;
}
// Deliberately limited numeric picture: 9s and one optional decimal point.
template <typename T>
inline String TRANSFORM(T num, const String& picture) {
    unsigned int decimals = 0;
    bool point = false;
    if (!picture.length() || picture.charAt(0) != '9') return "";
    for (unsigned int i = 0; i < picture.length(); ++i) {
        char c = picture.charAt(i);
        if (c == '.' && !point) point = true;
        else if (c == '9') { if (point) ++decimals; }
        else return "";
    }
    if ((point && !decimals) || decimals > 18) return "";
    return STR(num, picture.length(), static_cast<int>(decimals));
}
inline double VAL(const String& s) { return s.toDouble(); }
inline bool EMPTY(const String& s) {
    for (unsigned int i = 0; i < s.length(); ++i) if (!is_fox_space(s.charAt(i))) return false;
    return true;
}
inline bool ISDIGIT(const String& s) { return s.length() && detail::digit(s.charAt(0)); }
inline bool ISALPHA(const String& s) { return s.length() && (detail::upper(s.charAt(0)) || detail::lower(s.charAt(0))); }
inline bool ISUPPER(const String& s) { return s.length() && detail::upper(s.charAt(0)); }
inline bool ISLOWER(const String& s) { return s.length() && detail::lower(s.charAt(0)); }
// Strict decimal syntax, optional sign/exponent and surrounding ASCII whitespace.
inline bool ISNUMERIC(const String& s) {
    unsigned int i = 0, len = s.length();
    while (i < len && is_fox_space(s.charAt(i))) ++i;
    if (i < len && (s.charAt(i) == '+' || s.charAt(i) == '-')) ++i;
    bool digits = false;
    while (i < len && detail::digit(s.charAt(i))) { digits = true; ++i; }
    if (i < len && s.charAt(i) == '.') {
        ++i;
        while (i < len && detail::digit(s.charAt(i))) { digits = true; ++i; }
    }
    if (!digits) return false;
    if (i < len && (s.charAt(i) == 'e' || s.charAt(i) == 'E')) {
        ++i;
        if (i < len && (s.charAt(i) == '+' || s.charAt(i) == '-')) ++i;
        unsigned int start = i;
        while (i < len && detail::digit(s.charAt(i))) ++i;
        if (i == start) return false;
    }
    while (i < len && is_fox_space(s.charAt(i))) ++i;
    if (i != len) return false;
    errno = 0;
    double value = strtod(s.c_str(), nullptr);
    return errno != ERANGE && isfinite(value);
}
// Wildcard matching (no recursion or allocations). '*' = zero or more bytes, '?' = one.
inline bool LIKE(const String& pattern, const String& s, bool ignoreCase = false) {
    unsigned int p = 0, i = 0, star = 0, retry = 0;
    bool hasStar = false;
    while (i < s.length()) {
        if (p < pattern.length() && pattern.charAt(p) == '*') { star = p++; retry = i; hasStar = true; }
        else if (p < pattern.length() && (pattern.charAt(p) == '?' || detail::equal(pattern.charAt(p), s.charAt(i), ignoreCase))) {
            ++p; ++i;
        } else if (hasStar) { p = star + 1; i = ++retry; }
        else return false;
    }
    while (p < pattern.length() && pattern.charAt(p) == '*') ++p;
    return p == pattern.length();
}

// Szavak: delimiters is a set of separator bytes; adjacent separators are skipped.
inline unsigned int GETWORDCOUNT(const String& s, const String& delimiters = " \t\r\n") {
    unsigned int count = 0, i = 0;
    while (i < s.length()) {
        while (i < s.length() && delimiters.indexOf(s.charAt(i)) >= 0) ++i;
        if (i == s.length()) break;
        ++count;
        while (i < s.length() && delimiters.indexOf(s.charAt(i)) < 0) ++i;
    }
    return count;
}
inline String GETWORDNUM(const String& s, int64_t index, const String& delimiters = " \t\r\n") {
    if (index <= 0) return "";
    unsigned int i = 0;
    while (i < s.length()) {
        while (i < s.length() && delimiters.indexOf(s.charAt(i)) >= 0) ++i;
        if (i == s.length()) break;
        unsigned int start = i;
        while (i < s.length() && delimiters.indexOf(s.charAt(i)) < 0) ++i;
        if (--index == 0) return s.substring(start, i);
    }
    return "";
}
// Fields: literal delimiter, including empty fields; GETFIELD allocates no vector.
inline String GETFIELD(const String& s, int64_t index, const String& delimiter = ",") {
    if (index <= 0) return "";
    unsigned int n = delimiter.length(), from = 0;
    if (!n) return index == 1 ? s : String("");
    for (unsigned int i = 0; i < s.length();) {
        if (detail::matches(s, i, delimiter)) {
            if (--index == 0) return s.substring(from, i);
            i += n; from = i;
        } else ++i;
    }
    return index == 1 ? s.substring(from) : String("");
}
inline std::vector<String> SPLIT(const String& s, const String& delimiter = ",") {
    std::vector<String> result;
    if (!s.length() || !detail::validSize(s.length())) return result; // v1.0 empty-input convention
    unsigned int n = delimiter.length(), from = 0;
    if (!n) { result.push_back(s); return result; }
    for (unsigned int i = 0; i < s.length();) {
        if (detail::matches(s, i, delimiter)) {
            result.push_back(s.substring(from, i));
            i += n; from = i;
        } else ++i;
    }
    result.push_back(s.substring(from));
    return result;
}
inline String JOIN(const std::vector<String>& items, const String& delimiter = ",") {
    uint64_t total = 0;
    for (size_t i = 0; i < items.size(); ++i) {
        total += items[i].length();
        if (i) total += delimiter.length();
        if (!detail::validSize(total)) return "";
    }
    String result;
    if (!detail::reserve(result, total)) return "";
    for (size_t i = 0; i < items.size(); ++i) {
        if (i && !detail::appendString(result, delimiter)) return "";
        if (!detail::appendString(result, items[i])) return "";
    }
    return result;
}

// IoT konverzió és URL-kezelés.
inline bool HEXTODEC(const String& s, uint64_t& value) {
    unsigned int i = 0, len = s.length();
    while (i < len && is_fox_space(s.charAt(i))) ++i;
    if (len - i >= 2 && s.charAt(i) == '0' && detail::toLower(s.charAt(i+1)) == 'x') i += 2;
    unsigned int start = i;
    uint64_t result = 0;
    while (i < len) {
        int d = detail::hexDigit(s.charAt(i));
        if (d < 0) break;
        if (result > (UINT64_MAX - static_cast<uint64_t>(d)) / 16) return false;
        result = result * 16 + d; ++i;
    }
    if (i == start) return false;
    while (i < len && is_fox_space(s.charAt(i))) ++i;
    if (i != len) return false;
    value = result;
    return true;
}
inline uint64_t HEXTODEC(const String& s) { uint64_t value = 0; HEXTODEC(s, value); return value; }
inline String DECTOHEX(uint64_t num, int64_t width = 0, bool lowercase = false) {
    if (width < 0 || !detail::validSize(static_cast<uint64_t>(width))) return "";
    String s = detail::unsignedDigits(num, 16);
    if (!s.length()) return "";
    if (width > s.length()) s = PADL(s, width, '0');
    return lowercase ? LOWER(s) : s;
}
namespace detail {
inline bool URLSafe(char c) {
    return detail::upper(c) || detail::lower(c) || detail::digit(c) || c == '-' || c == '_' || c == '.' || c == '~';
}
} // namespace detail
inline String URLENCODE(const String& s, bool formMode = false) {
    uint64_t total = 0;
    for (unsigned int i = 0; i < s.length(); ++i) {
        char c = s.charAt(i);
        total += detail::URLSafe(c) || (formMode && c == ' ') ? 1 : 3;
        if (!detail::validSize(total)) return "";
    }
    String result;
    if (!detail::reserve(result, total)) return "";
    const char* hex = "0123456789ABCDEF";
    for (unsigned int i = 0; i < s.length(); ++i) {
        unsigned char c = static_cast<unsigned char>(s.charAt(i));
        if (detail::URLSafe(static_cast<char>(c))) { if (!result.concat(static_cast<char>(c))) return ""; }
        else if (formMode && c == ' ') { if (!result.concat('+')) return ""; }
        else if (!result.concat('%') || !result.concat(hex[c >> 4]) || !result.concat(hex[c & 15])) return "";
    }
    return result;
}
// Strict decoding; rejects malformed % escapes and %00 (not portable in String).
inline bool URLDECODE(const String& s, String& out, bool formMode = false) {
    String result;
    if (!detail::reserve(result, s.length())) return false;
    for (unsigned int i = 0; i < s.length(); ++i) {
        char c = s.charAt(i);
        if (c == '%') {
            if (s.length() - i < 3) return false;
            int hi = detail::hexDigit(s.charAt(i+1)), lo = detail::hexDigit(s.charAt(i+2));
            if (hi < 0 || lo < 0 || (hi == 0 && lo == 0)) return false;
            c = static_cast<char>(hi*16 + lo); i += 2;
        } else if (formMode && c == '+') c = ' ';
        if (!result.concat(c)) return false;
    }
    out = static_cast<String&&>(result);
    return true;
}
inline String URLDECODE(const String& s, bool formMode = false) {
    String result;
    if (!URLDECODE(s, result, formMode)) return "";
    return result;
}

} // namespace fox
#endif // FOX_STR_ARDUINO_H
