#include <SoftwareSerial.h>
#include <TinyGPS++.h>

TinyGPSPlus gps;

// GPS and GSM Serial
SoftwareSerial gpsSerial(2, 3);
SoftwareSerial gsmSerial(8, 13);

// Ultrasonic Pins
#define trigF 9
#define echoF 10

#define trigL 6
#define echoL 7

#define trigR 4
#define echoR 5

int buzzer = 11;
int motor = 12;
int button = A0;

String phone = "+911234567890";

long readDistance(int trig, int echo)
{
  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH);
  long distance = duration * 0.034 / 2;

  return distance;
}

void setup()
{
  Serial.begin(9600);
  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

  pinMode(trigF, OUTPUT);
  pinMode(echoF, INPUT);

  pinMode(trigL, OUTPUT);
  pinMode(echoL, INPUT);

  pinMode(trigR, OUTPUT);
  pinMode(echoR, INPUT);

  pinMode(buzzer, OUTPUT);
  pinMode(motor, OUTPUT);

  pinMode(button, INPUT_PULLUP);
}

void loop()
{
  // Read GPS
  while (gpsSerial.available())
    gps.encode(gpsSerial.read());

  long dF = readDistance(trigF, echoF);
  long dL = readDistance(trigL, echoL);
  long dR = readDistance(trigR, echoR);

  if(dF < 50 || dL < 50 || dR < 50)
  {
    digitalWrite(buzzer, HIGH);
    digitalWrite(motor, HIGH);
  }
  else
  {
    digitalWrite(buzzer, LOW);
    digitalWrite(motor, LOW);
  }

  // Emergency Button
  if(digitalRead(button) == LOW)
  {
    sendLocation();
    delay(5000);
  }

  delay(200);
}

void sendLocation()
{
  float lat = gps.location.lat();
  float lng = gps.location.lng();

  gsmSerial.println("AT+CMGF=1");
  delay(1000);

  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(phone);
  gsmSerial.println("\"");
  delay(1000);

  gsmSerial.print("Help Needed! Location: ");
  gsmSerial.print("https://maps.google.com/?q=");
  gsmSerial.print(lat,6);
  gsmSerial.print(",");
  gsmSerial.print(lng,6);
  gsmSerial.write(26);
  delay(5000);
}