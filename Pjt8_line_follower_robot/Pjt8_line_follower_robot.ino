int leftSensor = 2;
int rightSensor = 3;

int motor1A = 8;
int motor1B = 9;
int motor2A = 10;
int motor2B = 11;

int ENA = 5;   // PWM for left motor
int ENB = 6;   // PWM for right motor

int speedValue = 150;   // Motor speed (0–255)

void setup()
{
  pinMode(leftSensor, INPUT);
  pinMode(rightSensor, INPUT);

  pinMode(motor1A, OUTPUT);
  pinMode(motor1B, OUTPUT);
  pinMode(motor2A, OUTPUT);
  pinMode(motor2B, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);
}

void loop()
{
  int left = digitalRead(leftSensor);
  int right = digitalRead(rightSensor);

  if(left == LOW && right == LOW)
  {
    forward();
  }
  else if(left == HIGH && right == LOW)
  {
    turnLeft();
  }
  else if(left == LOW && right == HIGH)
  {
    turnRight();
  }
  else
  {
    stopRobot();
  }
}

void forward()
{
  digitalWrite(motor1A, HIGH);
  digitalWrite(motor1B, LOW);

  digitalWrite(motor2A, HIGH);
  digitalWrite(motor2B, LOW);
}

void turnLeft()
{
  digitalWrite(motor1A, LOW);
  digitalWrite(motor1B, HIGH);

  digitalWrite(motor2A, HIGH);
  digitalWrite(motor2B, LOW);
}

void turnRight()
{
  digitalWrite(motor1A, HIGH);
  digitalWrite(motor1B, LOW);

  digitalWrite(motor2A, LOW);
  digitalWrite(motor2B, HIGH);
}

void stopRobot()
{
  digitalWrite(motor1A, LOW);
  digitalWrite(motor1B, LOW);

  digitalWrite(motor2A, LOW);
  digitalWrite(motor2B, LOW);
}