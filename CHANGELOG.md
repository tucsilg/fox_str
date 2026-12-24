# Változásnapló

## 1.2.0

A FoxPro-kompatibilitási és az ESP/IoT kiegészítések közös kiadása.

### Bővített és javított függvények
- AT/RAT: előfordulássorszám; ATC: kis-/nagybetűtől független keresés.
- STRTRAN: opcionális törlés, kezdő előfordulás, csereszám és case flag; balról, nem átfedően keres, nem az Arduino String.replace implementációjára hagyatkozik.
- PADL/PADR/PADC: char és String mintával; az eredeti csonkolási elv megmaradt.
- STR: pontos signed/unsigned, 32/64 bites egész számok, kijavított rövid mezőszélesség.
- LTRIM/RTRIM/ALLTRIM/TRIM: egységes ASCII whitespace, opcionális teljes minta.
- Méret-, pozíció- és túlcsordulás-ellenőrzés; ellenőrzött String eredményépítés.

### Új függvények (22)
LEN, ATC, TRIM, ASC, CHR, STREXTRACT, STRZERO, LIKE, ISUPPER, ISLOWER, JOIN, REVERSE, TRANSFORM (numerikus 9-es maszk), GETFIELD, STARTSWITH, ENDSWITH, CONTAINS, ISNUMERIC, HEXTODEC, DECTOHEX, URLENCODE, URLDECODE.

### Dokumentáció és tesztek
- 50 függvény teljes magyar referenciája és Excel-példatára, további opcionális paraméterekkel és határesetekkel.
- C++11 host teszt és közös beágyazott teszt; PlatformIO build konfiguráció ESP32, ESP32-C3, ESP8266.
- Basic Arduino példa.
- A VAL Excel-példa 12,5-ös eredménye ismét szám, nem dátum.
- Az UTF-8-karakteralapú indexelés/betűkezelés nincs ebben a verzióban.

## 1.0.0

Eredeti, 28 függvényes Arduino String könyvtár.
