int ledPin = 13;  // Pin where the LED is connected

void setup() {
  Serial.begin(9600);  // Start serial communication
  pinMode(ledPin, OUTPUT);  // Set the LED pin as an output
}

void loop() {
  if (Serial.available() > 0) {  // Check if there's data from the Serial Monitor
    char command = Serial.read();  // Read the incoming byte

    if (command == '1') {  // If the command is '1', turn the LED on
      digitalWrite(ledPin, HIGH);
      Serial.println("LED ON");
    } else if (command == '0') {  // If the command is '0', turn the LED off
      digitalWrite(ledPin, LOW);
      Serial.println("LED OFF");
    }
  }
}
