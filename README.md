# fox_str
FoxPro style string manipulation functions in C++

Usage:
in platformio.ini ->
lib_deps =
    https://github.com/tucsilg/fox_str.git

in main.cpp ->
#include <fox_str.h>
using namespace fox;

Klasszikus **Clipper / FoxPro** stílusú stringkezelő függvények ESP32 / Arduino (C++) projektekhez, egyetlen header-only fájlban. Közvetlenül az Arduino `String` típusával dolgozik (nincs szükség `.c_str()` konverzióra).

> **Fontos:** A FoxPro hagyományaihoz hűen a `SUBSTR()`, `AT()`, `RAT()`, `STUFF()` és `GETWORDNUM()` függvények **1-es bázisú indexelést** használnak (az első karakter pozíciója `1`, nem `0`).

---

## Telepítés (PlatformIO)

Add hozzá a `platformio.ini` fájlodhoz:

```ini
lib_deps =
    [https://github.com/FELHASZNALONEVED/fox_str.git](https://github.com/tucsilg/fox_str.git)

#include <Arduino.h>
#include <fox_str.h>

using namespace fox; // Így nem kell eléjük írni, hogy fox::

void setup() {
    Serial.begin(115200);
    String sor = "   Szia ESP32!   ";
    Serial.println(UPPER(ALLTRIM(sor))); // "SZIA ESP32!"
}



