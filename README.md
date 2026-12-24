# fox_str

FoxPro/Clipper stílusú stringkezelés Arduino C++ projektekhez, egyetlen header-only fájlban. Közvetlenül az Arduino String típussal dolgozik; nincs külső függősége az Arduino frameworkön kívül.

**v1.2.0 – 50 függvény**, hibajavításokkal, FoxPro-kompatibilitási és ESP/IoT kiegészítésekkel. ESP32, ESP32-C3 és ESP8266 PlatformIO környezetben ellenőrizve.

## Telepítés PlatformIO-ban

A platformio.ini fájlban:

    lib_deps =
        https://github.com/tucsilg/fox_str.git

Használat:

    #include <Arduino.h>
    #include <fox_str.h>
    using namespace fox;

    void setup() {
        Serial.begin(115200);
        String sor = "   Szia ESP32!   ";
        Serial.println(UPPER(ALLTRIM(sor)));    // SZIA ESP32!
        String topic = "home/garage/temperature";
        Serial.println(AT("/", topic, 2));     // 12
        Serial.println(GETFIELD(topic, 2, "/")); // garage
        Serial.println(STREXTRACT("T=23.5;H=60", "T=", ";")); // 23.5
        Serial.println(STRZERO(42, 5));        // 00042
    }
    void loop() {}

A fox:: előtaggal is hívhatók a függvények, ha nem szeretnéd a teljes névteret importálni.

## Dokumentáció

- [Függvényreferencia](docs/FUNCTIONS.md) – mind az 50 függvény paraméterei, eredménye, példája és a fontos határesetek; a kibővített STRTRAN, AT/RAT, STREXTRACT és PAD funkciók részletes leírása.
- [Fuggveny peldak.xlsx](Fuggveny%20peldak.xlsx) – Excel-példatár, az eredeti példákkal és az új függvényekkel.
- [Basic példa](examples/Basic/Basic.ino)
- [Változásnapló](CHANGELOG.md)

A pozíciók 1-es bázisúak. A String indexelése és az ASCII betűkezelés **bájtalapú**, nem Unicode-karakteralapú. A függvények FoxPro-stílusúak, nem minden VFP-opciót emulálnak; az eltéréseket a függvényreferencia tartalmazza.

## Tesztelés

Linuxon a C++11-es host teszt (Arduino String tesztduplával):

    bash tests/run_host_tests.sh

A teljes tesztprogram fordítása a három valódi ESP Arduino frameworkkel (PlatformIO):

    pio run -d tests

A három tesztkörnyezet: esp32, esp32c3, esp8266. A hardveres teszt opcionálisan a megfelelő eszközre feltöltve futtatható. A soros monitor 115200 baudon kiírja a sikertelen ellenőrzéseket és összesíti az eredményt. Egy meglévő programot csak szándékosan írj felül a tesztfirmware-rel.

A host teszt az algoritmusokat ellenőrzi, a PlatformIO build a tényleges keretrendszerrel való fordíthatóságot. Valódi ESP hardveren történő futtatás külön lépés.
