#define IR_PIN 2    // IR receiver pin
#define LED_PIN 8  // LED pin

void setup() {
  pinMode(LED_PIN, OUTPUT);  // Set LED pin as output
  pinMode(IR_PIN, INPUT);    // Set IR receiver pin as input
  Serial.begin(9600);        // Start serial monitor
}

void loop() {
  unsigned long duration = pulseIn(IR_PIN, HIGH);  // Measure the pulse width of the HIGH signal

  if (duration > 1000) {  // A signal was received (value can vary, you may need to experiment)
    digitalWrite(LED_PIN, HIGH);  // Turn LED on
    delay(500);                   // Keep the LED on for half a second
    digitalWrite(LED_PIN, LOW);   // Turn LED off
  }
}
