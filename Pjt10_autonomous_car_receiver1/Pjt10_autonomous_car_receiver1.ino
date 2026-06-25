// receiver
#include <RH_ASK.h>
#include <SPI.h>

RH_ASK driver;

#define trigPin 9
#define echoPin 10

int IN1=8;
int IN2=7;
int IN3=6;
int IN4=4;

void setup()
{
  driver.init();

  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);

  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);
}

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

void loop()
{
  uint8_t buf[1];
  uint8_t buflen = sizeof(buf);

  if(driver.recv(buf, &buflen))
  {
    char cmd = buf[0];
    long distance = readDistance();

    if(distance < 20)
      stopRobot();
    else
      controlRobot(cmd);
  }
}

void controlRobot(char cmd)
{
  if(cmd=='F') forward();
  else if(cmd=='B') backward();
  else if(cmd=='L') left();
  else if(cmd=='R') right();
  else stopRobot();
}

void forward()
{
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
}

void backward()
{
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);
}

void left()
{
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
}

void right()
{
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);
}

void stopRobot()
{
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,LOW);
}