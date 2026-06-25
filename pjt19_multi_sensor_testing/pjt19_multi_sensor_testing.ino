#define trigPin 9
#define echoPin 10

int irSensor = 2;
int ldrPin = A0;
int tempPin = A1;

int led = 5;
int buzzer = 6;

long readDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
}

void setup()
{
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(irSensor, INPUT);
  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop()
{
  long distance = readDistance();
  int irValue = digitalRead(irSensor);
  int ldrValue = analogRead(ldrPin);
  int tempValue = analogRead(tempPin);
  float temperature = tempValue * (5.0 / 1023.0) * 100;

  Serial.print("Distance: ");
  Serial.println(distance);
  Serial.print("IR: ");
  Serial.println(irValue);

  Serial.print("Light: ");
  Serial.println(ldrValue);

  Serial.print("Temp: ");
  Serial.println(temperature);

  if(distance < 20 || irValue == LOW)
  {
    digitalWrite(led, HIGH);
    digitalWrite(buzzer, HIGH);
  }
  else
  {
    digitalWrite(led, LOW);
    digitalWrite(buzzer, LOW);
  }

  delay(500);
}