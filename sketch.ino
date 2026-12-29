// ===== Junction 1 =====
const int R1 = 1;
const int Y1 = 2;
const int G1 = 3;

// ===== Junction 2 =====
const int R2 = 10;
const int Y2 = 11;
const int G2 = 12;

// ===== Junction 3 =====
const int R3 = 21;
const int Y3 = 20;
const int G3 = 19;

// Green blink duration before switching to Yellow (1.5 seconds)
const int blinkTime = 1500;

// Green blink interval ON/OFF
const int blinkInterval = 250;

// Green light duration (now 5 seconds)
const int greenTime = 5000;

// Yellow light duration (now 3 seconds)
const int yellowTime = 3000;

void setup() {
  pinMode(R1, OUTPUT); pinMode(Y1, OUTPUT); pinMode(G1, OUTPUT);
  pinMode(R2, OUTPUT); pinMode(Y2, OUTPUT); pinMode(G2, OUTPUT);
  pinMode(R3, OUTPUT); pinMode(Y3, OUTPUT); pinMode(G3, OUTPUT);
}

// Function: Green with blink before switching to Yellow
void greenWithBlink(int R, int Y, int G) {

  // Stage 1: Steady green for 5 seconds
  digitalWrite(R, LOW);
  digitalWrite(Y, LOW);
  digitalWrite(G, HIGH);
  delay(greenTime);

  // Stage 2: Green blinking before yellow
  unsigned long start = millis();
  while (millis() - start < blinkTime) {
    digitalWrite(G, HIGH);
    delay(blinkInterval);
    digitalWrite(G, LOW);
    delay(blinkInterval);
  }
}

void loop() {

  // ===================================================
  // Phase 1: Junction 1 green, others red
  // ===================================================
  digitalWrite(R2, HIGH);
  digitalWrite(R3, HIGH);
  greenWithBlink(R1, Y1, G1);

  // Yellow phase for Junction 1 (3 seconds)
  digitalWrite(G1, LOW);
  digitalWrite(Y1, HIGH);
  delay(yellowTime);
  digitalWrite(Y1, LOW);
  digitalWrite(R1, HIGH);

  // ===================================================
  // Phase 2: Junction 2 green, others red
  // ===================================================
  digitalWrite(R1, HIGH);
  digitalWrite(R3, HIGH);
  greenWithBlink(R2, Y2, G2);

  // Yellow phase for Junction 2
  digitalWrite(G2, LOW);
  digitalWrite(Y2, HIGH);
  delay(yellowTime);
  digitalWrite(Y2, LOW);
  digitalWrite(R2, HIGH);

  // ===================================================
  // Phase 3: Junction 3 green, others red
  // ===================================================
  digitalWrite(R1, HIGH);
  digitalWrite(R2, HIGH);
  greenWithBlink(R3, Y3, G3);

  // Yellow phase for Junction 3
  digitalWrite(G3, LOW);
  digitalWrite(Y3, HIGH);
  delay(yellowTime);
  digitalWrite(Y3, LOW);
  digitalWrite(R3, HIGH);
}

