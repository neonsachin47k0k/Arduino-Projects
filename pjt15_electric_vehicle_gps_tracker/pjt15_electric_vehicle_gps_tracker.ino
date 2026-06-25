#include <SoftwareSerial.h>  // electric vehicle gps tracker
#include <TinyGPS++.h>

SoftwareSerial gpsSerial(4, 3);   // RX, TX for GPS
SoftwareSerial gsmSerial(7, 8);   // RX, TX for GSM

TinyGPSPlus gps;

String phoneNumber = "+911234567890";  // Replace with your number

void setup()
{
  Serial.begin(9600);
  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

  Serial.println("EV GPS Tracker Started");
}

void loop()
{
  while (gpsSerial.available())
  {
    gps.encode(gpsSerial.read());
  }

  if (gps.location.isUpdated())
  {
    float lat = gps.location.lat();
    float lng = gps.location.lng();

    Serial.print("Latitude: ");
    Serial.println(lat);
    Serial.print("Longitude: ");
    Serial.println(lng);

    sendLocationSMS(lat, lng);

    delay(10000); // Send every 10 sec
  }
}

void sendLocationSMS(float lat, float lng)
{
  gsmSerial.println("AT+CMGF=1");
  delay(1000);

  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(phoneNumber);
  gsmSerial.println("\"");
  delay(1000);

  gsmSerial.print("Location: ");
  gsmSerial.print("https://maps.google.com/?q=");
  gsmSerial.print(lat, 6);
  gsmSerial.print(",");
  gsmSerial.print(lng, 6);

  gsmSerial.write(26); // CTRL+Z to send SMS
  delay(5000);
}