# fox_str – Függvényreferencia (v1.2.0)

A példák C++/Arduino-kifejezések. A String eredményeket idézőjelben jelöljük (az idézőjel nem része a visszaadott értéknek). Az opcionális paraméterek szögletes zárójelben szerepelnek. A függvények a fox névtérben találhatók.

## Alapelvek és korlátok

- A pozíciók és a sorszámok 1-es bázisúak; a keresések 0-t adnak, ha nincs találat. A STARTSWITH, ENDSWITH és CONTAINS üres mintára igaz értéket ad.
- A String bájtsorozat: a hossz és az indexelés bájtalapú. Az ASCII case-funkciók nem módosítják a több bájtos UTF-8 karaktereket; LEFT, SUBSTR, CHRTRAN és REVERSE UTF-8 szöveget sérthetnek. Külön Unicode-támogatás nincs. Az URL-funkciók UTF-8 bájtokat kódolnak és dekódolnak.
- A whitespace az ASCII szóköz, tabulátor, CR, LF, VT, FF. Ez kényelmes Arduino-bővítés az eredeti FoxPro alapértelmezéséhez képest.
- A méretparaméterek előjelesek. Negatív vagy túl nagy explicit kimeneti méretet a függvények nem próbálnak lefoglalni. A hosszabb szöveget építő függvények alapértelmezett korlátja `FOX_STR_MAX_LENGTH=32767` bájt, emellett a platform int korlátja is érvényes. Szükség esetén a makró a projektben, a header betöltése előtt felülírható (minden fordítási egységben egységesen).
- Az eredményépítők ellenőrzik a reserve és concat eredményét, és hiba esetén üres Stringet adnak. Az Arduino String másolások, substring és a SPLIT vektor memóriahibái framework-függők; nem minden allokáció kudarca érzékelhető. Érzékeny beágyazott kódban korlátozd a bemenetet, használd a GETFIELD-et, és ne építs nagy vektorokat.
- A könyvtár FoxPro-stílusú, nem teljes VFP-emuláció. A normál korábbi hívások változatlanul használhatók, a méretparaméterek típusai és egyes határesetek változtak. A közvetlen függvénypointereket szükség szerint igazítani kell.

## Vágás, igazítás

| Függvény | Leírás | Példa | Eredmény |
|---|---|---|---|
| `LTRIM(s[, flags, pattern])` | Bal oldali ASCII whitespace törlése; opcionálisan ismétlődő minta. | `LTRIM("  abc  ")` | `"abc  "` |
| `RTRIM(s[, flags, pattern])` | Jobb oldali ASCII whitespace törlése; opcionálisan ismétlődő minta. | `RTRIM("  abc  ")` | `"  abc"` |
| `ALLTRIM(s[, flags, pattern])` | Mindkét oldali ASCII whitespace törlése; opcionálisan ismétlődő minta. | `ALLTRIM("  abc  ")` | `"abc"` |
| `LEFT(s, n)` | Balról az első n bájt. Negatív vagy nulla n: üres. | `LEFT("ABCDEF", 3)` | `"ABC"` |
| `RIGHT(s, n)` | Jobbról az utolsó n bájt. Negatív vagy nulla n: üres. | `RIGHT("ABCDEF", 2)` | `"EF"` |
| `SUBSTR(s, start[, count=-1])` | Részszöveg 1-es bázisú kezdettől; -1: a végéig. | `SUBSTR("ABCDEF", 2, 3)` | `"BCD"` |
| `TRIM(s[, flags, pattern])` | Az RTRIM() szinonimája (nem ALLTRIM). | `TRIM("ABC  ")` | `"ABC"` |
| `LEN(s)` | A szöveg hossza bájtokban. | `LEN("ABC")` | `3` |

## Keresés és vizsgálat

| Függvény | Leírás | Példa | Eredmény |
|---|---|---|---|
| `AT(needle, haystack[, occurrence=1])` | Az n-edik balról keresett, nem átfedő találat 1-es bázisú pozíciója; 0 ha nincs. | `AT("CD", "ABCDEF")` | `3` |
| `ATC(needle, haystack[, occurrence=1])` | AT(), de ASCII kis-/nagybetűtől független. | `ATC("esp", "Hello ESP32")` | `7` |
| `RAT(needle, haystack[, occurrence=1])` | Az n-edik jobbról keresett, nem átfedő találat 1-es bázisú pozíciója; 0 ha nincs. | `RAT(".", "a.b.c")` | `4` |
| `OCCURS(needle, haystack)` | Nem átfedő előfordulások száma. | `OCCURS(",", "a,b,c,d")` | `3` |
| `EMPTY(s)` | Igaz, ha üres vagy csak ASCII whitespace-t tartalmaz. | `EMPTY("   ")` | `true` |
| `ISDIGIT(s)` | Az első bájt ASCII számjegy-e. | `ISDIGIT("5V")` | `true` |
| `ISALPHA(s)` | Az első bájt ASCII betű-e. | `ISALPHA("ESP")` | `true` |
| `ISUPPER(s)` | Az első bájt ASCII nagybetű-e. | `ISUPPER("Abc")` | `true` |
| `ISLOWER(s)` | Az első bájt ASCII kisbetű-e. | `ISLOWER("abc")` | `true` |
| `LIKE(pattern, s[, ignoreCase=false])` | Teljes szöveg illesztése: * tetszőleges számú, ? egyetlen bájt. | `LIKE("sensor_*", "sensor_01")` | `true` |
| `STARTSWITH(s, prefix[, ignoreCase=false])` | A szöveg a megadott előtaggal kezdődik-e. | `STARTSWITH("ESP32", "ESP")` | `true` |
| `ENDSWITH(s, suffix[, ignoreCase=false])` | A szöveg a megadott utótaggal végződik-e. | `ENDSWITH("file.txt", ".txt")` | `true` |
| `CONTAINS(s, needle[, ignoreCase=false])` | A szöveg tartalmazza-e a részszöveget. | `CONTAINS("temperature", "per")` | `true` |
| `ISNUMERIC(s)` | A teljes szöveg véges, ábrázolható decimális szám-e (előjel, tizedespont, exponens megengedett). | `ISNUMERIC("12.5 C")` | `false` |

## Módosítás és csere

| Függvény | Leírás | Példa | Eredmény |
|---|---|---|---|
| `STRTRAN(s, from[, to="", start=1, count=-1, flags=0])` | Nem átfedő cserék balról; kezdő előfordulás, darabszám és case flag megadható. | `STRTRAN("a-b-c", "-", "_")` | `"a_b_c"` |
| `CHRTRAN(s, search, replace)` | Bájtonkénti csere; pár nélküli keresett bájt törlődik. | `CHRTRAN("A-B.C", "-.", "")` | `"ABC"` |
| `STUFF(s, start, del, ins)` | Részszöveg cseréje vagy beszúrása 1-es bázisú pozíción. | `STUFF("ABCDEF", 2, 3, "12")` | `"A12EF"` |
| `STREXTRACT(s, begin[, end="", occurrence=1, flags=0])` | Részszöveg két elválasztó között; opcionális előfordulás és flag. | `STREXTRACT("T=23.5;H=60", "T=", ";")` | `"23.5"` |
| `REVERSE(s)` | Bájtok sorrendjének megfordítása. | `REVERSE("ABC")` | `"CBA"` |
| `UPPER(s)` | ASCII nagybetűsítés. | `UPPER("esp32")` | `"ESP32"` |
| `LOWER(s)` | ASCII kisbetűsítés. | `LOWER("ESP32")` | `"esp32"` |
| `PROPER(s)` | Szavak első ASCII betűje nagy, többi kicsi. | `PROPER("szia vilag")` | `"Szia Vilag"` |

## Ismétlés és kitöltés

| Függvény | Leírás | Példa | Eredmény |
|---|---|---|---|
| `REPLICATE(s, n)` | Szöveg ismétlése n-szer. Érvénytelen méretnél üres. | `REPLICATE("=-", 3)` | `"=-=-=-"` |
| `SPACE(n)` | n darab szóköz. | `SPACE(4)` | `"    "` |
| `PADL(s, n[, pad=' '])` | Bal oldali kitöltés n bájtra; char vagy String minta. | `PADL("42", 5, '0')` | `"00042"` |
| `PADR(s, n[, pad=' '])` | Jobb oldali kitöltés n bájtra; char vagy String minta. | `PADR("Hom", 6, '.')` | `"Hom..."` |
| `PADC(s, n[, pad=' '])` | Középre igazítás n bájtra; char vagy String minta. | `PADC("OK", 6, '-')` | `"--OK--"` |

## Szám- és karakterkonverzió

| Függvény | Leírás | Példa | Eredmény |
|---|---|---|---|
| `STR(num[, length=10, decimals=0])` | Jobbra igazított szám; egész számok pontosan 64 bitig. Nem fér el: csillagok. | `STR(23.456, 6, 2)` | `" 23.46"` |
| `STRZERO(num[, length=10, decimals=0])` | STR() nullával kitöltve, előjel a bal szélen. | `STRZERO(42, 5)` | `"00042"` |
| `TRANSFORM(num, picture)` | Egyszerű numerikus képformázás 9-es és opcionális tizedespont maszk alapján. | `TRANSFORM(12.5, "999.99")` | `" 12.50"` |
| `VAL(s)` | Szöveg elején álló szám double-ként; nem szigorú ellenőrzés. | `VAL("  12.5 C")` | `12.5` |
| `ASC(s)` | Első bájt előjel nélküli kódja; üres szöveg: 0. | `ASC("A")` | `65` |
| `CHR(code)` | 1–255 kódú bájt szövegként; 0 vagy érvénytelen kód: üres. | `CHR(65)` | `"A"` |
| `HEXTODEC(s[, value])` | Hexadecimális szövegből uint64_t; opcionális kimeneti változóval sikerjelzés. | `HEXTODEC("0xFF")` | `255` |
| `DECTOHEX(num[, width=0, lowercase=false])` | uint64_t szám hex alakban; opcionális minimális szélesség, kisbetű. | `DECTOHEX(255, 4)` | `"00FF"` |

## Szó- és meződarabolás

| Függvény | Leírás | Példa | Eredmény |
|---|---|---|---|
| `GETWORDCOUNT(s[, delims])` | Szavak száma; elválasztó bájtok halmaza, egymás melletti elválasztók összevonva. | `GETWORDCOUNT("A,B,C", ",")` | `3` |
| `GETWORDNUM(s, n[, delims])` | n-edik szó 1-es bázissal, üres mezők kihagyásával. | `GETWORDNUM("T;24.5;OK", 2, ";")` | `"24.5"` |
| `GETFIELD(s, n[, delimiter=","])` | n-edik mező 1-es bázissal, teljes elválasztó és üres mezők megtartása. | `GETFIELD("23.5,,60", 3, ",")` | `"60"` |
| `SPLIT(s[, delimiter=","])` | Feldarabolás std::vector<String>-be; üres mezők megmaradnak (üres bemenet: üres vektor). | `SPLIT("192.168.1.1", ".")` | `{"192","168","1","1"}` |
| `JOIN(items[, delimiter=","])` | std::vector<String> elemek összefűzése a megadott elválasztóval. | `JOIN(SPLIT("A,B,C"), ";")` | `"A;B;C"` |

## URL-kezelés

| Függvény | Leírás | Példa | Eredmény |
|---|---|---|---|
| `URLENCODE(s[, formMode=false])` | URL-komponens UTF-8 bájtjainak százalékos kódolása; formMode: szóköz +. | `URLENCODE("a b+c")` | `"a%20b%2Bc"` |
| `URLDECODE(s[, formMode=false])` | Százalékos dekódolás; hibás escape vagy %00 esetén üres. FormMode: + szóköz. | `URLDECODE("a%20b%2Bc")` | `"a b+c"` |

## Opcionális paraméterek és határesetek

### Keresés, csere és kivágás

- AT, ATC és RAT: occurrence = 1 az első találat a keresés irányában. A keresés nem átfedő; RAT a jobb oldaltól indul, de balról számított pozíciót ad. occurrence <= 0 vagy üres minta: 0.
- STRTRAN: a start alapból 1 (-1 is az alapértéket jelenti), a count alapból -1, azaz az összes további találat; 0 esetén nincs csere. A csere az eredeti szövegben balról történik, nem keresi újra a behelyettesített szöveget. Üres keresőminta, nem támogatott flag vagy érvénytelen occurrence/count esetén az eredeti szöveget adja vissza. A flags értékei: 0 case-sensitive; 1 ASCII case-insensitive; 2 case-sensitive és a helyettesítés a talált teljesen nagy-, kisbetűs vagy proper alakot követi; 3 az 1 és 2 kombinációja; -1 a 0 szinonimája. Változatos vegyes case esetén a helyettesítő marad változatlan.
- STREXTRACT: begin üres: a szöveg elejétől; end üres: a szöveg végéig. occurrence a kezdő határoló sorszáma. A flags összeadható: 1 = ASCII case-insensitive; 2 = záró határoló hiányában a szöveg végéig; 4 = a megtalált határolók is az eredménybe kerülnek. Nincs találat: üres.
- STUFF: del=0 beszúrás, ins üres: törlés. A túl hosszú del a szöveg végéig töröl. A v1.0-ból megtartott viselkedés: start=0 az eleje, hossz feletti start hozzáfűz a végéhez. Negatív start vagy del: üres eredmény.
- SUBSTR: count=-1 a végéig, count=0 üres, count<-1 üres; kezdőpozíció <=0 vagy hossz felett üres. A túl nagy pozitív count a végéig vág.
- LTRIM, RTRIM, ALLTRIM, TRIM: opcionálisan egy teljes mintát fogadnak (flags=0 pontos, flags=1 ASCII case-insensitive). A mintát ismételten távolítják el. Üres minta nem változtatja a szöveget. Több VFP parse-char paramétert jelenleg nem támogatnak.
- PADL, PADR, PADC: kitöltés hiányzó helyre; ha a forrás hosszabb, mindegyik az első n bájtot adja (v1.0 kompatibilitás). Többbájtos mintát szükség szerint ismételnek és az utolsó példányt levágják. PADC bal/jobb kitöltése külön indul; páratlan hiánynál jobbra kerül a plusz bájt. Üres kitöltőminta csak akkor érvényes, ha nincs szükség kitöltésre.
- PROPER: szóhatár az ASCII whitespace, kötőjel vagy aláhúzás. Az ISDIGIT, ISALPHA, ISUPPER, ISLOWER csak az első bájtot vizsgálja.
- LIKE: teljes illesztés, a * és ? wildcard; nincs escape, regex vagy karakterosztály. ASCII ignoreCase opcionális.

### Számok

- STR támogatja a signed/unsigned egész típusokat, akár int64_t és uint64_t is, lebegőpontos átalakítás nélkül. Egész szám tizedesei nullák. A float/double formázás a framework Arduino String kerekítését használja; lebegőpontos számoknál a platform precizitása érvényes. Tizedesek: 0–18. Túl keskeny mező, nem véges lebegőpontos érték vagy érvénytelen tizedesszám: csillagok a mező szélességében. Érvénytelen mezőszélesség: üres. A STRZERO a vezető szóközöket nullákra cseréli és a mínuszt legbalra teszi.
- TRANSFORM: csak numerikus 9-es képet, opcionálisan egy tizedespontot kezel; pl. 999.99. Nem támogatja a VFP @-kódokat, pénznem-, dátum- vagy teljes képmintákat. Hibás minta: üres; túlcsordulás: csillagok.
- VAL megőrzi a v1.0 megengedő működését: a szöveg elején lévő számból dolgozik, hibánál rendszerint 0. Az ISNUMERIC ezzel szemben a teljes stringet ellenőrzi, és elutasítja a hibás exponenseket, hexet, NaN/Inf-et és a tartományon kívüli számokat. Tizedespont: '.', nincs ezreselválasztó.
- ASC első bájtja 0–255; CHR 1–255, a nullbájt nem portábilis az Arduino String implementációk között.
- HEXTODEC(s) uint64_t-t ad (hiba: 0, ami érvényes érték is). bool HEXTODEC(s, uint64_t& value) hiba esetén false és a value változatlan; elfogadja az opcionális 0x/0X előtagot, mindkét betűméretet, környező whitespace-t; nem enged negatív értéket vagy túlcsordulást. DECTOHEX unsigned 64 bites bemenetet vár, 0 esetén "0"; width csak minimális szélesség, nem csonkol.

### Mezők és URL

- A GETWORDCOUNT/GETWORDNUM alapértelmezett elválasztói: szóköz, tab, CR, LF. A delims bájthalmaz, az egymás melletti elválasztókat összevonja.
- A SPLIT és GETFIELD teljes, szó szerinti delimiter stringet használ, az üres mezőket megtartja. Üres delimiter: a teljes bemenet egy mező; üres bemenetnél a SPLIT a régi megállapodás szerint üres vektort ad. GETFIELD üres vagy nem létező mezőre üres stringet ad (nem különbözteti meg a kettőt); egy mező kivételéhez nem foglal vektort.
- URLENCODE: az RFC 3986 szerinti unreserved ASCII karakterek változatlanok, minden más %HH formára kerül; formMode=true esetén a szóköz +. Komponenst kódol, nem teljes URL-t.
- URLDECODE: a %HH kis-/nagybetűs hexet is elfogadja. Alapból a + változatlan, formMode=true szóközzé alakítja. Hibás százalékos jelölést vagy %00-t elutasít. A bool URLDECODE(s, String& out[, formMode]) változat hibánál false értéket ad és nem változtatja meg az out-ot; a String változat hibánál üres. Nem végez UTF-8 validálást.

## További példák

| Függvény | Leírás | Példa | Eredmény |
|---|---|---|---|
| `ALLTRIM(s, flags, pattern)` | A megadott minta ismételt levágása; flags=1: ASCII case-insensitive. | `ALLTRIM("xxABCXX", 1, "xx")` | `"ABC"` |
| `AT(needle, haystack, occurrence)` | Második találat balról. | `AT("/", "home/garage/temperature", 2)` | `12` |
| `RAT(needle, haystack, occurrence)` | Második találat jobbról; a visszaadott pozíció továbbra is balról számolt. | `RAT("/", "home/garage/temperature", 2)` | `5` |
| `ATC(needle, haystack, occurrence)` | Második találat kis-/nagybetűtől függetlenül. | `ATC("A", "a-a", 2)` | `3` |
| `STRTRAN(s, from, to, start, count)` | Csak a második kötőjel cseréje. | `STRTRAN("A-B-C-D", "-", "/", 2, 1)` | `"A-B/C-D"` |
| `STRTRAN(s, from)` | Helyettesítő szöveg nélkül törli a találatokat. | `STRTRAN("A-B-C-D", "-")` | `"ABCD"` |
| `STRTRAN(s, from, to, start, count, flags)` | flags=3: kis-/nagybetűtől független keresés és alakmegőrző csere. | `STRTRAN("FOO foo Foo", "foo", "bar", 1, -1, 3)` | `"BAR bar Bar"` |
| `STRTRAN(s, from, to)` | Átfedő minta esetén a balról következő nem átfedő találatot cseréli. | `STRTRAN("aaa", "aa", "bbb")` | `"bbba"` |
| `STREXTRACT(s, begin, end, occurrence, flags)` | Második találat, flags=4: határolókat is megtartja. | `STREXTRACT("[a][b]", "[", "]", 2, 4)` | `"[b]"` |
| `PADR(s, n, pattern)` | Több bájtos kitöltőminta ismétlése. | `PADR("ABC", 9, ".-")` | `"ABC.-.-.-"` |
| `PADL(s, n, pattern)` | Ismétlődő mintából bal oldali kitöltés. | `PADL("X", 5, "ab")` | `"ababX"` |
| `PADC(s, n, pattern)` | Eltérő oldalszélességnél a jobb oldal kap egy bájttal többet. | `PADC("OK", 5, ".-")` | `".OK.-"` |
| `REPLICATE(s, n)` | Negatív ismétlésszámnál nem fut hosszú ciklus. | `REPLICATE("A", -1)` | `""` |
| `STR(num, length)` | Egyetlen számjegy, egy bájtos mező. | `STR(5, 1)` | `"5"` |
| `STR(num, length)` | Előjel nélküli 32 bites érték pontos kiírása. | `STR(uint32_t(4294967295UL), 10)` | `"4294967295"` |
| `STR(num, length, decimals)` | uint64_t érték pontos kiírása, lebegőpontos átalakítás nélkül. | `STR(UINT64_MAX, 23, 2)` | `"18446744073709551615.00"` |
| `STRZERO(num, length)` | Negatív értéknél az előjel balra kerül. | `STRZERO(-42, 6)` | `"-00042"` |
| `ISNUMERIC(s)` | Tizedest és opcionális exponenst teljes egészében ellenőriz. | `ISNUMERIC(" -12.5e+2 ")` | `true` |
| `LIKE(pattern, s, ignoreCase)` | ASCII kis- és nagybetűtől független illesztés. | `LIKE("ESP*", "esp32", true)` | `true` |
| `GETFIELD(s, n, delimiter)` | Üres második mező megmarad; a GETWORDNUM átugraná. | `GETFIELD("23.5,,60", 2, ",")` | `""` |
| `GETFIELD(s, n, delimiter)` | Többkarakteres, szó szerinti elválasztó. | `GETFIELD("a<>b<>", 2, "<>")` | `"b"` |
| `HEXTODEC(s, value)` | Sikerjelzés és kimeneti uint64_t; hibánál value változatlan. | `uint64_t v=0; HEXTODEC("FF", v)` | `true; v=255` |
| `DECTOHEX(num, width, lowercase)` | Kisbetűs hexadecimális kiírás. | `DECTOHEX(255, 0, true)` | `"ff"` |
| `URLENCODE(s, formMode)` | Form adatoknál a szóköz +, maga a + továbbra is %2B. | `URLENCODE("a b+c", true)` | `"a+b%2Bc"` |
| `URLDECODE(s, formMode)` | Form módban a + szóközzé válik. | `URLDECODE("a+b%2Bc", true)` | `"a b+c"` |
| `URLDECODE(s, out, formMode)` | Sikerjelzés. Hibás escape-nél a kimenet változatlan. | `String out="old"; URLDECODE("%ZZ", out)` | `false; out="old"` |

## Referencia

- [Visual FoxPro 9.0 SP2 Help – AT](https://www.vfphelp.com/help/html/2fd9acec-d860-4bd3-a573-7d3e3b6c4b7a.htm)
- [STRTRAN](https://vfphelp.com/help/html/2051bf1d-dacc-47d2-a248-7a0a0de88f5f.htm)
- [STREXTRACT](https://www.vfphelp.com/vfp9/html/c1f77249-8327-4abe-81c6-d89d6ff7f121.htm)
- [RFC 3986, 2.3 Unreserved Characters](https://www.rfc-editor.org/rfc/rfc3986#section-2.3)
