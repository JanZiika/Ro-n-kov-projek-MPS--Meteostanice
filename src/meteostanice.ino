#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Nastavení OLED displeje 128x64 (připojený na hlavní sběrnici Wire - A4/A5)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C // Běžná I2C adresa OLED displeje (případně 0x3D)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_BME280 bme;

// Lokální nadmořská výška v metrech pro přepočet tlaku na hladinu moře (uprav podle svého bydliště)
const float NADMORSKA_VYSKA = 350.0;

// Časovací intervaly (neblokující běh přes millis)
const unsigned long INTERVAL_MERENI = 2000;       // Obnovení displeje každé 2 sekundy
const unsigned long INTERVAL_TREND = 1800000;     // Vyhodnocení trendu tlaku každých 30 minut (1 800 000 ms)

unsigned long posledniMereni = 0;
unsigned long posledniTrend = 0;

float referencniTlak = 0.0;
String trendText = "STALE -"; // Výchozí stav po zapnutí: ROSTE ^ / KLESA v / STALE -

void setup() {
  Serial.begin(115200);

  // Inicializace hlavní sběrnice I2C (Wire) pro OLED a sekundární sběrnice (Wire1) pro Qwiic konektor
  Wire.begin();
  Wire1.begin();

  // Inicializace OLED displeje
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("Chyba: OLED displej nenalezen!"));
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 25);
  display.println(F("Startuji stanici..."));
  display.display();

  // Inicializace senzoru LaskaKit BME280 přes Qwiic konektor na sběrnici Wire1 (adresa 0x76 nebo 0x77)
  if (!bme.begin(0x76, &Wire1) && !bme.begin(0x77, &Wire1)) {
    display.clearDisplay();
    display.setCursor(0, 16);
    display.println(F("Chyba senzoru BME280!"));
    display.println(F("Zkontroluj Qwiic kabel"));
    display.println(F("na sbernici Wire1."));
    display.display();
    Serial.println(F("Chyba: Senzor BME280 nenalezen na Wire1!"));
    while (true);
  }

  // Doporučené nastavení BME280 pro meteorologické měření
  bme.setSampling(Adafruit_BME280::MODE_NORMAL,
                  Adafruit_BME280::SAMPLING_X2,   // Teplota
                  Adafruit_BME280::SAMPLING_X16,  // Tlak
                  Adafruit_BME280::SAMPLING_X1,   // Vlhkost
                  Adafruit_BME280::FILTER_X16,
                  Adafruit_BME280::STANDBY_MS_500);

  // Uložení počátečního tlaku pro výpočet trendu
  float prvniTlakPa = bme.readPressure();
  referencniTlak = bme.seaLevelForAltitude(NADMORSKA_VYSKA, prvniTlakPa / 100.0F);
  
  aktualizujDisplej();
}

void loop() {
  unsigned long aktualniCas = millis();

  // Pravidelné čtení hodnot a překreslení displeje
  if (aktualniCas - posledniMereni >= INTERVAL_MERENI) {
    posledniMereni = aktualniCas;
    aktualizujDisplej();
  }

  // Vyhodnocení trendu změny tlaku v čase
  if (aktualniCas - posledniTrend >= INTERVAL_TREND) {
    posledniTrend = aktualniCas;
    
    float tlakPa = bme.readPressure();
    float tlakHladinaMore = bme.seaLevelForAltitude(NADMORSKA_VYSKA, tlakPa / 100.0F);
    float rozdilTlaku = tlakHladinaMore - referencniTlak;

    if (rozdilTlaku > 0.5) {
      trendText = "ROSTE ^";
    } else if (rozdilTlaku < -0.5) {
      trendText = "KLESA v";
    } else {
      trendText = "STALE -";
    }

    // Aktualizace referenčního tlaku pro další interval
    referencniTlak = tlakHladinaMore;
  }
}

void aktualizujDisplej() {
  float teplota = bme.readTemperature();
  float vlhkost = bme.readHumidity();
  float tlakPa = bme.readPressure();
  float tlakHladinaMore = bme.seaLevelForAltitude(NADMORSKA_VYSKA, tlakPa / 100.0F);

  // Výpis do sériového monitoru (hodí se pro printscreen do dokumentace)
  Serial.print(F("Teplota: ")); Serial.print(teplota, 1); Serial.print(F(" C | "));
  Serial.print(F("Vlhkost: ")); Serial.print(vlhkost, 0); Serial.print(F(" % | "));
  Serial.print(F("Tlak: ")); Serial.print(tlakHladinaMore, 1); Serial.print(F(" hPa | "));
  Serial.print(F("Trend: ")); Serial.println(trendText);

  // Vykreslení na OLED displej 128x64
  display.clearDisplay();

  // Horní lišta
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("METEOSTANICE  24/7"));
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // Hlavní údaj: Teplota velkým písmem
  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print(teplota, 1);
  display.setTextSize(1);
  display.print(F(" o")); // Symbol stupně
  display.setTextSize(2);
  display.print(F("C"));

  // Vlhkost vpravo vedle teploty
  display.setCursor(82, 16);
  display.print(vlhkost, 0);
  display.print(F("%"));

  // Oddělovací čára
  display.drawLine(0, 36, 128, 36, SSD1306_WHITE);

  // Spodní část: Přepočtený tlak a trend počasí
  display.setTextSize(1);
  display.setCursor(0, 42);
  display.print(F("Tlak:  "));
  display.print(tlakHladinaMore, 1);
  display.println(F(" hPa"));

  display.setCursor(0, 54);
  display.print(F("Trend: "));
  display.print(trendText);

  display.display();
}
