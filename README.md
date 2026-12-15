# Nem Ölçer

Arduino ve DHT11 sensörüyle odanın nemini ve sıcaklığını ölçen bir proje. Nem, belirlenen sınırı geçince LED yanar. Ölçümler USB üzerinden bir web sayfasına aktarılır; sayfada grafikler görülür, sınır değiştirilir ve LED kontrol edilir.

İnternet, Wi-Fi modülü veya sunucu gerekmez.

| Dosya | Görevi |
|---|---|
| `nem_olcer.ino` | Arduino'ya yüklenen kod |
| `nem-paneli-2.html` | Tarayıcıda açılan panel |

## Gerekli malzemeler

| Malzeme | Adet | Not |
|---|---|---|
| Arduino Uno | 1 | 5V ile çalışan Nano veya Mega da olur |
| DHT11 modülü (3 bacaklı) | 1 | Nem ve sıcaklık sensörü |
| LED | 1 | Rengi fark etmez |
| 220 Ω direnç | 1 | LED'i korur |
| Breadboard | 1 | Lehimsiz bağlantı için |
| Jumper kablo | 5-6 | |
| USB kablosu | 1 | Yalnızca şarj değil, **veri** de taşıyan bir kablo |

## Elektronik nasıl çalışıyor?

```mermaid
flowchart LR
    D[DHT11 sensör] -->|"veri, pin 2"| A[Arduino]
    A -->|"pin 8"| R[220 Ω direnç] --> L[LED]
    A <-->|"USB, 9600 baud"| W[Web paneli]
```

**DHT11 sensörü.** İçinde neme duyarlı bir eleman, sıcaklığı algılayan bir termistör ve küçük bir çip bulunur. Çip ölçümü sayıya çevirir ve tek bir veri kablosundan Arduino'ya gönderir. Bu yüzden sensör analog pine değil, dijital **pin 2**'ye bağlanır. DHT11 yavaş bir sensördür; kod 2 saniyede bir ölçüm alır. Tipik hata payı nemde ±%5, sıcaklıkta ±2 °C'dir.

**Arduino.** Sensörü okur, nemi sınırla karşılaştırır ve LED'e karar verir. Sınırı kalıcı hafızasında (EEPROM) saklar, yani elektrik kesilse de ayar silinmez. Panel kapalıyken de çalışır; güç alması yeterlidir.

**LED ve direnç.** Pin 8, LED yanacağı zaman 5V verir. LED akımı kendi başına sınırlayamaz, doğrudan bağlanırsa hem LED hem de Arduino pini zarar görebilir. Direnç akımı güvenli seviyeye indirir. Yaklaşık 2V'luk bir LED için:

```
(5V - 2V) / 220 Ω ≈ 14 mA
```

**USB.** Hem devreyi besler hem de ölçümleri ve komutları taşır.

## Devreyi kurma

> Kabloları takarken Arduino'nun USB'sini çıkarın.

| Parça | Bacak | Arduino |
|---|---|---|
| DHT11 | S (sinyal) | Pin 2 |
| DHT11 | Orta | 5V |
| DHT11 | − | GND |
| LED | Uzun bacak (+) | 220 Ω direnç üzerinden pin 8 |
| LED | Kısa bacak (−) | GND |

```
Arduino                      DHT11 modülü
  Pin 2 -------------------- S
  5V    -------------------- orta
  GND   --+----------------- -
          |
          +---- kısa bacak [LED] uzun bacak ---- [220 Ω] ---- Pin 8
```

1. Sensörün üç bacağını breadboard'da **farklı** sıralara takın.
2. Sensörü tabloya göre bağlayın.
3. LED'in uzun bacağını dirence, direncin diğer ucunu pin 8'e bağlayın.
4. LED'in kısa bacağını GND'ye bağlayın.
5. 5V ile GND'nin birbirine değmediğini kontrol edip USB'yi takın.

> **Dikkat:** Bacak sırası üreticiye göre değişebilir. Modülün üzerindeki `S`, `+`/`VCC` ve `-`/`GND` yazılarına bakın; tabloyla uyuşmuyorsa modüldeki yazıya uyun. Ters bağlantı sensörü bozabilir.
>
> Modül yerine 4 bacaklı çıplak DHT11 kullanıyorsanız veri bacağı ile 5V arasına 10 kΩ direnç ekleyin.

## Çalıştırma

### 1. Projeyi indirin

```bash
git clone https://github.com/nisacetinel06/nem_olcer.git
```

Git yoksa sayfanın üstündeki **Code > Download ZIP** ile indirip klasörü çıkarın.

### 2. Arduino IDE'yi hazırlayın

1. [Arduino IDE](https://www.arduino.cc/en/software)'yi kurun.
2. `nem_olcer.ino` dosyasını açın. IDE dosyayı aynı adlı bir klasöre taşımak isterse kabul edin.
3. **Araçlar > Kütüphaneleri Yönet** menüsünde `DHT sensor library` (Adafruit) kütüphanesini aratıp kurun. Ek kütüphaneler sorulursa **Install All** deyin. `EEPROM` kütüphanesi hazır gelir.

### 3. Kodu yükleyin

1. Arduino'yu USB ile bilgisayara bağlayın.
2. **Araçlar > Kart** menüsünden kartınızı seçin (ör. Arduino Uno).
3. **Araçlar > Port** menüsünden Arduino'nun portunu seçin (Windows'ta ör. `COM3`).
4. **Yükle** (→) düğmesine basın.

### 4. Sensörü test edin

**Araçlar > Seri Port Ekranı**'nı açın ve hızı **9600 baud** yapın. 2 saniyede bir şuna benzer satırlar gelmelidir:

```
Nem: %52.00  Sicaklik: 23.40
Durum: Esik=60 Mod=A Led=0
```

Sensöre nefes verdiğinizde nem yükselir; sınırı geçince LED yanar.

### 5. Paneli açın

1. **Seri Port Ekranı'nı kapatın.** Portu aynı anda tek program kullanabilir.
2. `nem-paneli-2.html` dosyasını bilgisayarda **Chrome veya Edge** ile açın.
3. **Arduino'ya bağlan** düğmesine basıp listeden portu seçin.

Devreniz hazır değilse **Örnek veriyle dene** düğmesiyle paneli Arduino olmadan görebilirsiniz.

## Panelde neler var?

- **Grafikler:** son 5 dakika veya son 24 saat.
- **Nem sınırı:** %20-90 arasında ayarlanır, başlangıçta %60'tır.
- **LED:** *Otomatik* (nem sınırı geçince yanar), *Açık* veya *Kapalı*.
- **Sesli uyarı:** sınır geçilince ses çalar.
- **Bugün:** en düşük, ortalama ve en yüksek değerler.
- **Kayıtları indir:** son 7 günün dakikalık kayıtları, Excel'de açılan CSV dosyası olarak.

Kayıtlar yalnızca kullandığınız tarayıcıda saklanır ve sadece panel bağlıyken tutulur. Tarayıcı verilerini silerseniz kayıtlar da silinir.

## Seri port komutları

Panel Arduino'ya bu komutları gönderir. Seri Port Ekranı'ndan elle de yazabilirsiniz; satır sonu ayarı **Yeni Satır (New Line)** olmalıdır.

| Komut | Etkisi |
|---|---|
| `E65` | Sınırı %65 yapar (1-99 arası) |
| `LA` | LED otomatik |
| `L1` | LED hep açık |
| `L0` | LED hep kapalı |

Sınır kalıcıdır. LED modu ise Arduino her yeniden başladığında otomatiğe döner.

## Sorun giderme

| Sorun | Çözüm |
|---|---|
| `DHT.h: No such file or directory` | `DHT sensor library` kütüphanesini kurun. |
| Port listede görünmüyor | Veri taşıyan bir USB kablosu deneyin. Klon kartlarda CH340 sürücüsü gerekebilir. |
| "Sensor okunamadi" | S bacağının pin 2'de olduğunu, 5V ve GND bağlantılarını kontrol edin. |
| "Port açılamadı" | Seri Port Ekranı'nı ve paneli açık tutan diğer sekmeleri kapatın. |
| "Bu tarayıcı USB'den okuyamıyor" | Sayfayı bilgisayarda Chrome veya Edge ile açın. |
| Ekranda anlamsız karakterler var | Hızı 9600 baud yapın. |
| LED hiç yanmıyor | `L1` gönderin veya panelde *Açık*'ı seçin. Yine yanmıyorsa LED'in yönünü ve direnci kontrol edin. |
