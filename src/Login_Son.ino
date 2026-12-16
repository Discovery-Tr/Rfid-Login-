///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
//                                _                                      //
//                       /\      | |                                     //
//                      /  \   __| | ___ _ __ ___                        //
//                     / /\ \ / _` |/ _ \ '_ ` _ \                       //
//                    / ____ \ (_| |  __/ | | | | |                      //
//                   /_/    \_\__,_|\___|_| |_| |_|     _    _           //
//                                                     |_|  |_|          //
//    _  _______ _____  __  __ _____ _____________     ___    _ ______   //
//   | |/ /_   _|  __ \|  \/  |_   _|___  /_   _\ \   / / |  | |___  /   //
//   | ' /  | | | |__) | \  / | | |    / /  | |  \ \_/ /| |  | |  / /    //
//   |  <   | | |  _  /| |\/| | | |   / /   | |   \   / | |  | | / /     //
//   | . \ _| |_| | \ \| |  | |_| |_ / /__ _| |_   | |  | |__| |/ /__    //
//   |_|\_\_____|_|  \_\_|  |_|_____/_____|_____|  |_|   \____//_____|   //
//                                                                       //
//                 +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+                 //
//                 |w|w|w|.|k|i|r|m|i|z|i|y|u|z|.|c|o|m|                 //
//                 +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+                 //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

#include <Keyboard.h>
#include <SPI.h>
#include <MFRC522.h>
#include "HID.h"                // Windows 10 ile çalışması için bu gereklidir. -- This is required for this to work with Windows 10
#define SS_PIN 10
#define RST_PIN 5
#define KEY_RETURN 0xB0
int BUTTON1 = 9;
int BUTTON2 = 8;
int BUTTON3 = 7;







MFRC522 mfrc522(SS_PIN, RST_PIN );
char ctrlKey = KEY_RETURN;
String readid;
int durum = 0;                  //Bu değer login Logoff durumuna göre şifre girişi yada Windows + L tuş kombinasyonunu uygulamak için kullanılan değer. This value is the value used to enter a password or apply the windows + L key combination according to the login Logoff state.
String card1 = "KART_UID_BURAYA";       //Kartınıza ait UID' yi buraya yazınız. Write here the UID for your card here.
String Pass1 = "WINDOWS_SIFRESI";    //Windows Login şifrenizi yazınız. Enter your Windows Login password.
String Pass2 = "FACEBOOK_SIFRESI";    //Facebook Login şifrenizi yazınız. Enter your Facebook Login password.
String Pass3 = "INSTAGRAM_SIFRESI";    //Instagram Login şifrenizi yazınız. Enter your Instagram Login password.


void setup()
{
  pinMode(BUTTON1, INPUT_PULLUP);
  pinMode(BUTTON2, INPUT_PULLUP);
  pinMode(BUTTON3, INPUT_PULLUP);

  Serial.begin(9600);
  Keyboard.begin();
  SPI.begin();
  mfrc522.PCD_Init();
}

void temp(byte* buffer, byte bufferSize)// Fonksiyon bir dize veri türü olarak kart uıd saklamak için. Function to store card uid as a string datatype.
{
  readid = "";
  for (byte i = 0; i < bufferSize; i++)


  {
    readid = readid + String(buffer[i], HEX);
  }
  Serial.println("****************************************");
  Serial.println("*            Okunan Kart Id            *");
  Serial.println(("*               ") + (readid) + ("                *"));
  Serial.println("****************************************");
  Serial.println(" ");
  if (readid != card1)
  {
    Serial.println("****************************************");
    Serial.println("*             Tanımsız Kart            *");
    Serial.println("****************************************");
    Serial.println(" ");
  }
  delay(500);
}


void loop()
{

  pinMode(LED_BUILTIN_TX, INPUT); // Tasarruf ve gereksiz yanan TX Ledini Kapatıyoruz.
  pinMode(LED_BUILTIN_RX, INPUT); // Tasarruf ve gereksiz yanan RX Ledini Kapatıyoruz.

  if (!mfrc522.PICC_IsNewCardPresent())
  {
    return;
  }

  if (!mfrc522.PICC_ReadCardSerial())
  {
    return;
  }
  temp(mfrc522.uid.uidByte, mfrc522.uid.size);

  if ((readid == card1) && (digitalRead(BUTTON1) == LOW))
  {
    switch (durum)
    {
      case 0: //Oturum açıkken logoff yapar.
        if (readid == card1)
        {
          Keyboard.press(KEY_RIGHT_GUI);
          Keyboard.press('l');
          Keyboard.releaseAll();
          delay(300);
          Serial.println("****************************************");
          Serial.println("*             Windows Logoff           *");
          Serial.println("****************************************");
          Serial.println(" ");
          delay(300);
          durum = 1;
        }
        break;
      case 1://Oturum kapalıyken login yapar.Logs in while logged out.

        if (readid == card1)
        {
          Keyboard.press(KEY_LEFT_CTRL);
          Keyboard.press(KEY_LEFT_ALT);
          Keyboard.press(KEY_DELETE);
          delay(1000);

          Keyboard.releaseAll();
          Keyboard.print(Pass1);
          Keyboard.releaseAll();
          delay(300);
          Keyboard.press(KEY_RETURN);
          Keyboard.releaseAll();
          Serial.println("****************************************");
          Serial.println("*             Windows Login            *");
          Serial.println("****************************************");
          Serial.println(" ");
          durum = 0;
        }
        break;
      default:
        break;
    }
  }

  if ((readid == card1) && (digitalRead(BUTTON2) == LOW)) //koşula kartı ekle
  {
    Keyboard.print(Pass2);
    Keyboard.releaseAll();
    delay(300);
    Serial.println("****************************************");
    Serial.println("*             Facebook Login           *");
    Serial.println("****************************************");
    Serial.println(" ");
  }



  if ((readid == card1) && (digitalRead(BUTTON3) == LOW)) //koşula kartı ekle
  {
    Keyboard.print(Pass3);
    Keyboard.releaseAll();
    delay(300);
    Serial.println("****************************************");
    Serial.println("*            Instagram Login           *");
    Serial.println("****************************************");
    Serial.println(" ");
  }
}
