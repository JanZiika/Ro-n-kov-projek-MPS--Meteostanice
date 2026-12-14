<div align="center">

# 🌦️ Minimalistická stolní meteostanice

**Arduino Uno R4 WiFi · LaskaKit BME280 · OLED 0,96″**

![Platforma](https://img.shields.io/badge/platforma-Arduino%20Uno%20R4%20WiFi-00979D?logo=arduino&logoColor=white)
![Jazyk](https://img.shields.io/badge/jazyk-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Sběrnice](https://img.shields.io/badge/sběrnice-I²C%20%2F%20Qwiic-orange)
![Stav](https://img.shields.io/badge/stav-1.%20pololetí%20rozpracováno-yellow)

*Ročníkový projekt z předmětu **(MPS)** · školní rok 2026/2027*

[🎛️ Spustit simulátor](<a href="https://janziika.github.io/Ro-n-kov-projek-MPS--Meteostanice/simulator.html">🎛️ <b>Spustit simulátor</b></a> · <a href="src/meteostanice.ino">💾 <b>Zdrojový kód</b></a>) · [💾 Zdrojový kód](src/meteostanice.ino)

</div>

---

## 📑 Obsah

1. [Cíl projektu](#-1-cíl-projektu)
2. [Hardware a zapojení](#-2-hardware-a-zapojení)
3. [Současný stav a postup řešení](#-3-současný-stav-a-postup-řešení-1-pololetí)
4. [Použité zdroje](#-4-použité-zdroje-a-citace)
5. [Doporučená literatura](#-5-doporučená-literatura)
6. [Nástroje a poděkování](#-6-použité-nástroje-a-poděkování)

---

## 🎯 1. Cíl projektu

Cílem projektu je **navrhnout, zapojit a naprogramovat minimalistickou, bezúdržbovou stolní meteostanici** s nepřetržitým provozem (24/7), postavenou na vývojové desce **Arduino Uno R4 WiFi**. Zařízení kontinuálně snímá teplotu vzduchu, relativní vlhkost a barometrický tlak pomocí digitálního senzoru **LaskaKit BME280**.

Všechny údaje se zobrazují **najednou na jedné obrazovce** 0,96″ OLED displeje (128×64 px), bez jakékoliv obsluhy a bez přepínání režimů:

| | Veličina | Jednotka |
|:-:|---|:-:|
| 🌡️ | Aktuální teplota vzduchu | °C |
| 💧 | Relativní vlhkost vzduchu | % |
| 🧭 | Barometrický tlak přepočtený na hladinu moře | hPa |
| 📈 | Indikátor krátkodobého trendu počasí (podle změny tlaku v čase) | ↑ → ↓ |

> 💡 **Interaktivní simulátor:** součástí repozitáře je webová animace funkce stanice – [`simulator.html`](simulator.html). Funguje po zapnutí *GitHub Pages* v nastavení repozitáře.

### 🗓️ Plán rozdělení do pololetí

| Období | Termín | Náplň |
|---|:-:|---|
| **1. pololetí** | do **18. 12. 2026** | Funkční prototyp, čtení dat ze senzoru přes I²C (Qwiic), zobrazení všech veličin na OLED, výpočet trendu tlaku, základní dokumentace na GitHubu |
| **2. pololetí** | do **14. 5. 2027** | Odesílání dat přes integrované Wi-Fi na webové rozhraní s historií měření, návrh a výroba vlastní krabičky (oddělení senzoru od tepla desky), natočení vysvětlujícího videa |

---

## 🔧 2. Hardware a zapojení

### Seznam komponent

| Komponenta | Specifikace |
|---|---|
| **Mikrokontrolér** | Arduino Uno R4 WiFi – Renesas RA4M1, 48 MHz, 32 kB RAM, 5V logika, vestavěný Qwiic konektor |
| **Senzor** | LaskaKit BME280 – teplota, relativní vlhkost, barometrický tlak; napájení 3,3 V; I²C / Qwiic |
| **Displej** | 0,96″ OLED, 128×64 px, řadič SSD1306, I²C |
| **Propojení** | Qwiic (µŠup) kabel pro senzor, DuPont vodiče pro displej |

### Blokové schéma

```mermaid
flowchart LR
    S["🌡️ LaskaKit BME280<br/>(adresa 0x76)"]
    A["🧠 Arduino Uno R4 WiFi<br/>čtení dat · přepočet tlaku · trend"]
    D["🖥️ OLED 128×64<br/>SSD1306 (adresa 0x3C)"]

    S -- "Qwiic / I²C (Wire1)" --> A
    A -- "I²C (Wire: SDA, SCL)" --> D
```

### Tabulka zapojení

Senzor se připojuje přes **vestavěný Qwiic konektor**, který je na Arduino Uno R4 WiFi vyveden na **sekundární sběrnici `Wire1`** (3,3 V). OLED displej používá **hlavní sběrnici `Wire`** (A4/A5), takže nevzniká kolize adres ani napěťových úrovní.

| Komponenta | Pin modulu | Pin Arduino Uno R4 WiFi | Poznámka |
|---|:-:|:-:|---|
| **LaskaKit BME280** | Qwiic (µŠup) | Qwiic (`Wire1`) | Napájení 3,3 V i data jedním kabelem |
| **OLED 128×64** | VCC | 3,3 V (nebo 5 V) | Napájení displeje |
| **OLED 128×64** | GND | GND | Společná zem |
| **OLED 128×64** | SDA | SDA (A4) | Datová linka sběrnice `Wire` |
| **OLED 128×64** | SCL | SCL (A5) | Hodinová linka sběrnice `Wire` |

---

## 🚧 3. Současný stav a postup řešení (1. pololetí)

Zdrojový kód: [`src/meteostanice.ino`](src/meteostanice.ino)

### ✅ Realizované kroky

- [x] **Návrh zapojení a rozdělení sběrnic I²C** – senzor BME280 přes Qwiic na `Wire1` (adresa `0x76`), displej SSD1306 na `Wire` (adresa `0x3C`).
- [x] **Programové vybavení** – Arduino IDE, C++; knihovny *Adafruit BME280*, *Adafruit GFX* a *Adafruit SSD1306*.
- [x] **Rozvržení displeje** – teplota, vlhkost, tlak i trend jsou čitelné současně na jedné obrazovce 128×64 px.
- [x] **Přepočet tlaku na hladinu moře** – barometrická rovnice se zadanou lokální nadmořskou výškou.
- [x] **Trend tlaku** – v pravidelném intervalu (časování přes `millis()`) se ukládá vzorek tlaku a porovnává s aktuální hodnotou; výsledkem je indikátor změny počasí.
- [ ] Fotodokumentace a výstup programu *(doplnit před odevzdáním)*

### 🧩 Řešené technické problémy

#### Sekundární sběrnice `Wire1` u Qwiic konektoru

Standardní inicializace `bme.begin(0x76)` hledá senzor jen na hlavní sběrnici `Wire` (piny A4/A5). Pro komunikaci přes Qwiic konektor bylo nutné inicializovat `Wire1` a předat sběrnici knihovně:

```cpp
Wire1.begin();
if (!bme.begin(0x76, &Wire1)) {
  // senzor nenalezen
}
```

#### Stabilita při provozu 24/7

Místo blokujícího `delay()` jsou měření i aktualizace trendu řešeny **neblokujícím časovačem `millis()`**, což zajišťuje spolehlivý nepřetržitý běh.

```cpp
if (millis() - posledniMereni >= INTERVAL_MERENI) {
  posledniMereni = millis();
  // měření a překreslení displeje
}
```

### 📸 Fotodokumentace

> *(Sem před odevzdáním vlož fotku zapojeného Arduina s LaskaKit BME280 a OLED displejem a printscreen sériového monitoru / kódu.)*

<!-- ![Zapojení](docs/zapojeni.jpg) -->
<!-- ![Sériový monitor](docs/seriovy-monitor.png) -->

---

## 📚 4. Použité zdroje a citace

1. ARDUINO. *Arduino UNO R4 WiFi Documentation* [online]. 2024 [cit. 2026-12-14]. Dostupné z: <https://docs.arduino.cc/hardware/uno-r4-wifi/>
2. LASKAKIT. *LaskaKit BME280 Senzor tlaku, teploty a vlhkosti vzduchu* [online]. 2024 [cit. 2026-12-14]. Dostupné z: <https://www.laskakit.cz/laskakit-bme280-senzor-tlaku--teploty-a-vlhkosti-vzduchu/>
3. ADAFRUIT INDUSTRIES. *Adafruit BME280 Library* [online]. GitHub, 2024 [cit. 2026-12-14]. Dostupné z: <https://github.com/adafruit/Adafruit_BME280_Library>
4. ADAFRUIT INDUSTRIES. *Adafruit SSD1306 OLED Driver Library* [online]. GitHub, 2024 [cit. 2026-12-14]. Dostupné z: <https://github.com/adafruit/Adafruit_SSD1306>

---

## 📖 5. Doporučená literatura

1. ARDUINO. *Wire Library (I2C Communication)* [online]. Arduino Reference, 2024 [cit. 2026-12-14]. Dostupné z: <https://www.arduino.cc/reference/en/language/functions/communication/wire/>
2. TEXAS INSTRUMENTS. *Understanding the I2C Bus* [online]. Application Report SLVA704, 2015 [cit. 2026-12-14]. Dostupné z: <https://www.ti.com/lit/an/slva704.pdf>
3. ČESKÝ HYDROMETEOROLOGICKÝ ÚSTAV. *Meteorologický slovník výkladový a terminologický: Barometrický tlak a rosný bod* [online]. 2024 [cit. 2026-12-14]. Dostupné z: <https://slovnik.cmes.cz/>

---

## 🛠️ 6. Použité nástroje a poděkování

| Nástroj | Využití |
|---|---|
| **GitHub** | Verzování kódu, hosting dokumentace a GitHub Pages |
| **Arduino IDE** | Vývoj a nahrávání firmwaru v C++ |

**Poděkování:** Pro konzultaci zapojení sběrnice `Wire1`, kontrolu struktury dokumentace a vytvoření interaktivního HTML simulátoru byl využit AI asistent Google Gemini.
