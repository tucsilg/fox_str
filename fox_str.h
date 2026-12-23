#ifndef FOX_STR_ARDUINO_H
#define FOX_STR_ARDUINO_H

#include <Arduino.h>
#include <vector>
#include <cctype>

namespace fox {

// --- Segédfüggvények ---
inline bool is_fox_space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// --- Vágás és igazítás ---
inline String LTRIM(const String& s) {
    unsigned int start = 0;
    unsigned int len = s.length();
    while (start < len && is_fox_space(s.charAt(start))) start++;
    if (start == 0) return s;
    return s.substring(start);
}

inline String RTRIM(const String& s) {
    int end = static_cast<int>(s.length()) - 1;
    while (end >= 0 && is_fox_space(s.charAt(end))) end--;
    if (end < 0) return "";
    if (end == static_cast<int>(s.length()) - 1) return s;
    return s.substring(0, end + 1);
}

inline String ALLTRIM(String s) {
    s.trim();
    return s;
}

inline String LEFT(const String& s, unsigned int n) {
    if (n >= s.length()) return s;
    return s.substring(0, n);
}

inline String RIGHT(const String& s, unsigned int n) {
    unsigned int len = s.length();
    if (n >= len) return s;
    return s.substring(len - n);
}

// 1-es bázisú indexelés!
inline String SUBSTR(const String& s, unsigned int start, int count = -1) {
    unsigned int len = s.length();
    if (start == 0 || start > len) return "";
    unsigned int idx = start - 1;
    if (count < 0) return s.substring(idx);
    unsigned int end = idx + static_cast<unsigned int>(count);
    if (end > len) end = len;
    return s.substring(idx, end);
}

// --- Keresés és számlálás ---
// AT() - első előfordulás (1-es bázisú, 0 ha nincs)
inline unsigned int AT(const String& needle, const String& haystack) {
    if (needle.length() == 0) return 0;
    int pos = haystack.indexOf(needle);
    return (pos < 0) ? 0 : static_cast<unsigned int>(pos + 1);
}

// RAT() - utolsó előfordulás jobbról (1-es bázisú, 0 ha nincs)
inline unsigned int RAT(const String& needle, const String& haystack) {
    if (needle.length() == 0) return 0;
    int pos = haystack.lastIndexOf(needle);
    return (pos < 0) ? 0 : static_cast<unsigned int>(pos + 1);
}

// OCCURS() - hányszor szerepel a részszöveg
inline unsigned int OCCURS(const String& needle, const String& haystack) {
    if (needle.length() == 0) return 0;
    unsigned int count = 0;
    int pos = 0;
    while ((pos = haystack.indexOf(needle, pos)) >= 0) {
        count++;
        pos += needle.length();
    }
    return count;
}

// --- Módosítás és csere ---
inline String STRTRAN(String s, const String& from, const String& to) {
    if (from.length() == 0) return s;
    s.replace(from, to);
    return s;
}

// CHRTRAN() - karakterek egyenkénti cseréje/törlése
// Példa: CHRTRAN("A-B.C", "-.", "") -> "ABC"
inline String CHRTRAN(const String& s, const String& search_chars, const String& replace_chars) {
    if (search_chars.length() == 0 || s.length() == 0) return s;
    String result;
    result.reserve(s.length());
    for (unsigned int i = 0; i < s.length(); i++) {
        char c = s.charAt(i);
        int idx = search_chars.indexOf(c);
        if (idx >= 0) {
            if (static_cast<unsigned int>(idx) < replace_chars.length()) {
                result += replace_chars.charAt(idx);
            }
            // Ha nincs megfelelő párja a replace_chars-ban, egyszerűen kimarad (törlődik)
        } else {
            result += c;
        }
    }
    return result;
}

inline String STUFF(const String& s, unsigned int start, unsigned int delete_count, const String& insert_str) {
    unsigned int len = s.length();
    if (start == 0) start = 1;
    unsigned int idx = start - 1;
    if (idx >= len) {
        String res = s;
        res += insert_str;
        return res;
    }
    unsigned int tail_start = idx + delete_count;
    if (tail_start > len) tail_start = len;
    String result;
    result.reserve(idx + insert_str.length() + (len - tail_start));
    result += s.substring(0, idx);
    result += insert_str;
    result += s.substring(tail_start);
    return result;
}

// --- Kis-/nagybetű ---
inline String UPPER(String s) {
    s.toUpperCase();
    return s;
}

inline String LOWER(String s) {
    s.toLowerCase();
    return s;
}

// PROPER() - minden szó első betűje nagy, a többi kicsi
inline String PROPER(String s) {
    bool new_word = true;
    for (unsigned int i = 0; i < s.length(); i++) {
        unsigned char c = static_cast<unsigned char>(s.charAt(i));
        if (std::isalpha(c)) {
            s.setCharAt(i, static_cast<char>(new_word ? std::toupper(c) : std::tolower(c)));
            new_word = false;
        } else {
            new_word = (is_fox_space(c) || c == '-' || c == '_');
        }
    }
    return s;
}

// --- Ismétlés és kitöltés ---
inline String REPLICATE(const String& s, unsigned int n) {
    if (n == 0 || s.length() == 0) return "";
    String result;
    result.reserve(s.length() * n);
    for (unsigned int i = 0; i < n; i++) result += s;
    return result;
}

inline String SPACE(unsigned int n) {
    return REPLICATE(" ", n);
}

inline String PADL(const String& s, unsigned int n, char pad = ' ') {
    unsigned int len = s.length();
    if (len >= n) return s.substring(0, n);
    unsigned int pad_count = n - len;
    String result;
    result.reserve(n);
    for (unsigned int i = 0; i < pad_count; i++) result += pad;
    result += s;
    return result;
}

inline String PADR(const String& s, unsigned int n, char pad = ' ') {
    unsigned int len = s.length();
    if (len >= n) return s.substring(0, n);
    unsigned int pad_count = n - len;
    String result;
    result.reserve(n);
    result += s;
    for (unsigned int i = 0; i < pad_count; i++) result += pad;
    return result;
}

inline String PADC(const String& s, unsigned int n, char pad = ' ') {
    unsigned int len = s.length();
    if (len >= n) return s.substring(0, n);
    unsigned int total_pad = n - len;
    unsigned int left_pad = total_pad / 2;
    unsigned int right_pad = total_pad - left_pad;
    String result;
    result.reserve(n);
    for (unsigned int i = 0; i < left_pad; i++) result += pad;
    result += s;
    for (unsigned int i = 0; i < right_pad; i++) result += pad;
    return result;
}

// --- Szám <-> Szöveg konverzió ---
inline String STR(double num, unsigned int length = 10, unsigned int decimals = 0) {
    String s = String(num, decimals);
    if (s.length() > length) return REPLICATE("*", length);
    return PADL(s, length, ' ');
}

inline String STR(long num, unsigned int length = 10) {
    return STR(static_cast<double>(num), length, 0);
}

inline String STR(int num, unsigned int length = 10) {
    return STR(static_cast<double>(num), length, 0);
}

inline double VAL(const String& s) {
    return s.toDouble();
}

// --- Vizsgálat ---
inline bool EMPTY(const String& s) {
    for (unsigned int i = 0; i < s.length(); i++) {
        if (!is_fox_space(s.charAt(i))) return false;
    }
    return true;
}

inline bool ISDIGIT(const String& s) {
    return s.length() > 0 && std::isdigit(static_cast<unsigned char>(s.charAt(0)));
}

inline bool ISALPHA(const String& s) {
    return s.length() > 0 && std::isalpha(static_cast<unsigned char>(s.charAt(0)));
}

// --- Darabolás ---
inline unsigned int GETWORDCOUNT(const String& s, const String& delimiters = " \t\r\n") {
    unsigned int len = s.length();
    unsigned int count = 0;
    unsigned int i = 0;
    while (i < len) {
        while (i < len && delimiters.indexOf(s.charAt(i)) >= 0) i++;
        if (i >= len) break;
        count++;
        while (i < len && delimiters.indexOf(s.charAt(i)) < 0) i++;
    }
    return count;
}

inline String GETWORDNUM(const String& s, unsigned int index, const String& delimiters = " \t\r\n") {
    if (index == 0 || s.length() == 0) return "";
    unsigned int len = s.length();
    unsigned int current_word = 0;
    unsigned int i = 0;
    while (i < len) {
        while (i < len && delimiters.indexOf(s.charAt(i)) >= 0) i++;
        if (i >= len) break;
        current_word++;
        unsigned int start = i;
        while (i < len && delimiters.indexOf(s.charAt(i)) < 0) i++;
        if (current_word == index) return s.substring(start, i);
    }
    return "";
}

inline std::vector<String> SPLIT(const String& s, const String& delimiter = ",") {
    std::vector<String> result;
    if (s.length() == 0) return result;
    if (delimiter.length() == 0) {
        result.push_back(s);
        return result;
    }
    int start = 0;
    int pos = s.indexOf(delimiter, start);
    while (pos >= 0) {
        result.push_back(s.substring(start, pos));
        start = pos + delimiter.length();
        pos = s.indexOf(delimiter, start);
    }
    result.push_back(s.substring(start));
    return result;
}

} // namespace fox

#endif // FOX_STR_ARDUINO_H
