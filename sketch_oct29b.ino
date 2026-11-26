// Team: Shreya & Shivangi, MITS Gwalior
// Zones as per Milestone 2: 10cm RED, 20cm ORANGE, 50cm YELLOW

#define TRIG_PIN 9
#define ECHO_PIN 10
#define GREEN_LED 2   // SAFE >50
#define YELLOW_LED 3  // CAUTION 20-50
#define ORANGE_LED 4  // WARNING 10-20
#define RED_LED 5     // DANGER 0-10
#define BUZZER_PIN 6

// FSM Integration - 4 States as per M2 zones
enum State {SAFE, CAUTION, WARNING, DANGER};
State currentState = SAFE;

// Thresholds as per Milestone 2 Page 2
const int LIMIT1 = 10; // RED DANGER
const int LIMIT2 = 20; // ORANGE WARNING
const int LIMIT3 = 50; // YELLOW CAUTION

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(ORANGE_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  
  // Self-test for mobile unit - shows it can start on battery
  digitalWrite(GREEN_LED, HIGH); delay(200); digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, HIGH); delay(200); digitalWrite(YELLOW_LED, LOW);
  digitalWrite(ORANGE_LED, HIGH); delay(200); digitalWrite(ORANGE_LED, LOW);
  digitalWrite(RED_LED, HIGH); tone(BUZZER_PIN, 1000); delay(300); noTone(BUZZER_PIN); digitalWrite(RED_LED, LOW);
  
  Serial.println("System Ready - Milestone 3 FSM + Mobile Unit");
}

void loop() {
  // Step 1: Turn OFF all LEDs first - FIXES your green staying ON bug
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(ORANGE_LED, LOW);
  digitalWrite(RED_LED, LOW);
  noTone(BUZZER_PIN);

  // Step 2: Measure distance
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH);
  int distance = duration * 0.034 / 2;

  // Step 3: FSM + LED Control (Single LED at a time as per M2)
  if (distance <= LIMIT1 && distance > 0) {
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER_PIN, 1000);
    currentState = DANGER;
    Serial.print(distance); Serial.println(" cm - DANGER RED");
  }
  else if (distance <= LIMIT2) {
    digitalWrite(ORANGE_LED, HIGH);
    currentState = WARNING;
    Serial.print(distance); Serial.println(" cm - WARNING ORANGE");
  }
  else if (distance <= LIMIT3) {
    digitalWrite(YELLOW_LED, HIGH);
    currentState = CAUTION;
    Serial.print(distance); Serial.println(" cm - CAUTION YELLOW");
  }
  else {
    digitalWrite(GREEN_LED, HIGH);
    currentState = SAFE;
    Serial.print(distance); Serial.println(" cm - SAFE GREEN");
  }

  delay(200); // 200ms response <1sec as per M1
}
