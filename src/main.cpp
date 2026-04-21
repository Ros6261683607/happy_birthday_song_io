#include <Arduino.h>

// Buzzer on GPIO 25
#define BUZZER_PIN 25
#define LEDC_CHANNEL 0
#define DUTY_RES 10  // 10-bit resolution (0-1023)
#define DUTY_50 512  // 50% duty cycle

// Note frequencies (Hz)
#define G4 392
#define A4 440
#define C5 523
#define B4 494
#define D5 587

int notes[] = {G4, G4, A4, G4, C5, B4, G4, G4, A4, G4, D5, C5};
int durations[] = {300, 300, 600, 600, 600, 800, 300, 300, 600, 600, 600, 800};

void setup() {
  Serial.begin(115200);
  ledcSetup(LEDC_CHANNEL, 1000, DUTY_RES);  // channel, freq, resolution
  ledcAttachPin(BUZZER_PIN, LEDC_CHANNEL);
  Serial.println("🎂 Happy Birthday on Buzzer GPIO25! 🔊");
}

void loop() {
  // Play Happy Birthday
  for (int i = 0; i < 12; i++) {
    ledcWriteTone(LEDC_CHANNEL, notes[i]);  // Set frequency
    ledcWrite(LEDC_CHANNEL, DUTY_50);       // Set volume
    delay(durations[i]);
    ledcWrite(LEDC_CHANNEL, 0);             // Silence
    delay(50);
  }
  delay(2000);  // Pause before repeat
}
