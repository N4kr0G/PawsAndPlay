# Final Teslim Kontrol Listesi

Teslim: ~1 Ocak 2027. Önce kritik maddeler (★), sonra kalanlar.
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
| ★ | ESP32 firmware (`/status`, `/feed`, bekleme, günlük limit) | Kaan | ✅ |
| | 3D baskı gövde tasarımı (`Hardware/Enclosure/*.stl`) | Gürkan, Kaan | ✅ |
| ★ | Malzemelerin alınması (ESP32, servo, kablo) | Kaan | ⬜ |
| | Servo ölçülerini gerçek servoyla karşılaştırma, gerekirse STL'yi güncelleme | Kaan | ⬜ |
| ★ | Gövdenin basılması ve montaj ([Fiziksel_Prototip.md](Fiziksel_Prototip.md) §3a) | Kaan | ⬜ |
| | Porsiyon kalibrasyonu (`OPEN_MS`) | Kaan | ⬜ |
| ★ | Oyun → ESP32 → servo uçtan uca deneme | Gürkan, Kaan | ⬜ |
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
| ★ | README son hali (kapsam, kurulum, görseller, beyanlar) | Gürkan | ⏳ |
| ★ | Proje formunun (`PawsAndPlay_ProjeFormu.docx/.pdf`) final güncellemesi | Gürkan, Kaan | ⬜ |
| ★ | Katkı ve YZ kullanım beyanları (README “Kaynaklar ve Beyanlar”) | Gürkan, Kaan | ⏳ |
| | Kullanıcı testi sonuçlarının README'ye eklenmesi | Gürkan | ⬜ |
| | Lisans kararı (ör. MIT) veya “tüm hakları saklıdır” notunun korunması | Gürkan, Kaan | ⬜ |

## 5. Sunum

| | Madde | Sorumlu | Durum |
|---|---|---|---|
| ★ | 60–90 sn tanıtım videosu (oyun + dökülen mama) | Kaan | ⬜ |
| | Sunum akışı ve provası | Gürkan, Kaan | ⬜ |
| ★ | Yedek plan: cihaz çalışmazsa simülasyon modu + önceden çekilmiş video | Gürkan | ✅ (simülasyon hazır) |

**Önerilen sunum akışı (5 dk):**

1. Problem ve çözüm (30 sn).
2. Oyunu aç, mama topla, reklam izle (1 dk).
3. [F] ile mama dök; gerçek kapta klapenin açıldığını göster (1 dk).
4. Cihazın kapatılması: oyunda “ÇEVRİMDIŞI” mesajı, puan korunur (30 sn).
5. Limitler cihazda: 60 sn bekleme ve günlük 20 porsiyon (30 sn).
6. 3D gövde, Blender süreci ve soru-cevap (1,5 dk).

## 6. Sürüm Etiketi

Tüm ★ maddeler tamamlanınca:

```bash
git checkout main && git pull
git tag -a v1.0 -m "Paws & Play final teslim"
git push origin v1.0
```

Her üye kendi işini kendi hesabıyla commit'ler. Ortak işlerde `Co-authored-by:` satırı kullanılır.
