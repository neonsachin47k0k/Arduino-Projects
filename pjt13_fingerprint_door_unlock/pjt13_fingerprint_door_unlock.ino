#include <Adafruit_Fingerprint.h> // fingerprint door unlocking
#include <SoftwareSerial.h>

SoftwareSerial mySerial(2,3);

Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

int relayPin = 8;
int greenLED = 5;
int redLED = 6;
int buzzer = 7;

void setup()
{
  Serial.begin(9600);
  finger.begin(57600);

  pinMode(relayPin, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  if (finger.verifyPassword())
  {
    Serial.println("Fingerprint Sensor Ready");
  }
  else
  {
    Serial.println("Fingerprint Sensor Not Found");
    while (1);
  }
}

void loop()
{
  int id = getFingerprintID();

  if(id >= 0)
  {
    Serial.println("Access Granted");

    digitalWrite(greenLED, HIGH);
    digitalWrite(relayPin, HIGH);

    delay(3000);

    digitalWrite(greenLED, LOW);
    digitalWrite(relayPin, LOW);
  }
  else
  {
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH);

    delay(1000);

    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
  }

  delay(500);
}

int getFingerprintID()
{
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.fingerSearch();
  if (p != FINGERPRINT_OK) return -1;

  return finger.fingerID;
}