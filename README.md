Minimalistická stolní meteostanice s Arduino Uno R4 WiFi a senzorem LaskaKit BME280

Ročníkový projekt z předmětu (doplň název předmětu) ve školním roce 2026/2027.

1. Cíl projektu

Cílem ročníkového projektu je navrhnout, zapojit a naprogramovat minimalistickou, bezúdržbovou stolní meteostanici s nepřetržitým provozem (24/7), postavenou na vývojové desce Arduino Uno R4 WiFi. Zařízení kontinuálně snímá teplotu vzduchu, relativní vlhkost a barometrický tlak pomocí digitálního senzoru LaskaKit BME280.

Veškeré naměřené a vypočítané údaje jsou přehledně zobrazovány současně na jedné obrazovce 0,96" OLED displeje (128×64 px) bez nutnosti jakékoliv uživatelské obsluhy či přepínání režimů:

aktuální teplota vzduchu (°C),

relativní vlhkost vzduchu (%),

barometrický tlak přepočtený na hladinu moře (hPa),

indikátor krátkodobého trendu vývoje počasí na základě změny tlaku v čase.

Součástí repozitáře je také interaktivní webová animace a simulátor funkce stanice: Spustit simulátor (simulator.html) (po zapnutí GitHub Pages v nastavení repozitáře).

Plán rozdělení do pololetí

1. pololetí (do 18. 12. 2026): Sestavení funkčního prototypu, implementace čtení dat ze senzoru přes sběrnici I2C (Qwiic), zobrazení všech veličin najednou na OLED displej, výpočet trendu tlaku a základní dokumentace na GitHubu.

2. pololetí (do 14. 5. 2027): Využití integrovaného Wi-Fi modulu pro odesílání naměřených dat na jednoduché webové rozhraní s historií měření, návrh a výroba vlastní krabičky (oddělení senzoru od tepla desky) a natočení vysvětlujícího videa.

2. Použitý hardware a zapojení

Seznam komponent

Mikrokontrolér: Arduino Uno R4 WiFi (procesor Renesas RA4M1, 48 MHz, 32 kB RAM, 5V logika, vestavěný Qwiic konektor)

Senzor: LaskaKit BME280 (senzor teploty, relativní vlhkosti a barometrického tlaku, napájení 3,3 V, komunikace I2C / Qwiic)

Displej: 0,96" OLED displej, rozlišení 128×64 px, řadič SSD1306 (komunikace I2C)

Propojovací materiál: Qwiic (uŠup) kabel pro připojení senzoru, propojovací vodiče DuPont pro OLED displej

Blokové schéma systému

+-----------------------+      Qwiic / I2C (Wire1)     +-----------------------+
|   Senzor LaskaKit     | ---------------------------> |   Arduino Uno R4      |
|        BME280         |                              |         WiFi          |
+-----------------------+                              |  (Čtení dat, přepočet |
                                                       |   tlaku a trendu)     |
                                                       +-----------+-----------+
                                                                   |
                                                                   | I2C (Wire - SDA, SCL)
                                                                   v
                                                       +-----------------------+
                                                       |  OLED displej 128x64  |
                                                       |      (SSD1306)        |
                                                       +-----------------------+


Tabulka zapojení (Pinout)

Senzor LaskaKit BME280 je připojen přes vestavěný Qwiic konektor na desce Arduino Uno R4 WiFi, který je vyveden na sekundární hardwarové sběrnici Wire1 (napájení 3,3 V). OLED displej je připojen na hlavní sběrnici Wire (A4/A5), takže nedochází ke kolizi adres ani napěťových úrovní.

Komponenta

Pin / Konektor modulu

Pin Arduino Uno R4 WiFi

Poznámka

LaskaKit BME280

Konektor Qwiic (uŠup)

Konektor QWIIC (Wire1)

Napájení 3,3 V a I2C data jedním kabelem

OLED displej 128×64

VCC

3.3V (nebo 5V)

Napájení displeje

OLED displej 128×64

GND

GND

Společná zem

OLED displej 128×64

SDA

SDA (A4)

Datová linka hlavní sběrnice I2C (Wire)

OLED displej 128×64

SCL

SCL (A5)

Hodinová linka hlavní sběrnice I2C (Wire)

3. Současný stav a postup řešení (1. pololetí)

Zdrojový kód programu je uložen ve složce src/meteostanice.ino.

Realizované kroky

Návrh zapojení a rozdělení sběrnic I2C: Propojení senzoru LaskaKit BME280 přes Qwiic kabel na sběrnici Wire1 (adresa 0x76) a displeje SSD1306 na hlavní sběrnici Wire (adresa 0x3C).

Vývoj programového vybavení: Program byl napsán v prostředí Arduino IDE v jazyce C++. Pro čtení hodnot ze senzoru byla využita knihovna Adafruit BME280 a pro vykreslování grafiky knihovny Adafruit GFX a Adafruit SSD1306.

Rozvržení displeje a výpočty:

Přehledné zobrazení všech veličin: Rozvržení grafiky na rozlišení 128×64 px tak, aby byly teplota, vlhkost, tlak i trend počasí čitelné současně na jedné obrazovce.

Přepočet tlaku na hladinu moře: Využití barometrické rovnice se zadáním lokální nadmořské výšky.

Trend tlaku: Ukládání historického vzorku tlaku v pravidelném intervalu (pomocí časování funkcí millis()) a porovnání s aktuální hodnotou pro zobrazení indikátoru změny počasí.

Řešené technické problémy

Sekundární sběrnice Wire1 u Qwiic konektoru: Standardní inicializace bme.begin(0x76) hledá senzor pouze na hlavní sběrnici Wire (piny A4/A5). Pro komunikaci přes vestavěný Qwiic konektor na Arduino Uno R4 WiFi bylo nutné inicializovat Wire1.begin() a předat odkaz na sběrnici příkazem bme.begin(0x76, &Wire1).

Stabilita při provozu 24/7: Místo blokujícího čekání pomocí delay() je interval měření i aktualizace trendu řešen přes neblokující časovač millis(), což zajišťuje spolehlivý nepřetržitý běh stanice.

Fotodokumentace a výstup programu

(Sem před odevzdáním vlož fotku zapojeného Arduina s LaskaKit BME280 a OLED displejem a printscreen sériového monitoru / kódu)

4. Použité zdroje a citace

[1] ARDUINO. Arduino UNO R4 WiFi Documentation [online]. 2024 [cit. 2026-12-14]. Dostupné z: https://docs.arduino.cc/hardware/uno-r4-wifi/

[2] LASKAKIT. LaskaKit BME280 Senzor tlaku, teploty a vlhkosti vzduchu [online]. 2024 [cit. 2026-12-14]. Dostupné z: https://www.laskakit.cz/laskakit-bme280-senzor-tlaku--teploty-a-vlhkosti-vzduchu/

[3] ADAFRUIT INDUSTRIES. Adafruit BME280 Library [online]. GitHub, 2024 [cit. 2026-12-14]. Dostupné z: https://github.com/adafruit/Adafruit_BME280_Library

[4] ADAFRUIT INDUSTRIES. Adafruit SSD1306 OLED Driver Library [online]. GitHub, 2024 [cit. 2026-12-14]. Dostupné z: https://github.com/adafruit/Adafruit_SSD1306

5. Doporučená literatura (další zdroje k problematice)

[1] ARDUINO. Wire Library (I2C Communication) [online]. Arduino Reference, 2024 [cit. 2026-12-14]. Dostupné z: https://www.arduino.cc/reference/en/language/functions/communication/wire/

[2] TEXAS INSTRUMENTS. Understanding the I2C Bus [online]. Application Report SLVA704, 2015 [cit. 2026-12-14]. Dostupné z: https://www.ti.com/lit/an/slva704.pdf

[3] ČESKÝ HYDROMETEOROLOGICKÝ ÚSTAV. Meteorologický slovník výkladový a terminologický: Barometrický tlak a rosný bod [online]. 2024 [cit. 2026-12-14]. Dostupné z: https://slovnik.cmes.cz/

6. Použité nástroje a poděkování

GitHub (verzování kódu, hosting dokumentace a GitHub Pages)

Arduino IDE (vývoj a nahrávání firmwaru v jazyce C++)

Poděkování: Pro konzultaci zapojení sběrnice Wire1, kontrolu struktury dokumentace a vytvoření interaktivního HTML simulátoru byl využit AI asistent Google Gemini.
