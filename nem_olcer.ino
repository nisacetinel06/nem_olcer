// Nem olcer: DHT11 + LED + web sayfasi
// Baglanti: sensor S -> 2, orta -> 5V, - -> GND | LED (220 ohm direncle) -> 8

#include <DHT.h>
#include <EEPROM.h>

const int LED = 8;
DHT dht(2, DHT11);

int esik = 60;        // nem bunu gecince LED yanar (sayfadan degisir)
char mod = 'A';       // A: otomatik, 1: hep acik, 0: hep kapali
float nem = 0;
String komut = "";
unsigned long sonOlcum = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LED, OUTPUT);
  dht.begin();

  // Son ayarlanan sinir kartin hafizasinda durur, elektrik kesilse de silinmez
  int kayitli = EEPROM.read(0);
  if (kayitli >= 1 && kayitli <= 99) esik = kayitli;
}

void loop() {
  // Sayfadan gelen komutlari oku
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      komutuUygula();
      komut = "";
    } else if (komut.length() < 8) {
      komut += c;
    }
  }

  // 2 saniyede bir olc
  if (millis() - sonOlcum >= 2000) {
    sonOlcum = millis();
    olc();
  }
}

void olc() {
  float yeniNem = dht.readHumidity();
  float sicaklik = dht.readTemperature();

  if (isnan(yeniNem) || isnan(sicaklik)) {
    Serial.println("Sensor okunamadi");
  } else {
    nem = yeniNem;
    Serial.print("Nem: %");
    Serial.print(nem);
    Serial.print("  Sicaklik: ");
    Serial.println(sicaklik);
  }
  ledVeDurum();
}

// E65 -> siniri 65 yap | LA, L1, L0 -> LED otomatik, acik, kapali
void komutuUygula() {
  if (komut.length() < 2) return;

  if (komut[0] == 'E') {
    int yeni = komut.substring(1).toInt();
    if (yeni >= 1 && yeni <= 99) {
      esik = yeni;
      EEPROM.update(0, esik);
    }
  } else if (komut[0] == 'L') {
    char m = komut[1];
    if (m == 'A' || m == '1' || m == '0') mod = m;
  }
  ledVeDurum();
}

void ledVeDurum() {
  bool yansin = (mod == '1') || (mod == 'A' && nem > esik);
  digitalWrite(LED, yansin ? HIGH : LOW);

  Serial.print("Durum: Esik=");
  Serial.print(esik);
  Serial.print(" Mod=");
  Serial.print(mod);
  Serial.print(" Led=");
  Serial.println(yansin ? 1 : 0);
}
