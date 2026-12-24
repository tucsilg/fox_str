#include "../cases.h"
#include <iostream>
struct Reporter {
    void operator()(const char* s) const { std::cout << s << '\n'; }
    void operator()(unsigned int n) const { std::cout << n << " checks\n"; }
};
int main() { return runFoxStrTests(Reporter{}) ? 1 : 0; }
