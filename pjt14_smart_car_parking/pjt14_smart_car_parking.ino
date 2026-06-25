#include <Servo.h> // smart car parking
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define trigPin 9
#define echoPin 10

Servo gateServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

int buzzer = 7;
int led = 5;

long readDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2;

  return distance;
}

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buzzer, OUTPUT);
  pinMode(led, OUTPUT);

  gateServo.attach(6);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Parking System");
}

void loop()
{
  long distance = readDistance();

  if(distance < 15)
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Car Detected");

    digitalWrite(buzzer, HIGH);
    digitalWrite(led, HIGH);

    gateServo.write(90);   // Open gate
    delay(3000);

    gateServo.write(0);    // Close gate

    digitalWrite(buzzer, LOW);
    digitalWrite(led, LOW);

    lcd.clear();
    lcd.print("Gate Closed");
  }
  else
  {
    lcd.setCursor(0,1);
    lcd.print("Waiting...");
  }

  delay(300);
}