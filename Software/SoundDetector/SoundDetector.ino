/*
    Sound Detector test (for calibration)
*/

#define SOUND_PIN D7

// Initialization
void setup() {
  pinMode(SOUND_PIN, INPUT_PULLUP); 
  Serial.begin(115200);
  delay(2000);
  Serial.println("Listening...");
}

// Loop
void loop() {
  static bool sound = false;
  
  if ((digitalRead(SOUND_PIN) == LOW) != sound) { 
    sound = !sound;
    if (sound) {
      Serial.println("SOUND DETECTED");
    } else {
      Serial.println("Silence detected");
    }
  }
} 
