// PWM LED Brightness Control using Potentiometer

int ledPin = 9;     // PWM pin for LED
int potPin = A0;    // Analog pin for potentiometer

int potValue = 0;
int brightness = 0;

void setup()
{
  pinMode(ledPin, OUTPUT);
}

void loop()
{
  potValue = analogRead(potPin);          // Read potentiometer value (0–1023)

  brightness = map(potValue, 0, 1023, 0, 255);   // Convert to PWM range

  analogWrite(ledPin, brightness);        // Control LED brightness
  delay(10);
}