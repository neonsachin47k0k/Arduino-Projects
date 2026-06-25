const int buttonPin = 2;  // pushbutton pin
const int ledPin = 13;    // LED pin

// variables will change:
int buttonState = 0;      // variable for reading the pushbutton status

void setup() {

  // initialize the LED pin as an output:
  pinMode(ledPin, OUTPUT);

  // initialize the pushbutton pin as an input:
  pinMode(buttonPin, INPUT);

  // start serial communication
  Serial.begin(9600);
}

void loop() {

  // read the state of the pushbutton value
  buttonState = digitalRead(buttonPin);

  // check if the pushbutton is pressed
  if (buttonState == HIGH) {

    // turn LED on
    digitalWrite(ledPin, HIGH);

    // print message on Serial Monitor
    Serial.println("Button Pressed - LED ON");

  } 
  else {

    // turn LED off
    digitalWrite(ledPin, LOW);

    // print message on Serial Monitor
    Serial.println("Button Released - LED OFF");
  }

  delay(200);   // small delay for stable output
}
