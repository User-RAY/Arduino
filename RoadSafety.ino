#define SENSE 4
const int LEDbuzzer = 13;
const int LEDbuzzer1 = 10;

const int trigPin = 7;
const int echoPin = 8;

unsigned long previousMillis = 0;
const long inter = 4000; 



const int pulsePin = A1;     
int peakValue = 630;          
int pulseValue = 0;   
int beatCount = 0;    
int bpm = 65;  
unsigned long currentTime = 0; 
unsigned long lastTime = 0;  
unsigned long interval = 0;  
const unsigned long maxNoBeatTime = 10000;   


bool val = false;




void setup() {

  Serial.begin(9600);
  pinMode(LEDbuzzer, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(SENSE, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  pinMode(pulsePin, INPUT);

}

void loop() {

  long duration, inches, cm;

    unsigned long currentMillis = millis();

//   if(digitalRead(SENSE))
// {
//  digitalWrite(LED_BUILTIN, LOW);
// //  digitalWrite(2, LOW);
// val = false;
// }
// else
// {
//   delay (2000);
//   if(digitalRead(SENSE))
//   {
//  digitalWrite(LED_BUILTIN, LOW);
// //  digitalWrite(2, LOW);
// // val = false;
// } else
//   digitalWrite(LED_BUILTIN, HIGH);  
//   //  digitalWrite(2, HIGH);
//   val = true;
//   }

//---



	



  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);



  duration = pulseIn(echoPin, HIGH);


  inches = microsecondsToInches(duration);



      Serial.print("distance: ");
      Serial.println(inches); 






  pulseValue = analogRead(pulsePin);

  currentTime = millis(); 

    if (currentTime - lastTime > maxNoBeatTime) {
    Serial.println("No beat detected for 10 seconds!");
    beatCount = 0;
    lastTime = currentTime;
  }

  if(pulseValue > peakValue){
      Serial.print("Pulse Value: ");
      Serial.println(pulseValue); 
      beatCount++;   
  }

      if(beatCount == 5){

        interval = (currentTime - lastTime)/1000;
        bpm = (5 * 60) / interval;

        Serial.print("BPM: ");
        Serial.println(bpm);


      
        lastTime = currentTime;

        beatCount = 0;
      }

        if(inches < 10 || bpm < 60 || bpm > 100 || val){
          digitalWrite(LEDbuzzer, HIGH);
        } else {
          digitalWrite(LEDbuzzer, LOW);
        }
// delay (2000);

    if (currentMillis - previousMillis >= inter) {
      previousMillis = currentMillis; 

    if(digitalRead(SENSE))
    {
    digitalWrite(LED_BUILTIN, LOW);
    // digitalWrite(2, LOW);
      val = false;

    } else {

                  digitalWrite(LED_BUILTIN, HIGH);
      // digitalWrite(2, HIGH);
        val = true;
    }


    }

  delay(100);
}

long microsecondsToInches(long microseconds) {

  return microseconds / 74 / 2;
}

