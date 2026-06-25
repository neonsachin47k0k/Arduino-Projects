// mini desk companion
#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define trigPin 9
#define echoPin 10
#define soundPin 2

Servo headUpDown;
Servo headLeftRight;
Servo leftHand;
Servo rightHand;

Adafruit_SSD1306 display(128,64,&Wire);

long readDistance()
{
  digitalWrite(trigPin,LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin,HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin,LOW);

  long duration=pulseIn(echoPin,HIGH);
  long distance=duration*0.034/2;

  return distance;
}

void showHappyFace()
{
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(30,20);
  display.print(":)");
  display.display();
}

void showIdleFace()
{
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(30,20);
  display.print(":|");
  display.display();
}

void setup()
{
  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);
  pinMode(soundPin,INPUT);

  headUpDown.attach(3);
  headLeftRight.attach(5);
  leftHand.attach(6);
  rightHand.attach(11);

  display.begin(SSD1306_SWITCHCAPVCC,0x3C);
  showIdleFace();
}

void waveHands()
{
  for(int i=0;i<3;i++)
  {
    leftHand.write(40);
    rightHand.write(140);
    delay(300);

    leftHand.write(120);
    rightHand.write(60);
    delay(300);
  }
}

void loop()
{
  long distance=readDistance();

  if(distance < 25)
  {
    showHappyFace();

    headLeftRight.write(60);
    delay(300);
    headLeftRight.write(120);
    delay(300);

    waveHands();
  }

  if(digitalRead(soundPin)==HIGH)
  {
    waveHands();
  }

  showIdleFace();
  delay(200);
}