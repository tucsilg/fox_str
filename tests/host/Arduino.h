// Minimal host test double for Arduino String. Never shipped as a dependency.
#pragma once
#include <string>
#include <cstdlib>
#include <cmath>
#include <cstdio>
#include <algorithm>
class String {
    std::string data;
public:
    String() = default;
    String(const char* s) : data(s ? s : "") {}
    String(double v, unsigned int decimals) {
        char buf[400];
        std::snprintf(buf, sizeof(buf), "%*.*f", int(decimals + 2), int(decimals), v);
        data = buf;
    }
    unsigned int length() const { return static_cast<unsigned int>(data.size()); }
    char charAt(unsigned int i) const { return i < length() ? data[i] : '\0'; }
    void setCharAt(unsigned int i, char c) { if (i < length()) data[i] = c; }
    int indexOf(char c) const {
        auto pos = data.find(c);
        return pos == std::string::npos ? -1 : static_cast<int>(pos);
    }
    String substring(unsigned int from, unsigned int to = static_cast<unsigned int>(-1)) const {
        if (to < from) std::swap(to, from);
        if (from >= length()) return "";
        String out;
        out.data = data.substr(from, std::min(to, length()) - from);
        return out;
    }
    bool reserve(unsigned int n) { data.reserve(n); return true; }
    bool concat(char c) { data += c; return true; }
    bool concat(const String& s) { data += s.data; return true; }
    const char* c_str() const { return data.c_str(); }
    double toDouble() const { return std::strtod(data.c_str(), nullptr); }
    bool operator==(const String& s) const { return data == s.data; }
};
