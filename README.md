<div align="center">

# 🌦️ Minimalistická stolní meteostanice

**Arduino Uno R4 WiFi · LaskaKit BME280 · OLED 0,96″**

![Platforma](https://img.shields.io/badge/platforma-Arduino%20Uno%20R4%20WiFi-00979D?logo=arduino&logoColor=white)
![Jazyk](https://img.shields.io/badge/jazyk-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Sběrnice](https://img.shields.io/badge/sběrnice-I²C%20%2F%20Qwiic-orange)
![Stav](https://img.shields.io/badge/stav-1.%20pololetí%20rozpracováno-yellow)

*Ročníkový projekt z předmětu **(MPS)** · školní rok 2026/2027*

<a href="https://janziika.github.io/Ro-n-kov-projek-MPS--Meteostanice/simulator.html">🎛️ <b>Spustit simulátor</b></a> · <a href="src/meteostanice.ino">💾 <b>Zdrojový kód</b></a>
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
| **2. pololetí** | do **14. 5. 2027** | Možnost vylepšení projektu: Odesílání dat přes integrované Wi-Fi na webové rozhraní s historií měření, návrh a výroba vlastní krabičky, zkrášlení zapojení, ukazování přesného času, data, možnost i jednoduchých statistik za poslední týden, měsíc, rok. |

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

- [x] **zapojení a rozdělení sběrnic I²C** – senzor BME280 přes Qwiic na `Wire1` (adresa `0x76`), displej SSD1306 na `Wire` (adresa `0x3C`).
- [x] **Programové vybavení** – Arduino IDE, C++; knihovny *Adafruit BME280*, *Adafruit GFX* a *Adafruit SSD1306*.
- [x] **Rozvržení displeje** – teplota, vlhkost, tlak i trend jsou čitelné současně na jedné obrazovce 128×64 px.
- [x] **Přepočet tlaku na hladinu moře** – barometrická rovnice se zadanou lokální nadmořskou výškou.
- [x] **Trend tlaku** – v pravidelném intervalu (časování přes `millis()`) se ukládá vzorek tlaku a porovnává s aktuální hodnotou; výsledkem je indikátor změny počasí.
- [X] Fotodokumentace a výstup programu.


### 🧩 Řešené technické problémy

### 🧩 Zdůvodnění konstrukce a řešené problematiky

#### 1. Proč je řešení navrženo právě tímto způsobem (zdůvodnění voleb)
* **Při zapojování, se mi podařilo odpálit(původní verzy nebyl použit konektor Qwiic, kvůli mé vlastní nepozornosti, jsem připojil modul na 5V a ne na 3.3V. Ponaučil jsem se ze své chyby a objednal jsem k modulu BME 280 i Qwiic konektor pro jednodušší zapojení) původní model BME 280 od Adafruit, díky tomu jsem musel koupit nový, vybral jsem si LaskaKit BME280 , kvůli tomu jsem musel čekat na tento modulVýběr senzoru LaskaKit BME280 místo DHT11/DHT22:** Levnější senzory řady DHT neměří barometrický tlak, mají pomalejší odezvu a nižší přesnost vlhkosti. BME280 měří všechny tři veličiny v jednom čipu a díky Qwiic konektoru odpadá pájení či riziko špatného kontaktu na nepájivém poli.
* **Oddělení I²C sběrnic (`Wire1` vs. `Wire`):** Qwiic konektor na Arduino Uno R4 WiFi pracuje na 3,3 V na sběrnici `Wire1`, zatímco OLED displej je zapojen na hlavní 5V/3,3V sběrnici `Wire` (piny `A4`/`A5`). Tím se eliminuje riziko kolize I²C adres i nutnost řešit převodník logických úrovní.
* **Jedna statická obrazovka bez tlačítek:** U stolní meteostanice pro provoz 24/7 je praktičtější vidět všechny klíčové údaje najednou na první pohled než mačkat tlačítka pro přepínání obrazovek (což zároveň zjednodušuje hardware a snižuje poruchovost).

#### 2. Vyřešené technické problémy při realizaci
* **Inicializace sekundární sběrnice `Wire1`:** Standardní příkaz `bme.begin(0x76)` hledá senzor pouze na hlavní sběrnici `Wire`. Pro komunikaci přes vestavěný Qwiic konektor bylo nutné v kódu explicitně spustit `Wire1.begin()` a předat odkaz knihovně pomocí `bme.begin(0x76, &Wire1)`.
* **Neblokující běh 24/7 přes `millis()`:** Použití funkce `delay()` by zastavilo vykonávání programu a znemožnilo plynulé rozšiřování o Wi-Fi komunikaci ve 2. pololetí. Čtení senzoru (každé 2 s) i vyhodnocování trendu tlaku (každých 30 min) je proto řízeno neblokujícím porovnáváním času přes `millis()`.

#### 3. Možné problematiky a limity současného prototypu (řešení ve 2. pololetí)
* **Ovlivnění teploty vlastním teplem elektroniky:** Při dlouhodobém provozu se stabilizátor napětí a Wi-Fi modul na desce Arduino Uno R4 WiFi mírně zahřívají. Pokud je senzor BME280 umístěn příliš blízko desky, může naměřená teplota vykazovat odchylku o +1 až +2 °C. Ve 2. pololetí bude tento problém vyřešen konstrukcí krabičky s tepelně oddělenou komorou a větracími otvory pro senzor.
* **Výpadek trendu po restartu napájení:** Protože se referenční tlak ukládá pouze do operační paměti RAM, po odpojení napájení se historie vynuluje a stanice musí 30 minut počkat na první srovnávací vzorek.
* **Vypalování OLED displeje při provozu 24/7:** Dlouhodobé statické zobrazení stejných pixelů může po měsících provozu snižovat jejich jas (řešitelné např. mírným posunem obrazu o 1–2 pixely nebo nočním ztlumením jasu).

### 📸 Fotodokumentace

> <img width="1918" height="1049" alt="image" src="https://github.com/user-attachments/assets/75e20310-e347-4a39-973d-9199f44f8c0b" />
<img width="1238" height="924" alt="image" src="https://github.com/user-attachments/assets/0fc61360-40a1-4ab6-bea7-2d4f5a3f7c5c" />
<img width="588" height="836" alt="image" src="https://github.com/user-attachments/assets/a116d85e-9c56-4fca-9d99-d66ddd3fa8ea" />
<img width="1109" height="815" alt="image" src="https://github.com/user-attachments/assets/9fb8ac3a-21cc-48c2-aec3-9a1f483fa656" />
<img width="1408" height="1035" alt="image" src="https://github.com/user-attachments/assets/067d9c43-2115-4d38-93b2-573f453057fc" />
<img width="795" height="583" alt="image" src="https://github.com/user-attachments/assets/49241bb6-eb9e-4ff7-a6f0-2a68d10bc9a6" />

**Odkaz na video:** [Přehrát videoprezentaci projektu](https://drive.google.com/file/d/1LKZMHjQ5yOKV77Oozv72zJ-lBr5YcsWp/view?usp=sharing)



<!-- ![Zapojení](docs/zapojeni.jpg) -->
<!-- ![Sériový monitor](docs/seriovy-monitor.png) -->

---

## 📚 4. Použité zdroje a citace

1. ARDUINO. *Arduino UNO R4 WiFi Documentation* [online]. 2024 [cit. 2026-12-14]. Dostupné z: <https://docs.arduino.cc/hardware/uno-r4-wifi/>
2. LASKAKIT. *LaskaKit BME280 Senzor tlaku, teploty a vlhkosti vzduchu* [online]. 2024 [cit. 2026-12-14]. Dostupné z: <https://github.com/LaskaKit/BME280-temp-hum-press-Sensor>
3. ADAFRUIT INDUSTRIES. *Adafruit BME280 Library* [online]. GitHub, 2024 [cit. 2026-12-14]. Dostupné z: <https://github.com/adafruit/Adafruit_BME280_Library>
4. ADAFRUIT INDUSTRIES. *Adafruit SSD1306 OLED Driver Library* [online]. GitHub, 2024 [cit. 2026-12-14]. Dostupné z: <https://github.com/adafruit/Adafruit_SSD1306>

---

## 📖 5. Doporučená literatura

1. ARDUINO. *Wire Library (I2C Communication)* [online]. Arduino Reference, 2024 [cit. 2026-12-14]. Dostupné z: <https://www.arduino.cc/reference/en/language/functions/communication/wire/>

---

## 🛠️ 6. Použité nástroje a poděkování

| Nástroj | Využití |
|---|---|
| **GitHub** | Verzování kódu, hosting dokumentace a GitHub Pages |
| **Arduino IDE** | Vývoj a nahrávání firmwaru v C++ |
|**Zkušenosti Martina Kříže**| Když jsem byl ve 2. ročníku na praxích, dost mi s Arduinem pomáhal.
|**Google.Gemini**| Grafická úprava README.md a vytvoření simulátoru.

**Poděkování:** 
„Vše, co jsem se o Arduinu naučil, mě naučil **Michal Kříž** (kolega mého táty) a tímto bych mu chtěl poděkovat.“ 
Velké díky také patří firmě LaskaKit, díky její rychlé doručovací službě, jsem mohl dost rychle pokračovat v ročníkovém projektu.
