/*
  Mini Robot - Main Program
  by Daniel Quadros, feb/26

  Based on original Mini Mochi Robot code by Nick Bild
    From https://www.youtube.com/watch?v=Rj3ImAVzOt0

*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

// Display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Sensors
#define TOUCH_PIN D8
#define TOUCH_ON  HIGH
#define TOUCH_OFF LOW

#define SOUND_PIN D7
#define SOUND_ON  LOW
#define SOUND_OFF HIGH

// Servo
#define SERVO_PIN D6
Servo myServo;

// Menu definition for test mode
typedef struct {
  int nOptions;
  const char *options[];
} MENU;

const int TIMEOUT = 3000;  // Menu selection timeout
enum MENUEVENT { MENU_TIMEOUT, MENU_NEXT, MENU_EXEC };

// Control variables
bool testMode = false;
long lastActionTime = 0;

// Initialization
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);   // used in test mode
  pinMode(TOUCH_PIN, INPUT_PULLUP);
  pinMode(SOUND_PIN, INPUT_PULLUP); 
  digitalWrite(LED_BUILTIN, HIGH);
  
  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  display.clearDisplay();
  display.display();

  myServo.attach(SERVO_PIN);
  myServo.write(90); 

  // Enter test mode if touch sensor active at the beginning
  delay(1000);
  testMode = digitalRead(TOUCH_PIN) == TOUCH_ON;
  if (testMode) {
    digitalWrite(LED_BUILTIN, LOW);
    // Wait for touch released
    while (digitalRead(TOUCH_PIN) == TOUCH_ON) {
      delay(100);
    }
    digitalWrite(LED_BUILTIN, HIGH);
  }
}

// Main Loop
void loop() {
  if (testMode) {
    doTest();
  } else {
    loopRobot();
  }
}

// Loop in normal mode
void loopRobot() {
  
  if (digitalRead(SOUND_PIN) == SOUND_ON) { 
    moveAndShake();
    delay(1000);
    lastActionTime = millis();
  }
  
  if (digitalRead(TOUCH_PIN) == TOUCH_ON) {
    happy();
    lastActionTime = millis(); 
  }

  // Idle Animation
  unsigned long currentTime = millis();
  if (currentTime - lastActionTime > 3000) { 
    int action = random(0, 3); 
    if (action == 0) {
      blinkEyes();    
    } 
    else if (action == 1) {
      lookAround(); 
    }
    lastActionTime = currentTime;
  }
} 

// Move robot and shake eyes
void moveAndShake() {
  int angles[] = {40, 140, 90};
  
  for (int j = 0; j < 3; j++) {
    int target = angles[j];
    int currentPos = myServo.read();
    int step = (currentPos < target) ? 2 : -2;
    while (abs(currentPos - target) > 1) {
      currentPos += step;
      myServo.write(currentPos);
      int rx = random(-3, 4);
      int ry = random(-3, 4);
      drawShakingRingEyes(rx, ry);
      delay(10);
    }
  }
  drawEyes(0, 0); 
}

// Happy Eyes Animation
void happy() {
  for (int i = 0; i <= 20; i += 5) { 
    display.clearDisplay();
    display.fillRoundRect(15, 20, 36, 36, 12, SSD1306_WHITE);
    display.fillCircle(33, 70 - i, 24, SSD1306_BLACK); 
    display.fillRoundRect(77, 20, 36, 36, 12, SSD1306_WHITE);
    display.fillCircle(95, 70 - i, 24, SSD1306_BLACK); 
    display.display();
    delay(10);
  }
  delay(1000); 
  drawEyes(0, 0);
}

// Draw shaking eyes
void drawShakingRingEyes(int shakeX, int shakeY) {
  display.clearDisplay();
  
  // Left Eye Ring
  display.drawRoundRect(15 + shakeX, 20 + shakeY, 36, 36, 12, SSD1306_WHITE); 
  display.drawCircle(33 + shakeX, 38 + shakeY, 12, SSD1306_WHITE); 
  
  // Right Eye Ring
  display.drawRoundRect(77 + shakeX, 20 + shakeY, 36, 36, 12, SSD1306_WHITE);
  display.drawCircle(95 + shakeX, 38 + shakeY, 12, SSD1306_WHITE); 
  
  display.display();
}

// Blynk eyes
void blinkEyes() {
  display.clearDisplay();
  display.fillRect(15, 35, 36, 8, SSD1306_WHITE); 
  display.fillRect(77, 35, 36, 8, SSD1306_WHITE);
  display.display();
  delay(100); 
  drawEyes(0, 0);
}

// Move eyes to look around
void lookAround() {
  int directions[] = {-12, 12}; 
  int randDir = directions[random(0, 2)];
  drawEyes(randDir, 0);
  delay(500); 
  drawEyes(0, 0); 
}

// Draw normal eyes
void drawEyes(int xOffset, int yOffset) {
  display.clearDisplay();
  display.fillRoundRect(15 + xOffset, 20 + yOffset, 36, 36, 12, SSD1306_WHITE);
  display.fillRoundRect(77 + xOffset, 20 + yOffset, 36, 36, 12, SSD1306_WHITE);
  display.display();
}

