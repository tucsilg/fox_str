#include <Arduino.h>
#include <fox_str.h>
using namespace fox;

void setup() {
    Serial.begin(115200);
    delay(500);
    String topic = "home/garage/temperature";
    Serial.println(GETFIELD(topic, 2, "/")); // garage
    Serial.println(AT("/", topic, 2));       // 12
    Serial.println(STREXTRACT("T=23.5;H=60", "T=", ";")); // 23.5
    Serial.println(STRZERO(42, 5));         // 00042
    Serial.println(URLENCODE("a b+c"));      // a%20b%2Bc
    Serial.println(JOIN(SPLIT("A,B,C"), ";")); // A;B;C
}
void loop() {}
