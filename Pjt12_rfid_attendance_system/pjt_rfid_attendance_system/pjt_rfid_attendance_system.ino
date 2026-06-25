//attendance system
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

int greenLED = 5;
int redLED = 6;
int buzzer = 7;

byte authorizedUID[4] = {0xA3, 0x52, 0x1B, 0x2C};   // Example UID

void setup()
{
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.println("RFID Attendance System Ready");
}

void loop()
{
  if (!rfid.PICC_IsNewCardPresent())
    return;

  if (!rfid.PICC_ReadCardSerial())
    return;

  Serial.print("Card UID: ");

  for (byte i = 0; i < rfid.uid.size; i++)
  {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  if (compareUID(rfid.uid.uidByte, authorizedUID))
  {
    Serial.println("Attendance Marked");
    digitalWrite(greenLED, HIGH);
    delay(1000);
    digitalWrite(greenLED, LOW);
  }
  else
  {
    Serial.println("Unauthorized Card");
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(1000);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
  }

  rfid.PICC_HaltA();
}

boolean compareUID(byte a[], byte b[])
{
  for (byte i = 0; i < 4; i++)
  {
    if (a[i] != b[i])
      return false;
  }
  return true;
}