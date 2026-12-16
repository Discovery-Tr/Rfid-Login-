# Login_Son - RFID kartlı Windows giriş ve şifre yazıcı

Arduino Micro (ATmega32U4) tabanlı bir USB klavye. RFID kart okutulunca tanımlı kart için:

- **Buton 1 (D9):** Oturum açıksa Windows+L ile kilitler; kilitliyse Ctrl+Alt+Del yapıp Windows şifresini yazar.
- **Buton 2 (D8):** Bir sosyal medya şifresini yazar.
- **Buton 3 (D7):** Başka bir sosyal medya şifresini yazar.

## Güvenlik uyarısı

Bu projede şifreler ve kart UID'si kodun içinde düz metin olarak tutulur. Bu repodaki kodda gerçek değerler yoktur; `src/Login_Son.ino` içindeki yer tutucuları (`WINDOWS_SIFRESI`, `FACEBOOK_SIFRESI`, `INSTAGRAM_SIFRESI`, `KART_UID_BURAYA`) kendi değerlerinizle değiştirmeden derlemeyin ve bu değerleri repoya işlemeyin. Kart UID'si kolayca kopyalanabildiği için tek başına güvenli bir doğrulama değildir.

## Devre

![Arduino Micro pinout](docs/arduino-micro-pinout.png)


![Devre şeması](docs/login-son-sema.png)

| Arduino | Bileşen |
|---|---|
| D10 (SS) | MFRC522 SDA |
| D5 (RST) | MFRC522 RST |
| MOSI (ICSP) | MFRC522 MOSI |
| MISO (ICSP) | MFRC522 MISO |
| SCK (ICSP) | MFRC522 SCK |
| 3V3 | MFRC522 3.3V |
| GND | MFRC522 GND |
| D9 / D8 / D7 | Buton 1 / 2 / 3 (diğer ucu GND) |

MFRC522 yalnızca 3.3V ile çalışır; 5V bağlamayın.

## Kütüphaneler

- `MFRC522` (RFID)
- `Keyboard` (Arduino yerleşik HID kütüphanesi)

## Dosyalar

- `src/Login_Son.ino`: ana kod (şifreler yer tutucu)
- `cad/`: kasa ve kapak STL dosyaları, Login kutusu G-code
- `docs/`: fotoğraf ve devre şeması

SketchUp dosyaları (`.skb`, `.skp`) bu repoda yoktur.
