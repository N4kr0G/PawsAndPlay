# Paws & Play

Oyun oynayarak uzaktaki gerçek bir otomatik mama kabından sokak hayvanlarına mama döken Unreal Engine 5 prototipi.

> **Proje durumu:** Final teslim hazırlığı (v1.0 adayı)  
> **Hedef platform:** Windows PC + Arduino Uno mama kabı (USB); ESP32 (Wi-Fi) yazılımı da depoda  
> **Motor:** Unreal Engine 5.4 (C++)

---

## Genel Bakış

Paws & Play, kısa bir oyun oturumunu gerçek dünyada görülebilir bir sonuca bağlar. Oyuncu sahnede mama taneleri toplayarak veya reklam izleyerek **Mama Puanı** kazanır. Yeterli puana ulaşınca **[F] Mama dök** der; oyun mama makinesine istek gönderir, servo klapeyi açar ve bir porsiyon mama kaba düşer.

Makine şu an laptopa USB ile bağlı bir **Arduino Uno** ile çalışıyor. İlk tasarımdaki ESP32 kartı Wi-Fi'a bağlandıktan sonra montaj sırasında arızalandı; oyunun kodu değişmeden Arduino'ya geçildi.

Cihazın durumu (bugünkü porsiyon sayısı, bekleme süresi, çevrimiçi/çevrimdışı) oyuna geri gelir ve oyuncunun mama dökme imkânını belirler.

**Seçilen kapsam:** *Oyun dışı veri* + *Probleme çözüm*.

## Ekip

| Üye | GitHub | Rol |
|---|---|---|
| Gürkan Lale | [@N4kr0G](https://github.com/N4kr0G) | Oyun programlama: C++ oyun döngüsü, arayüz, cihaz HTTP istemcisi; mama makinesinin baskısı, montajı ve Arduino/USB bağlantısı |
| Kaan Efe Çolakoğlu | [@kaanefecolakoglu7-lab](https://github.com/kaanefecolakoglu7-lab) | Donanım: ESP32 firmware ve cihaz limitleri; montaj ve servo ayarı sırasında uzaktan araştırma desteği |

## Amaç ve Hedefler

- **Hedef kitle:** Sokak hayvanlarına ve barınaklara uzaktan katkı vermek isteyen, kısa oturumlarda oynayan genç yetişkin kullanıcılar.
- **Problem:** Mama noktalarının düzenli doldurulması emek ve maliyet gerektirir; bağışçılar katkılarının somut sonucunu çoğu zaman göremez.
- **Çözüm:** Oyundaki puan harcama, gerçek dünyada bir porsiyon mamaya dönüşür.
- **Güvenlik:** Hayvanın aşırı beslenmesini önleyen limitler oyunda değil **cihazda** uygulanır.
- **Başarı göstergesi:** Test oyuncusunun yönlendirme olmadan 3 dakika içinde ilk porsiyonu dökebilmesi; cihazın limitler dışında hiç mama dökmemesi.

## Oynanış

**Çekirdek döngü:** Gez → mama tanesi topla (+1) / reklam izle (+5) → 10 puana ulaş → mama dök → cihaz onaylar → tekrar.

| Tuş | Eylem |
|---|---|
| WASD / fare | Hareket / kamera |
| Boşluk | Zıpla |
| E | Reklam izle (+5 puan, 30 sn bekleme) |
| F | 1 porsiyon mama dök (10 puan) |

**Kurallar**

- Puan yalnızca cihaz `200` döndüğünde düşülür; bağlantı hatası, bekleme veya limit durumunda puan korunur.
- Cihaz porsiyonlar arasında 10 sn bekler ve günde en fazla 20 porsiyon döker. Oyun çok sayıda istek gönderse bile cihaz reddeder.

**Veri akışı**

```text
UE5 oyun ──POST /feed (X-Feeder-Key)──▶ arduino_bridge.py ──USB──▶ Arduino Uno ──▶ servo klape ──▶ mama kabı
        ◀──GET /status (10 sn'de bir)── {"portionsToday","maxPerDay","cooldownLeft"}
```

`arduino_bridge.py` laptopta çalışır ve oyuna ESP32 ile aynı HTTP API'yi sunar. ESP32 kullanıldığında oyun aynı istekleri Wi-Fi üzerinden doğrudan karta gönderir.

**Veri yokken:** `FeederUrl` boşsa oyun **SİMÜLASYON** modunda çalışır (donanımsız demo). URL girili ama cihaz yanıt vermiyorsa arayüzde kırmızı “ÇEVRİMDIŞI” görünür ve puan harcanmaz.

## Mevcut Kapsam

Proje adım adım geliştiriliyor. Aşağıdaki tablo şu anki durumu gösterir.

| Alan | Açıklama | Durum |
|---|---|---|
| Oyun döngüsü | Mama tanesi toplama, puan, mama dökme | Tamamlandı |
| Arayüz (HUD) | Puan, ilerleme çubuğu, cihaz durumu, reklam ekranı | Tamamlandı |
| Başlangıç menüsü | Oyna / Nasıl Oynanır / Çıkış; oyun menü kapanana kadar duraklatılır | Tamamlandı |
| Simülasyon modu | Donanım olmadan oynanabilir demo | Tamamlandı |
| Arduino Uno yazılımı ve USB köprüsü | `/status` ve `/feed` uçları, bekleme ve günlük limit (limitler kartta) | Tamamlandı |
| ESP32 firmware | Aynı uçlar, Wi-Fi üzerinden | Yazıldı; kart Wi-Fi'a bağlandı, uçlar denenemeden arızalandı |
| Gönüllü karakter ve park | Blender'da üretilen kıyafet, park seti, kedi ve köpekler | Tamamlandı |
| Paketlenmiş sürüm | Windows Shipping `.exe` (simülasyon modunda çalışır) | Tamamlandı |
| 3D baskı gövde | Hazne, kapak, servo klapesi, gövde ve kase (STL) | Basıldı |
| Donanım montajı | Kap, servo ve klape; oyundan [F] ile gerçek mama dökülüyor | Tamamlandı |
| Porsiyon kalibrasyonu | Klape 2 sn açık kalıyor; dökülen miktar henüz tartılmadı | Sürüyor |
| Kullanıcı testi | En az 3 kullanıcı ile test ve düzeltmeler | Planlandı |
| Gerçek reklam | Simüle reklam yerine reklam SDK'sı | Planlandı |
| Uzak erişim | Farklı ağlardan cihaza bağlanma | Planlandı |

## Teknoloji Yığını

| Teknoloji | Amaç |
|---|---|
| [Unreal Engine 5.4](https://www.unrealengine.com/) | Oyun motoru |
| C++ | Oyun mantığı, arayüz ve HTTP istemcisi |
| Arduino Uno (ATmega328P) | Servoyu sürer, bekleme ve günlük limiti uygular |
| Python 3 + pyserial | Oyun ile Arduino arasındaki USB köprüsü |
| ESP32 DevKit | Wi-Fi'lı sürüm: karttaki HTTP sunucusu |
| SG90 / MG90S servo | Mama kapağını açıp kapatma |
| ESP32Servo kütüphanesi | ESP32 sürümünde servo kontrolü |
| Blender 5.3 + Python | Karakter kıyafeti, park seti ve mama kabı gövdesinin betikle modellenmesi |
| 3D yazıcı (PLA) | Mama kabı gövdesinin basılması |

## Başlangıç

### Gereksinimler

- Unreal Engine **5.4**
- Visual Studio 2022 (veya Build Tools), “C++ ile masaüstü geliştirme” iş yükü
- Git
- Donanım için (isteğe bağlı): Arduino Uno ve USB kablosu (ya da ESP32 DevKit), SG90/MG90S servo, 3D baskı mama haznesi, Arduino IDE veya `arduino-cli`, Python 3 ve `pyserial`

### Depoyu Klonlama

```bash
git clone https://github.com/N4kr0G/PawsAndPlay.git
cd PawsAndPlay
```

### Hazır Sürümü Çalıştırma

Derleme gerekmez: paketlenmiş klasördeki `PawsAndPlay.exe` dosyasını açın. Oyun varsayılan olarak **SİMÜLASYON** modunda başlar. Arduino'lu makineyle açmak için `Tools/sunum_baslat.bat`, makinesiz açmak için `Tools/sunum_simulasyon.bat` kullanılabilir; ikisi de oyunu `Belgeler\PawsAndPlay_Build\Windows` klasöründe arar. Ayarı elle yapmak için [Oyunu Cihaza Bağlama](#oyunu-cihaza-bağlama) bölümündeki ayarı `Saved/Config/Windows/Game.ini` dosyasına yazın.

Paketi yeniden üretmek için:

```bash
Engine\Build\BatchFiles\RunUAT.bat BuildCookRun -project="<yol>\PawsAndPlay.uproject" -platform=Win64 -clientconfig=Shipping -build -cook -stage -pak -archive -archivedirectory="<çıktı klasörü>" "-UbtArgs=-MaxParallelActions=2"
```

> `-MaxParallelActions=2`, 16 GB RAM'li bilgisayarlarda derleyicinin bellek yetersizliği (C1076/C3859) hatasını önler.

### Projeyi Açma

1. `PawsAndPlay.uproject` dosyasına sağ tıklayıp **Generate Visual Studio project files** seçin.
2. `PawsAndPlay.uproject` dosyasını açın; C++ modülü derlenir. (Visual Studio 17.9+ ile UE 5.4'ün derlenebilmesi için `Source/MsvcCompat.h` otomatik eklenir.)
3. **Play**'e basın. Varsayılan olarak simülasyon modunda çalışır.

Komut satırından derlemek için:

```bash
Engine\Build\BatchFiles\Build.bat PawsAndPlayEditor Win64 Development -Project="<yol>\PawsAndPlay.uproject"
```

### Donanımı Kurma (Arduino Uno, USB)

> Malzeme listesi, montaj, yükleme ve sunum kontrol listesi dahil adım adım rehber: [Docs/Fiziksel_Prototip.md](Docs/Fiziksel_Prototip.md)

1. USB takılı değilken servoyu bağlayın: turuncu → **~9**, kırmızı → **5V**, kahverengi → **GND**.
2. `Hardware/ArduinoFeeder/ArduinoFeeder.ino` kodunu karta yükleyin (kart: *Arduino Uno*).
3. Laptopa `pyserial` kurun: `python -m pip install pyserial`
4. `Tools/sunum_baslat.bat` dosyasını açın. Köprü penceresi açık kaldığı sürece oyun makineyi **ÇEVRİMİÇİ** görür.

### Donanımı Kurma (ESP32, Wi-Fi)

1. Servo sinyal → **GPIO13**, servo VCC → 5 V, GND → GND (ESP32 ile ortak).
2. `Hardware/ESP32Feeder/secrets.example.h` dosyasını `secrets.h` olarak kopyalayıp Wi-Fi bilgilerini ve anahtarı yazın.
3. Arduino IDE'de *ESP32Servo* kütüphanesini kurun ve `ESP32Feeder.ino`'yu yükleyin.
4. Seri monitörde cihazın IP adresini görün. Aynı ağda `http://paws-feeder.local` adı da çalışır (mDNS).
5. `OPEN_MS` değerini kalibre edin (bir porsiyonun miktarı buna bağlıdır; şu an 2000 ms).

### Oyunu Cihaza Bağlama

`Saved/Config/WindowsEditor/Game.ini` (paketli oyunda `Saved/Config/Windows/Game.ini`):

```ini
[/Script/PawsAndPlay.PawsGameMode]
; Arduino + USB köprüsü (sunum_baslat.bat bunu kendisi yazar)
FeederUrl="http://127.0.0.1:8099"
FeederKey=test
; ESP32: FeederUrl="http://paws-feeder.local" ya da "http://<ip>", FeederKey=secrets.h içindeki FEEDER_KEY
```

> **Not:** Bu dosya depoya girmez; anahtar ve IP depoda tutulmaz.

Cihazı test etmek için tarayıcıdan `http://<ip>/status` açın (Arduino'da `http://127.0.0.1:8099/status`). Mama dökme:

```bash
curl -X POST -H "X-Feeder-Key: <anahtar>" http://<ip>/feed
```

### Donanım Olmadan Cihaz Testi

`Tools/mock_feeder.py`, ESP32 ile aynı API'yi sunan sahte bir mama kabıdır (Python 3, ek paket gerekmez). Bekleme süresi, günlük limit ve çevrimdışı durumları donanımsız denenebilir:

```bash
python Tools/mock_feeder.py --key test                       # hazır kap
python Tools/mock_feeder.py --key test --cooldown-left 10    # 10 sn beklemede
python Tools/mock_feeder.py --key test --today 20            # günlük limit dolu
```

`Game.ini` içinde `FeederUrl="http://127.0.0.1:8099"` ve `FeederKey=test` yazın. Sunucu kapalıyken oyun **ÇEVRİMDIŞI** gösterir.

Test için komut satırı seçenekleri: `-skipmenu` menüyü atlar, `-shotafter=N` N saniye sonra arayüzle birlikte ekran görüntüsü alır (`Saved/Screenshots`), `-demofeed=N` N saniye sonra bir porsiyonluk puan verip **[F]**'ye basar.

## Sanat Varlıkları (Blender → Unreal)

Karakter bir **mama gönüllüsü**: şablon karakter turuncu-lacivert renklerle, patili şapka ve mama çantasıyla giydirilir (animasyonlar aynen kalır). Harita bir mahalle parkıdır: ağaçlar, banklar, sokak lambaları, kedi evleri, su kabı ve mama noktasında bekleyen kedi ve köpekler. Hayvanlar nefes alır ve oyuncu yaklaşınca ona döner. Tüm modeller betikle üretilir ve yeniden kurulabilir:

```bash
blender -b --factory-startup -P Tools/blender/make_assets.py -- Art
UnrealEditor-Cmd.exe PawsAndPlay.uproject -run=pythonscript -script="<yol>/Tools/import_art.py" -unattended -nullrhi
UnrealEditor-Cmd.exe PawsAndPlay.uproject -run=pythonscript -script="<yol>/Tools/dress_scene.py" -unattended -nullrhi
```

Şapka ve çantanın konumu `Config/DefaultGame.ini` içindeki `[/Script/PawsAndPlay.PawsVolunteerOutfit]` bölümünden ayarlanır.

## Depo Yapısı

```text
PawsAndPlay/
├── Config/                  # Oyun ayarları (puan, porsiyon, reklam)
├── Content/                 # Harita, karakter ve materyaller
├── Docs/                    # Proje formu, fiziksel prototip rehberi, final teslim listesi, sunum metni, ekran görüntüleri
├── Hardware/
│   ├── ArduinoFeeder/       # Arduino Uno yazılımı (USB)
│   ├── ESP32Feeder/         # ESP32 firmware'i (Wi-Fi)
│   ├── ServoTest/           # Servo deneme kodu (ESP32)
│   ├── ServoAyar/           # Klape açısı ve süresini Serial Monitor'den ayarlama (ESP32)
│   └── Enclosure/           # 3D baskı mama kabı (STL + Blender dosyası)
├── Source/
│   └── PawsAndPlay/
│       ├── PawsGameMode.*         # Puan, reklam, cihaz HTTP istekleri
│       ├── Kibble.*               # Toplanabilir mama tanesi
│       ├── PawsPlayerController.* # Menü, E / F tuşları, HUD oluşturma
│       ├── PawsMenuWidget.*       # Başlangıç menüsü ve "Nasıl Oynanır"
│       ├── PawsHUDWidget.*        # C++ ile kurulan arayüz
│       ├── PawsVolunteerOutfit.*  # Karakteri gönüllü kıyafetiyle giydirir
│       └── StrayAnimal.*          # Mama noktasında bekleyen, oyuncuya bakan hayvanlar
├── Art/                     # Blender'da üretilen modeller (FBX + PawsAssets.blend)
├── Tools/
│   ├── blender/make_assets.py # Gönüllü kıyafeti, park seti ve hayvan modelleri (Blender)
│   ├── import_art.py        # FBX'leri Unreal'a aktarır, materyalleri kurar
│   ├── arduino_bridge.py    # Oyun ile Arduino arasındaki USB köprüsü
│   ├── sunum_baslat.bat     # Köprüyü ve oyunu makineyle açar
│   ├── sunum_simulasyon.bat # Oyunu makinesiz, simülasyon modunda açar
│   ├── mock_feeder.py       # Donanımsız test için sahte mama kabı
│   └── dress_scene.py       # Haritanın renk, ışık ve dekorunu kuran editör betiği
├── PawsAndPlay.uproject
└── README.md
```

## Yol Haritası

- [x] Fikir, hedef kitle ve donanım seçimi (ESP32 + servo).
- [x] Çekirdek döngü, veri akışı ve HTTP API tasarımı.
- [x] C++ oyun döngüsü, arayüz ve simülasyon modu.
- [x] ESP32 firmware'i (bekleme ve günlük limit).
- [x] Mahalle parkı teması, gönüllü karakter ve hayvan modelleri (Blender).
- [x] Paketlenmiş Windows sürümü (`.exe`).
- [x] 3D baskı mama kabı gövdesi tasarımı (STL).
- [x] Gövdenin basılması, servo montajı, klape açısı ve açık kalma süresi.
- [x] Gerçek cihazla uçtan uca deneme (Arduino Uno, USB; 02.01.2027).
- [ ] Porsiyonun tartılarak kalibre edilmesi.
- [ ] Yeni bir ESP32 ile Wi-Fi bağlantısına dönüş.
- [ ] En az 3 kullanıcı ile test ve düzeltmeler.
- [ ] Tanıtım videosu, formun son hali ve `v1.0` etiketi.

Final teslim kontrol listesi: [Docs/Final_Teslim.md](Docs/Final_Teslim.md)

Donanım görevlerinin adım adım listesi: [Docs/Kaan_Gorevleri.md](Docs/Kaan_Gorevleri.md)

| Aşama | Sorumlu | Durum |
|---|---|---|
| Araştırma | Gürkan, Kaan | Tamamlandı |
| Tasarım | Gürkan, Kaan | Tamamlandı |
| İlk prototip | Gürkan (oyun), Kaan (donanım) | Tamamlandı (ara değerlendirme: `12ddd1b`) |
| Üretim ve test | Gürkan (oyun, montaj, Arduino), Kaan (ESP32 firmware, araştırma desteği) | Sürüyor (kullanıcı testi yapılmadı) |
| Final | Gürkan, Kaan | Sürüyor |

### Finale Kadar Haftalık Plan

Her hafta iki üyenin her biri kendi hesabıyla en az 2 anlamlı commit gönderir.

Gürkan ve Kaan sütunları baştaki planı, son sütun gerçekleşen durumu gösterir. Baskı, montaj ve Arduino bağlantısını Gürkan yaptı; Kaan bu sırada sesli görüşmeyle araştırma desteği verdi.

| Hafta | Tarih | Gürkan (oyun) | Kaan (donanım) | Hafta sonu çıktısı | Durum |
|---|---|---|---|---|---|
| 9 | 16–22 Kas | ✅ Puanların kaydedilmesi; ✅ mama tanesi toplama sesi ve efekti | ESP32'yi ağa bağlayıp `/status` ve `/feed` testi; servo bağlantı şeması | Kart gerçek ağda çalışıyor | Oyun tarafı tamam. ESP32 01.01'de Wi-Fi'a bağlandı, uçlar denenemeden arızalandı |
| 10 | 23–29 Kas | ✅ Başlangıç menüsü ve “nasıl oynanır” ekranı; arayüz okunabilirlik düzeltmeleri | Porsiyon kalibrasyonu (`OPEN_MS`); kap ve kapak montajı | Kap tek porsiyon döküyor | Menü ve montaj tamam; porsiyon tartılmadı |
| 11 | 30 Kas–6 Ara | Oyunu gerçek cihaza bağlama; ✅ çevrimdışı ve bekleme mesajlarını iyileştirme (sahte cihazla test edildi) | Uçtan uca deneme (oyun → servo); çevrimdışı senaryosu testi | Tam döngü gerçek kapla çalışıyor | Tamam (02.01, Arduino Uno ve USB ile); çevrimdışı senaryosu yalnız sahte cihazla denendi |
| 12 | 7–13 Ara | Kullanıcı testi (K1–K3): süre, takılma noktaları; bulguları README'ye yazma | Test sırasında donanım gözlemi; mama sıkışması vb. düzeltmeler | Test bulguları kayıtlı | Yapılacak |
| 13 | 14–20 Ara | Test bulgularına göre düzeltmeler; ✅ sahne (mahalle mama noktası teması) ve ✅ mama tanesi görsel iyileştirmesi; ✅ “Mama döküldü” ekranı ve büyütülmüş arayüz yazıları; ✅ gönüllü karakter ve park seti | Donanım düzeltmeleri; ✅ 3D baskı gövde tasarımı; kabın son hali ve fotoğrafları | Düzeltmeler tamamlandı | Oyun ve gövde tamam; makine fotoğrafları yapılacak |
| 14 | 21–27 Ara | ✅ Paketlenmiş sürüm (.exe); temiz bilgisayarda kurulum denemesi; ✅ final ekran görüntüleri | 60–90 sn gösterim videosu (oyun + dökülen mama) | Final paketi hazır | Paket tamam; temiz bilgisayar denemesi ve video yapılacak |
| 15–16 | 28 Ara–8 Oca | README ve formun son hali, katkı ve YZ beyanları, `v1.0` sürüm etiketi | Sunum provası; donanımın sunuma hazırlanması | Final teslim ve sunum | Sürüyor (sunum provası yapıldı) |

**Risk:** Makine sunum sırasında çalışmazsa oyun `Tools/sunum_simulasyon.bat` ile simülasyon modunda gösterilir.

## Bilinen Sınırlılıklar

- Reklam **simüle** edilir (5 sn sayaç).
- Makine şu an laptopa **USB kablosuyla** bağlı; oyun ve makine aynı yerde olmalı. ESP32 sürümünde de ikisi **aynı ağda** olmalı. Gerçek uzak erişim için port yönlendirme, tünel veya aracı bir sunucu gerekir.
- Puanlar yalnızca bu bilgisayarda kaydedilir (`Saved/SaveGames/Paws.sav`); hesap veya bulut kaydı yoktur.
- Porsiyon miktarı tartılmadı; klape her seferinde 2 saniye açık kalır.
- Günlük sayaç gece yarısı değil, açılıştan itibaren 24 saatte bir sıfırlanır. Arduino'da köprü her yeniden açıldığında da sıfırlanır.

## Görseller ve Testler

Aşağıdaki görüntüler simülasyon modunda, bir porsiyonluk tam döngüyü baştan sona gösterir.

| | |
|---|---|
| ![Başlangıç](Docs/Screenshots/1_baslangic.jpg) | ![Reklam](Docs/Screenshots/2_reklam.jpg) |
| **1. Başlangıç:** Sol üstte puan ve ilerleme çubuğu, sağ üstte cihaz durumu, altta son mesaj ve tuş ipuçları. Altın renkli silindirler toplanabilir mama taneleri. | **2. Reklam:** [E] ile açılan tam ekran reklam ve geri sayım. Bitince +5 puan, ardından 30 sn bekleme. |
| ![Hazır](Docs/Screenshots/3_hazir.jpg) | ![Mama döküldü](Docs/Screenshots/4_mama_dokuldu.jpg) |
| **3. Hazır:** 10 puana ulaşınca ilerleme çubuğu yeşile döner ve “Hazır! [F] ile 1 porsiyon dök” yazar. | **4. Mama döküldü:** [F] sonrası puan düşer, “Gönderilen” sayacı artar. Gerçek cihazda bu anda servo kapağı açar. |

| ![Gönüllü ve park](Docs/Screenshots/5_gonullu_park.jpg) | ![Mama kabı](Docs/Screenshots/6_mama_kabi.png) |
| **5. Gönüllü ve mahalle parkı:** Patili şapka ve mama çantalı gönüllü; mama noktasında bekleyen kedi ve köpekler oyuncuya döner. | **6. 3D baskı mama kabı:** Hazne, servo klapesi (açık), gövde ve kase. STL dosyaları `Hardware/Enclosure/` altında. |

**Görsel dil:** Koyu yarı saydam paneller üzerinde krem metin; turuncu = eylem ve ilerleme, yeşil = hazır / çevrimiçi, kırmızı = çevrimdışı / hata.

**Donanım denemesi (02.01.2027, Arduino Uno + USB):**

| Deneme | Sonuç |
|---|---|
| Paketlenmiş oyunda [F] | Oyun cihazı çevrimiçi gösterdi, klape açıldı, gerçek mama döküldü, sayaç arttı |
| Hemen ikinci istek | Kart reddetti (429) |
| 11 sn sonra durum | Bekleme süresi 0 |
| Yanlış anahtar | Köprü reddetti (401) |

**Kullanıcı testi:** Henüz yapılmadı. Plan: en az 3 hedef kullanıcı (K1, K2, K3) yönlendirme olmadan “Mama kabına bir porsiyon mama dök” görevini yapar; ilk porsiyona kadar geçen süre, takılınan adımlar ve arayüz mesajlarının doğru yorumlanması kaydedilir.

## Kaynaklar ve Beyanlar

| İçerik | Kaynak | Lisans |
|---|---|---|
| Third Person şablonu, Starter Content | Epic Games | Unreal Engine EULA |
| ESP32Servo kütüphanesi | Arduino Library Manager | LGPL-2.1 |
| pyserial | [PyPI](https://pypi.org/project/pyserial/) | BSD-3-Clause |
| Gönüllü kıyafeti, park seti, hayvan modelleri | Ekip tarafından Blender betiğiyle üretildi (`Tools/blender/make_assets.py`) | Bu depo |
| Mama kabı gövdesi (STL) | Ekip tarafından Blender'da tasarlandı (`Hardware/Enclosure/`) | Bu depo |

**YZ kullanımı:** Claude Code (Anthropic) ile C++ oyun kodu, ESP32 firmware taslağı, Arduino Uno yazılımı ve USB köprüsü, Blender modelleme betikleri, Unreal editör betikleri, 3D baskı gövde modeli, README, proje formu taslağı ve sunum metni hazırlandı. Kod derlendi ve oyun içinde çalıştırılarak doğrulandı; modeller oyunda ve Blender'da görsel olarak kontrol edildi. Gövdedeki servo yuvası standart SG90/MG90S ölçülerine göre çizildi; vida delikleri ve klape, ilk baskı gerçek servoyla denendikten sonra düzeltildi.

## Lisans

Bu depo için henüz açık kaynak lisansı seçilmedi. Lisans eklenene kadar tüm haklar saklıdır.

---

**Unreal Engine ile ve patili dostlarımız için geliştirildi.** 🐾
