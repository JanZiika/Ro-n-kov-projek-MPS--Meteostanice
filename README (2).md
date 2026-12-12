# 🌦️ Meteostanice s Arduino UNO R4 WiFi

Ročníkový projekt – 1. pololetí
**Autor:** DOPLŇ JMÉNO | **Třída:** DOPLŇ | **Školní rok:** DOPLŇ

## 🙏 Poděkování

- Při tvorbě struktury dokumentace a textů mi pomáhala umělá inteligence (Claude, Anthropic). Obsah jsem zkontroloval(a) a upravil(a) podle skutečného stavu projektu.
- DOPLŇ: další osoby, které ti pomáhaly (učitel, kamarád, rodina…).

## 🎯 Cíl projektu

Sestavit funkční meteostanici, která bude měřit **teplotu, relativní vlhkost vzduchu a atmosférický tlak** a zobrazovat naměřené hodnoty na OLED displeji. Stanice je postavená na desce **Arduino UNO R4 WiFi**, takže ji bude možné rozšířit o odesílání dat přes Wi-Fi.

**Zadání ve stylu úlohy:**

1. Zapojit senzor BME280 a OLED displej k Arduinu přes sběrnici I²C.
2. Naprogramovat čtení hodnot ze senzoru a jejich zobrazení na displeji.
3. Zdokumentovat řešení na GitHubu.
4. *(2. pololetí)* Rozšířit projekt o Wi-Fi (např. webová stránka nebo odesílání dat do cloudu) a natočit video.

## 🧰 Použité součástky

| Součástka | Popis | Počet |
|---|---|---|
| Arduino UNO R4 WiFi | Hlavní řídicí deska (Renesas RA4M1 + ESP32-S3 pro Wi-Fi) | 1 |
| BME280 | Digitální senzor teploty, vlhkosti a tlaku (I²C) | 1 |
| OLED displej 0,96" | Displej 128×64 px, řadič SSD1306 (I²C) | 1 |
| Nepájivé pole + propojovací vodiče | Propojení součástek | – |

> DOPLŇ: přesný model/výrobce modulu BME280 a displeje (např. zda je BME280 na 3,3 V, nebo 5 V modulu) a případně cenu.

## 🔌 Zapojení

Obě periferie sdílejí stejnou sběrnici I²C.

| Arduino UNO R4 WiFi | BME280 | OLED 0,96" |
|---|---|---|
| 3,3 V (nebo 5 V podle modulu) | VCC / VIN | VCC |
| GND | GND | GND |
| SDA (A4) | SDA | SDA |
| SCL (A5) | SCL | SCL |

Typické I²C adresy: BME280 `0x76` nebo `0x77`, OLED `0x3C`. DOPLŇ: adresy, které jsi zjistil(a) ty (např. I²C scannerem).

```mermaid
flowchart LR
    BME[BME280<br/>teplota, vlhkost, tlak] -- I²C --> ARD[Arduino UNO R4 WiFi]
    ARD -- I²C --> OLED[OLED 0,96"<br/>SSD1306]
    ARD -. Wi-Fi - 2. pololetí .-> NET[(Web / cloud)]
```

📷 *DOPLŇ: fotka zapojení* → `images/zapojeni.jpg`
📐 *DOPLŇ: schéma zapojení (např. z Fritzing nebo Wokwi)* → `images/schema.png`

## 🔄 Princip programu

```mermaid
flowchart TD
    A[Start] --> B[Inicializace I²C, BME280, OLED]
    B --> C[Přečtení teploty, vlhkosti a tlaku]
    C --> D[Vykreslení hodnot na displej]
    D --> E[Čekání 2 s]
    E --> C
```

## 📊 Současný stav projektu

DOPLŇ podle skutečnosti, např.:

- [x] Zapojení součástek
- [ ] Ověření funkce senzoru (výpis do sériového monitoru)
- [ ] Zobrazení hodnot na OLED displeji
- [ ] Úprava vzhledu displeje
- [ ] Wi-Fi funkce (plánováno na 2. pololetí)

📷 *DOPLŇ: fotky/video současného stavu* → `images/`

### Ukázka kódu

Zde vlož svůj skutečný kód nebo odkaz na soubor ve složce `src/`. Níže je jen orientační kostra, upravuj ji podle sebe.

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BME280.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
Adafruit_BME280 bme;

void setup() {
  Serial.begin(9600);
  bme.begin(0x76);                       // případně 0x77
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}

void loop() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Teplota: ");  display.print(bme.readTemperature());       display.println(" C");
  display.print("Vlhkost: ");  display.print(bme.readHumidity());          display.println(" %");
  display.print("Tlak: ");     display.print(bme.readPressure() / 100.0F); display.println(" hPa");
  display.display();
  delay(2000);
}
```

## 🛠️ Co byla moje práce

DOPLŇ vlastními slovy (tohle je pro hodnocení důležité):

- Jaké problémy jsem řešil(a) (např. displej nic nezobrazoval, špatná I²C adresa, nefunkční knihovna).
- Co jsem změnil(a) oproti návodu, ze kterého jsem vycházel(a).
- Jak jsem projekt vylepšil(a).

## 👥 Tým

Projekt zpracovávám samostatně.

## 📚 Citace použitých zdrojů

> Před odevzdáním zkontroluj odkazy a doplň datum citování, ideálně přes [Citace.com](https://www.citace.com/).

[1] ARDUINO. *Arduino UNO R4 WiFi*. Online. Arduino Documentation. Dostupné z: https://docs.arduino.cc/hardware/uno-r4-wifi/. [cit. DOPLŇ].

[2] BOSCH SENSORTEC. *BME280 – Combined humidity and pressure sensor*. Online. Dostupné z: https://www.bosch-sensortec.com/products/environmental-sensors/humidity-sensors-bme280/. [cit. DOPLŇ].

[3] ADAFRUIT INDUSTRIES. *Adafruit BME280 Library*. Online. GitHub. Dostupné z: https://github.com/adafruit/Adafruit_BME280_Library. [cit. DOPLŇ].

[4] ADAFRUIT INDUSTRIES. *Adafruit SSD1306 Library*. Online. GitHub. Dostupné z: https://github.com/adafruit/Adafruit_SSD1306. [cit. DOPLŇ].

DOPLŇ: návod, video nebo web, podle kterého jsi případně postupoval(a).

## 📖 Doporučená literatura

[1] Markdown Guide. Online. © 2024. Dostupné z: https://www.markdownguide.org/. [cit. 2024-11-25].

[2] MICROSOFT CORPORATION. Úvod do Git ve VS kódu. Online. Visual Studio Code documentation. 2024, 29. 10. 2024. Dostupné z: https://code.visualstudio.com/docs/sourcecontrol/intro-to-git. [cit. 2024-12-10].

## 🔧 Použité nástroje

(1) CITACE.COM, S.R.O. Citace.com. Online. © 2024. Dostupné z: https://www.citace.com/. [cit. 2024-11-25].

(2) GITHUB, INC. GitHub. Online. © 2024. Dostupné z: https://github.com/. [cit. 2024-11-25].

DOPLŇ: Arduino IDE, případně Fritzing/Wokwi a další.
