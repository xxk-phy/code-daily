// Passive buzzer demo: plays a short scale on pin D8 (change BUZZER_PIN if needed).
// Active buzzer version: just digitalWrite(HIGH/LOW) instead of tone().

const int BUZZER_PIN = 8;

// Note frequencies in Hz (C4..C5)
const int notes[] = {262, 294, 330, 349, 392, 440, 494, 523};

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  for (int i = 0; i < 8; i++) {
    tone(BUZZER_PIN, notes[i], 250);
    delay(300);
  }
  noTone(BUZZER_PIN);
  delay(1500);
}
