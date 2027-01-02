# Final Teslim Kontrol Listesi

Son güncelleme: 2 Ocak 2027. Önce kritik maddeler (★), sonra kalanlar.
Durum: ✅ tamam · ⏳ sürüyor · ⬜ yapılacak

## 1. Oyun

| | Madde | Sorumlu | Durum |
|---|---|---|---|
| ★ | Çekirdek döngü: topla / reklam / [F] ile mama dök | Gürkan | ✅ |
| ★ | Başlangıç menüsü, HUD, çevrimdışı ve bekleme mesajları | Gürkan | ✅ |
| ★ | Simülasyon modu (donanımsız demo) | Gürkan | ✅ |
| | Gönüllü karakter, mahalle parkı, kedi ve köpekler | Gürkan | ✅ |
| ★ | Paketlenmiş Windows sürümü (`PawsAndPlay.exe`, ~910 MB) | Gürkan | ✅ (19.12.2026) |
| | Paketi temiz bir bilgisayarda açma denemesi | Gürkan | ⬜ |
| | Paketi `.zip` yapıp teslim ortamına yükleme (GitHub Release veya Drive) | Gürkan | ⬜ |

## 2. Donanım

| | Madde | Sorumlu | Durum |
|---|---|---|---|
| ★ | ESP32 firmware (`/status`, `/feed`, bekleme, günlük limit) | Kaan | ✅ yazıldı; kart Wi-Fi'a bağlandı, uçlar denenemeden arızalandı |
| ★ | Arduino Uno yazılımı ve USB köprüsü (`ArduinoFeeder.ino`, `arduino_bridge.py`) | Gürkan | ✅ (02.01.2027) |
| | 3D baskı gövde tasarımı (`Hardware/Enclosure/*.stl`) | Gürkan, Kaan | ✅ |
| ★ | Malzemeler (kart, servo, kablo) | Gürkan | ✅ (ESP32 yerine Arduino Uno kullanılıyor) |
| | Servo ve vida ölçülerini gerçek parçayla karşılaştırma, STL'yi güncelleme | Gürkan | ✅ (klape ve vida delikleri düzeltildi) |
| ★ | Gövdenin basılması ve montaj ([Fiziksel_Prototip.md](Fiziksel_Prototip.md) §3a) | Gürkan (Kaan: uzaktan araştırma desteği) | ✅ |
| | Klape açısı (10° / 100°) ve açık kalma süresi (2 sn) | Gürkan (Kaan: uzaktan araştırma desteği) | ✅ |
| | Porsiyonu tartarak kalibre etme (`OPEN_MS`) | Gürkan, Kaan | ⬜ |
| ★ | Oyun → kart → servo uçtan uca deneme | Gürkan | ✅ (02.01.2027, Arduino Uno ve USB; gerçek mama döküldü) |
| | Yeni bir ESP32 ile Wi-Fi üzerinden deneme | Gürkan, Kaan | ⬜ (sunumdan sonra) |
| | Montaj fotoğrafları (`Docs/Hardware/`) | Kaan | ⬜ |

## 3. Test

| | Madde | Sorumlu | Durum |
|---|---|---|---|
| ★ | En az 3 kullanıcı testi (K1–K3), sonuçlar aşağıdaki tabloya | Gürkan | ⬜ |
| | Bulgulara göre düzeltmeler | Gürkan | ⬜ |

Görev: “Mama kabına bir porsiyon mama dök.” Yönlendirme yapılmaz.

| Kullanıcı | İlk porsiyona süre | Takıldığı yer | Mesajları doğru yorumladı mı? | Not |
|---|---|---|---|---|
| K1 | | | | |
| K2 | | | | |
| K3 | | | | |

Başarı ölçütü: ilk porsiyon 3 dakikanın altında olmalı.

## 4. Belgeler

| | Madde | Sorumlu | Durum |
|---|---|---|---|
| ★ | README son hali (kapsam, kurulum, görseller, beyanlar) | Gürkan | ⏳ güncel; kullanıcı testi sonuçları eklenecek |
| ★ | Proje formunun (`PawsAndPlay_ProjeFormu.docx/.pdf`) final güncellemesi | Gürkan, Kaan | ⏳ 22.12'de güncellendi; Arduino/USB geçişi ve test sonuçları eklenecek |
| ★ | Katkı ve YZ kullanım beyanları (README “Ekip” ve “Kaynaklar ve Beyanlar”) | Gürkan, Kaan | ⏳ README güncel; formda güncellenecek |
| | Kullanıcı testi sonuçlarının README'ye eklenmesi | Gürkan | ⬜ |
| | Lisans kararı (ör. MIT) veya “tüm hakları saklıdır” notunun korunması | Gürkan, Kaan | ⬜ |

## 5. Sunum

| | Madde | Sorumlu | Durum |
|---|---|---|---|
| ★ | 60–90 sn tanıtım videosu (oyun + dökülen mama) | Kaan | ⬜ |
| | Sunum metni ([Sunum_Metni.docx](Sunum_Metni.docx)) ve provası | Gürkan, Kaan | ✅ |
| ★ | Yedek plan: makine çalışmazsa `Tools/sunum_simulasyon.bat` ile simülasyon modu | Gürkan | ✅ (video çekilirse o da yedek olur) |

**Sunum akışı (yaklaşık 6 dk, ayrıntısı sunum metninde):** Önce Arduino USB'ye takılır ve `Tools/sunum_baslat.bat` açılır.

1. Problem ve çözüm, oyun ve görseller (Gürkan).
2. Mama makinesi, 3D baskı gövde ve karşılaşılan sorunlar (Kaan).
3. Gösterim: 10 puan topla, [F] ile mama dök, klapenin açıldığını göster; hemen tekrar basınca makine 10 sn beklemeyi söyler (ikisi).
4. Şu anki durum, sıradaki adımlar ve soru-cevap (Gürkan).

## 6. Sürüm Etiketi

Tüm ★ maddeler tamamlanınca:

```bash
git checkout main && git pull
git tag -a v1.0 -m "Paws & Play final teslim"
git push origin v1.0
```

Her üye kendi işini kendi hesabıyla commit'ler. Ortak işlerde `Co-authored-by:` satırı kullanılır.
