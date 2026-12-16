# Arduino ile RFID Kartlı Login

Bilgisayara giriş yaparken her seferinde şifre yazmak yerine, bir kartı okutup tek tuşla giriş yapabilseydim diye düşündüm. Evde kalan bir RFID okuyucu, bir Arduino Micro ve üç buton ile bu fikri hayata geçirdik. Sonuçta kartı okutan, Windows girişini ve iki sosyal medya şifresini USB klavye gibi yazan küçük bir cihaz ortaya çıktı.

![Login_Son devre şeması](docs/login-son-sema.png)

---

## Projenin Amacı

Amacımız, bilgisayar kilitliyken bile kartla giriş yapabilmek ve sosyal medya şifrelerini tek tuşla yazdırabilmekti. Arduino Micro'nun ATmega32U4 çipi, USB klavye olarak tanınabildiği için ekstra bir yazılım gerektirmiyor. Kart okutulduğunda kod, tanımlı kart mı diye kontrol ediyor ve sadece tanımlı kart için işlem yapıyor.

## Projenin Öne Çıkan Özellikleri

- **Tek tuşla Windows girişi:** Oturum açıksa Windows+L ile kilitler, kilitliyse Ctrl+Alt+Del yapıp şifreyi yazar ve Enter'a basar.
- **Sosyal medya şifreleri:** İki ayrı buton, iki ayrı hesabın şifresini yazar.
- **Kart kontrolü:** Yalnızca tanımlı kart işlem yapar. Tanımsız kartlarda seri porta uyarı yazılır.

---

## Kullanılan Donanım

- **Arduino Micro** (ATmega32U4)
- **MFRC522** RFID okuyucu ve kart
- **3 adet buton**
- **USB** bağlantı kablosu

Bağlantılar aşağıdaki gibi. MFRC522 modülü yalnızca 3.3V ile çalışır, 5V bağlanmamalı.

| Arduino Micro | Bileşen |
|---|---|
| D10 (SS) | MFRC522 SDA |
| D5 (RST) | MFRC522 RST |
| D16 (MOSI) | MFRC522 MOSI |
| D14 (MISO) | MFRC522 MISO |
| D15 (SCK) | MFRC522 SCK |
| 3V3 | MFRC522 3.3V |
| GND | MFRC522 GND |
| D9 | Buton 1 (Windows) |
| D8 | Buton 2 (sosyal medya şifresi 1) |
| D7 | Buton 3 (sosyal medya şifresi 2) |

Kartın tam pin düzeni için Arduino'nun resmi [Micro pinout dokümanına](https://docs.arduino.cc/resources/pinouts/A000053-full-pinout.pdf) bakabilirsin.

Butonların diğer uçları GND'ye bağlanır. Kod, pinleri `INPUT_PULLUP` olarak ayarladığı için ek direnç gerekmez.

---

## Sistem Nasıl Çalışıyor?

1. **Kart okutma:** Kod, MFRC522 üzerinden kartın UID'sini okuyup seri porta yazar.
2. **Tanım kontrolü:** UID, kodda tanımlı kartla eşleşirse butonlar aktif olur.
3. **Buton 1:** Oturum açıksa Windows+L ile kilitler. Kilitliyse Ctrl+Alt+Del yapıp Windows şifresini yazar ve Enter'a basar. Her basışta bu iki durum birbirinin yerine geçer.
4. **Buton 2 ve 3:** Sosyal medya şifrelerini yazar.

---

## Yazılım

Kod Arduino IDE ile yazıldı. Kullanılan kütüphaneler şunlar: **MFRC522** (RFID okuyucu için) ve Arduino'nun kendi **Keyboard** kütüphanesi (USB klavye olarak yazmak için).

### Güvenlik: şifreleri koda yazma

İlk sürümde şifreler ve kart UID'si kodun içinde düz metin olarak duruyordu. Bu, kodu paylaşan herkesin şifreleri görmesi anlamına gelir. Bu yüzden repodaki kodda gerçek değerleri bıraktık ve yerlerine yer tutucu koyduk. Projeyi kendin derlemek istersen şifreleri ayrı bir dosyada tutmanı öneririm ve bu dosyayı repoya eklememelisin.

### Kartın UID'sini bulmak

Kendi kartının UID'sini bulmak için kartı okuyucuya okut ve Arduino IDE'nin Seri Monitör'üne bak. Kod her okumada "Okunan Kart Id" satırını yazar.

---

## Sonuç

Kart okutulunca Windows girişi ve sosyal medya şifreleri tek tuşla yazılabiliyor. Projeyi bir bilgisayar girişi için kullanmak istersen, kartın kaybolması durumunda bilgisayarının erişime açık kalabileceğini unutma. Kart UID'si kolayca kopyalanabildiği için bu tür bir kart tek başına güvenli bir doğrulama sayılmaz.

**Öğrendiklerimiz:**

- Arduino Micro'nun ATmega32U4 çipi USB klavye olarak çalışabiliyor
- Şifreleri koda yazmak, kodu paylaşan herkesin onlara erişmesi demek
- Kart UID'si tek başına güvenlik sağlamıyor

---

## Dosyalar

- `src/Login_Son.ino`: ana kod (şifreler yer tutucu)
- `cad/`: kasa ve kapak STL dosyaları, Login kutusu G-code
- `docs/`: fotoğraf ve devre şeması

SketchUp dosyaları (`.skb`, `.skp`) bu repoda yoktur.

---

## Fotoğraf

![Login_Son projesi fotoğrafı](docs/foto.jpg)
