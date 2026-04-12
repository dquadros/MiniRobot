/*
  Mini Robot - Test Mode
  by Daniel Quadros, feb/26
*/

MENU mainMenu = { 
  3, 
  { "Sound", "Display", "Servo" }
};
MENU servoMenu = {
  4,
  { "Left", "Center", "Right", "Exit" },
};

// Test mode
void doTest() {
  switch (readMenu(&mainMenu)) {
    case 0:   // Sound
      testSound();
      break;
    case 1:   // Display
      testDisplay();
      break;
    case 2:   // Servo
      testServo();
      break;
    case -1:  // Timeout
      break;
  }
}

// Test sound detector
void testSound() {
  int sound = digitalRead(SOUND_PIN);
  int newSound;
 
  display.clearDisplay();
  display.fillCircle(64, 32, 20, (sound == SOUND_OFF) ? SSD1306_BLACK : SSD1306_WHITE); 
  display.drawCircle(64, 32, 20, SSD1306_WHITE); 
  display.display();

  // Do test until touch sensor pressed
  while (digitalRead(TOUCH_PIN) == TOUCH_OFF) {
    newSound = digitalRead(SOUND_PIN);
    if (sound != newSound) {
      sound = newSound;
      display.fillCircle(64, 32, 20, (sound == SOUND_OFF) ? SSD1306_BLACK : SSD1306_WHITE); 
      display.drawCircle(64, 32, 20, SSD1306_WHITE); 
      display.display();
      delay(500);
    }
  }

  // Wait for touch released
  digitalWrite(LED_BUILTIN, LOW);
  display.clearDisplay();
  display.display();
  while (digitalRead(TOUCH_PIN) == TOUCH_ON) {
    delay(100);
  }
  digitalWrite(LED_BUILTIN, HIGH);
}

// Test display
void testDisplay() {
  // Show test patern
  display.clearDisplay();
  display.display();
  for (int i = 0; i < 32; i+=2) {
    display.drawRect(i*4, i*2, SCREEN_WIDTH-8*i, SCREEN_HEIGHT-4*i, SSD1306_WHITE);
    display.display();
    delay(100);
  }

  // Wait for touch pressed
  while (digitalRead(TOUCH_PIN) == TOUCH_OFF) {
    delay(100);
  }
  digitalWrite(LED_BUILTIN, LOW);

  // Wait for touch released
  while (digitalRead(TOUCH_PIN) == TOUCH_ON) {
    delay(100);
  }
  digitalWrite(LED_BUILTIN, HIGH);
}

// Test the servo
void testServo() {
  while (true) {
    switch (readMenu(&servoMenu)) {
      case 0:   // Left
        myServo.write(0);
        break;
      case 1:   // Center
        myServo.write(90);
        break;
      case 2:   // Right
        myServo.write(180);
        break;
      case 3:   // Exit
        return;
      case -1:  // Timeout
        break;
    }
}  
}

// Read an option from a menu
int readMenu (MENU *pMenu) {
  int curOption = 0;
  while (true) {
    displayMenu(pMenu, curOption);
    switch (proccessTouch()) {
      case MENU_NEXT:
        if (++curOption == pMenu->nOptions) {
          curOption = 0;
        }
        break;
      case MENU_EXEC:
        return curOption;
        break;
      case MENU_TIMEOUT:
        return -1;
    }
  }
}

void displayMenu(MENU *pMenu, int curOption) {
  display.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
  display.clearDisplay();
  for (int i = 0; i < pMenu->nOptions; i++) {
    display.drawChar(0, i*8, (i==curOption)? '>': ' ', SSD1306_WHITE,SSD1306_BLACK,1);
    display.setCursor(8,i*8);
    display.print(pMenu->options[i]);
  }
  display.display();
}

// Proccess the touch sensor in test mode
MENUEVENT proccessTouch() {
  int pressCount = 0;                 // number of loops with touch sensor "pressed"
  long timeout = millis() + TIMEOUT;  // when to timeout menu selection

  while (true) {
    if (digitalRead(TOUCH_PIN) == TOUCH_ON) {
      // Pressed, increment count
      if (++pressCount > 15) {
        digitalWrite(LED_BUILTIN, LOW);
      }
    } else if (pressCount == 0) {
      if (millis() > timeout) {
        // Long time without pressing
        return MENU_TIMEOUT;
      }
    } else {
      // Released
      digitalWrite(LED_BUILTIN, HIGH);
      return (pressCount > 15) ? MENU_EXEC : MENU_NEXT;
    }
    delay(100);
  }
}
