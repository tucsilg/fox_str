#include <Arduino.h>
#include "../cases.h"
struct Reporter {
    void operator()(const char* s) const { Serial.println(s); }
    void operator()(unsigned int n) const { Serial.print("Checks: "); Serial.println(n); }
};
void setup() {
    Serial.begin(115200);
    delay(500);
    unsigned int failures = runFoxStrTests(Reporter{});
    Serial.print("Failures: "); Serial.println(failures);
}
void loop() { delay(1000); }
