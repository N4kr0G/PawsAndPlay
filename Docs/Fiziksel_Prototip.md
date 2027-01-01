# Fiziksel Prototip: ESP32 Mama Kabı + Oyun

Hedef: Oyunda 10 puan toplanınca **[F]** ile gerçek bir kaptan bir porsiyon mama düşsün.
Firmware ve oyun tarafı hazır. Bu belge, kabı kurup oyuna bağlamak için gereken her adımı sırayla verir.

## 1. Malzemeler

| Parça | Not |
|---|---|
| ESP32 DevKit (ESP32-WROOM-32) | USB veri kablosu ile (yalnız şarj kablosu çalışmaz) |
| Servo motor: SG90 ya da MG90S | MG90S metal dişli, mamayı daha iyi iter |
| 5 V güç | Telefon şarj adaptörü + kesilmiş USB kablosu ya da 5 V adaptör. Servo için ayrı güç daha kararlı |
| Jumper kablolar (dişi–dişi, erkek–dişi) | 3–6 adet |
| Hazne | 0,5–1 L plastik şişe ya da kavanoz |
| Kapak | Karton / ince plastik parça (servo koluna yapışır) |
| Mama kabı | Küçük kase |
| Sıcak silikon / bant | Montaj için |

## 2. Bağlantı

```text
Servo sinyal (turuncu/sarı)  ->  ESP32 GPIO13
Servo VCC   (kırmızı)        ->  5 V  (ayrı adaptör ya da ESP32 VIN/5V pini)
Servo GND   (kahverengi)     ->  GND  (ESP32 GND ile ORTAK olmalı)
```

- Servo ayrı adaptörden besleniyorsa adaptörün GND'si ile ESP32'nin GND'si **mutlaka** birleştirilmeli; yoksa servo titrer ya da hiç dönmez.
- Servoyu ESP32'nin 3.3 V pinine bağlamayın.

## 3. Montaj

### 3a. 3D baskı gövde (önerilen)

Parçalar `Hardware/Enclosure/` klasöründe. Kaynak dosya `PawsAndPlay_Feeder.blend`; kapak açılma animasyonu kare 1–60 arasındadır. Ölçüler mm'dir ve STL'ler baskı yönünde kaydedilmiştir.

| Dosya | Parça | Ölçü (mm) | Baskı yönü |
|---|---|---|---|
| `Govde_Stand.stl` | Gövde: üst tabla, yan/arka duvar, servo yuvası | 110×110×95 | Tabla tabanda (ters) |
| `Hazne_Hopper.stl` | Huni şeklinde hazne ve oluk | 90×90×116 | Dik, oluk tabanda |
| `Kapak_Lid.stl` | Hazne kapağı | 94×94×10,5 | Düz yüz tabanda |
| `Klape_Flap.stl` | Servo koluna vidalanan klape | 52×32×1 | Düz |
| `Kase_Bowl.stl` | Mama kabı | Ø80×30 | Dik |

Önerilen ayar: PLA, 0,2 mm katman, %20 dolgu, 3 duvar, destek gerekmez (hazne eğimi 41°).

Baskı üç tablaya bölünür:

| Tabla | Parçalar | Not |
|---|---|---|
| 1 | Kapak, klape, kase | Ek ayar gerekmez |
| 2 | Gövde | USB deliği ve servo yuvasındaki kısa köprüler (en çok 16 mm) desteksiz çıkar |
| 3 | Hazne | **5–8 mm brim açın**: parça 116 mm yüksek, tablaya temas alanı ise yaklaşık 3 cm² |

Önce gövdeyi basıp servoyu yuvasında deneyin. Servo oturmazsa yalnızca gövdenin yeniden basılması gerekir.

1. Hazneyi gövdenin üst tablasına oturtun; oluk tabladaki 31 mm'lik kare delikten aşağı iner (her yanda 0,5 mm boşluk).
2. Servoyu tablanın altındaki yuvaya **mili aşağı bakacak şekilde** aşağıdan takın, iki vidayla sabitleyin. Kablo yuvanın yanındaki yarıktan çıkar.
3. Servo kolunu mile takın, klapeyi kola vidalayın. Kapalıyken (0°) klape oluğu alttan kapatmalı; açıkken (90°) öne döner ve mama kaba düşer.
4. ESP32'yi arka duvara çift taraflı bantla yapıştırın; USB kablosu arka duvardaki delikten çıkar.
5. Kabı oluğun altına, önden yerleştirin.

Servo yuvası SG90/MG90S standart ölçülerine göredir (gövde 22,8×12,2 mm, vida aralığı 27,8 mm). Basmadan önce kendi servonuzu kumpasla ölçün. Klape, servo kolu için mil ucunun 2 mm altında, oluğun 3 mm altında durur. Klape oluğa değmiyorsa ya da sürtüyorsa servo kolu ile klape arasına pul koyarak yüksekliği ayarlayın.

Baskı boşlukları: kapak dudağı 83,6 mm, hazne iç ağzı 84,5 mm (her yanda ~0,45 mm). Servonun kulakçık alt yüzünden gövde dibine kadar olan ölçü **17 mm'den az** olmalıdır; fazlaysa servo üst tablaya dayanır.

Vida delikleri: servo sabitleme Ø2,1 mm (2 mm sac vidası dişini kendi açar), klape–servo kolu 2,3 mm genişliğinde yarık (merkezden 5–15 mm; vida koldaki deliğe göre kaydırılır, vida başı 2,3 mm'den geniş olmalı), klape ortası Ø4,5 mm (servo mil vidasının başı için). Eski baskıda delikler darsa servo deliklerini 2 mm, eski klapedeki iki deliği 2,3–2,5 mm matkapla elle genişletin.

### 3b. Şişeyle basit düzen (yazıcı yoksa)

1. Şişeyi ağzı aşağı bakacak şekilde bir standa sabitleyin (kutu, karton ya da tahta).
2. Şişe ağzının hemen altına servoyu sabitleyin; servo kolu ağzı kapatacak bir kapak taşısın.
3. Kapak kapalıyken (0°) ağız kapalı, açıkken (90°) mama akacak şekilde ayarlayın.
4. Şişenin altına mama kabını koyun.

Açı tersse `ESP32Feeder.ino` içinde `CLOSED_ANGLE` ve `OPEN_ANGLE` değerlerini değiştirin.

## 4. Firmware'i Yükleme

1. `Hardware/ESP32Feeder/secrets.example.h` dosyasını aynı klasöre `secrets.h` adıyla kopyalayın ve doldurun:
   - `WIFI_SSID`, `WIFI_PASS`: Laptopun bağlı olduğu Wi-Fi (2.4 GHz olmalı; ESP32 5 GHz ağa bağlanamaz).
   - `FEEDER_KEY`: Uzun rastgele bir anahtar. Oyunda da aynısı yazılacak.
2. ESP32'yi USB ile laptopa takın.
3. **Arduino IDE ile:** *ESP32 by Espressif* kart paketi + *ESP32Servo* kütüphanesi → kart: *ESP32 Dev Module* → `ESP32Feeder.ino` → Yükle.
   **Arduino CLI ile:**
   ```powershell
   arduino-cli core install esp32:esp32
   arduino-cli lib install ESP32Servo
   arduino-cli board list
   arduino-cli compile --fqbn esp32:esp32:esp32 Hardware/ESP32Feeder
   arduino-cli upload  --fqbn esp32:esp32:esp32 -p COM5 Hardware/ESP32Feeder
   ```
   (`COM5` yerine `board list` çıktısındaki portu yazın. Yükleme başlamazsa karttaki **BOOT** düğmesini basılı tutun.)
4. Seri monitör (115200 baud): `IP: 192.168.x.x` ve `Adres: http://paws-feeder.local` satırları görünmeli.

## 5. Cihazı Tek Başına Deneme

- Tarayıcıda `http://paws-feeder.local/status` (ya da `http://<ip>/status`) → `{"portionsToday":0,"maxPerDay":20,"cooldownLeft":0}`
- Mama dökme:
  ```powershell
  curl.exe -X POST -H "X-Feeder-Key: <anahtar>" http://paws-feeder.local/feed
  ```
  Servo açılıp kapanmalı. 60 sn dolmadan tekrar → 429.

## 6. Oyunu Kaba Bağlama

Ayarı şu dosyaya yazın (dosya yoksa oluşturun):

- Editörden oynarken: `PawsAndPlay/Saved/Config/WindowsEditor/Game.ini`
- Paketlenmiş `.exe` ile: `%LOCALAPPDATA%\PawsAndPlay\Saved\Config\Windows\Game.ini`

```ini
[/Script/PawsAndPlay.PawsGameMode]
FeederUrl="http://paws-feeder.local"
FeederKey=<secrets.h içindeki FEEDER_KEY>
```

Adresin tırnakları şarttır: Unreal, tırnaksız `//` işaretini yorum sayar ve oyun **ÇEVRİMDIŞI** kalır. `.local` adı çözülmezse `FeederUrl="http://<seri monitördeki IP>"` yazın. Laptop ve ESP32 **aynı Wi-Fi**'da olmalı.

### 6a. Yedek: Arduino Uno ile, USB üzerinden

ESP32 yoksa Wi-Fi'sız bir Arduino Uno/Nano (ATmega328P) da kullanılabilir. Laptoptaki `Tools/arduino_bridge.py`, oyuna ESP32 ile aynı HTTP API'yi sunar ve istekleri USB'den Arduino'ya iletir; bekleme ve günlük limit yine kartta uygulanır.

1. USB takılı değilken servoyu bağlayın: kahverengi → `GND`, kırmızı → `5V`, turuncu → `~9`. Tek bir küçük servo (SG90) için ayrı adaptör gerekmedi.
2. Kodu yükleyin (`COM8` yerine kendi portunuz) ve laptopa `pyserial` kurun:
   ```powershell
   arduino-cli core install arduino:avr
   arduino-cli compile --fqbn arduino:avr:uno Hardware/ArduinoFeeder
   arduino-cli upload  --fqbn arduino:avr:uno -p COM8 Hardware/ArduinoFeeder
   python -m pip install pyserial
   ```
3. `Tools/sunum_baslat.bat` ayarı yazar, köprüyü ve paketlenmiş oyunu açar. `Tools/sunum_simulasyon.bat` oyunu makine olmadan açar.

Kart her yeniden bağlandığında porsiyon sayacı ve bekleme süresi sıfırlanır.

## 7. Sunum Kontrol Listesi

- [ ] Hazne dolu, kase yerinde, servo güçte.
- [ ] Seri monitörde IP göründü; tarayıcıda `/status` açılıyor.
- [ ] Oyunda sağ üst **yeşil** "Cihaz: ÇEVRİMİÇİ".
- [ ] 10 puan topla → **[F]** → servo açılır, mama düşer, ekranda "MAMA DÖKÜLDÜ!".
- [ ] Hemen tekrar **[F]** → turuncu geri sayım; puan düşmez.
- [ ] ESP32'nin fişini çek → kırmızı "ÇEVRİMDIŞI"; puan düşmez.
- [ ] Yedek: Wi-Fi sorun çıkarırsa `FeederUrl` boş bırakılır → SİMÜLASYON modu + önceden çekilmiş video.

## 8. Sorun Giderme

| Belirti | Çözüm |
|---|---|
| Seri monitörde sonsuz `.....` | Wi-Fi adı/şifre yanlış ya da ağ 5 GHz |
| Oyunda ÇEVRİMDIŞI | Aynı ağda mı? `.local` yerine IP deneyin; okul ağı cihazlar arası trafiği engelliyorsa telefondan hotspot açın |
| "Cihaz anahtarı hatalı" | `FeederKey` ile `FEEDER_KEY` birebir aynı olmalı |
| Servo titriyor / ESP32 yeniden başlıyor | Servoya ayrı 5 V verin, GND'leri birleştirin |
| Çok / az mama | `OPEN_MS` değerini değiştirin (şu an 2000 ms, en çok 4000). `Hardware/ServoAyar` koduyla Serial Monitor'den `s1500`, `t` yazarak canlı deneyebilirsiniz |
