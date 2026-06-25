#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>

SoftwareSerial mySerial(2, 3);

Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

int id;

void setup()
{
  Serial.begin(9600);
  finger.begin(57600);

  if (finger.verifyPassword())
  {
    Serial.println("Fingerprint sensor found!");
  }
  else
  {
    Serial.println("Sensor not found!");
    while (1);
  }
}

void loop()
{
  Serial.println("Enter ID (1-127): ");
  while (!Serial.available());
  id = Serial.parseInt();

  if (id == 0)
  {
    Serial.println("Invalid ID");
    return;
  }

  Serial.print("Enrolling ID #");
  Serial.println(id);

  enrollFingerprint();
}

void enrollFingerprint()
{
  int p = -1;

  Serial.println("Place finger");
  while (p != FINGERPRINT_OK)
    p = finger.getImage();

  p = finger.image2Tz(1);
  if (p != FINGERPRINT_OK) return;

  Serial.println("Remove finger");
  delay(2000);
  while (finger.getImage() != FINGERPRINT_NOFINGER);

  Serial.println("Place same finger again");
  while (p != FINGERPRINT_OK)
    p = finger.getImage();

  p = finger.image2Tz(2);
  if (p != FINGERPRINT_OK) return;

  p = finger.createModel();
  if (p != FINGERPRINT_OK)
  {
    Serial.println("Finger mismatch");
    return;
  }

  p = finger.storeModel(id);
  if (p == FINGERPRINT_OK)
  {
    Serial.println("Stored successfully!");
  }
  else
  {
    Serial.println("Error storing fingerprint");
  }
