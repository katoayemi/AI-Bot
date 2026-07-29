#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "all_frames.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Animation
#define FRAME_DELAY 42  // 24FPS          

// Touch
#define TOUCH_PIN 4

int touchState = 0;
unsigned long touchStartTime = 0;
int currentMode = 0;
// 0 = normal, 1 = happy, 2 = angry

void setup() {
  Serial.begin(115200);
  pinMode(TOUCH_PIN, INPUT);

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  display.clearDisplay();
  display.display();
}
 int startFrame = 700;   // change this
int endFrame = 800;   // change this

void loop() {
  static unsigned long lastFrameTime = 0;
  static int currentFrame = 0;

  static bool wasTouched = false;
  static unsigned long touchStart = 0;

  unsigned long currentTime = millis();
  int touchState = digitalRead(TOUCH_PIN);

  int currentMode = 0; // 0 = normal, 1 = happy, 2 = angry

  // ===== REAL-TIME TOUCH =====
  if (touchState == HIGH) {
    if (!wasTouched) {
      touchStart = millis();
      wasTouched = true;
    }

    unsigned long duration = millis() - touchStart;

    if (duration < 800) {
      currentMode = 1; // 😊 soft touch
    } else {
      currentMode = 2; // 😠 long press
    }

  } else {
    wasTouched = false;
    currentMode = 0; // back to normal immediately
  }

  // ===== FRAME UPDATE =====
  if (currentTime - lastFrameTime >= FRAME_DELAY) {
    lastFrameTime = currentTime;

    display.clearDisplay();

    int frameIndex;

    if (currentMode == 1) {
      // 😊 HAPPY → 500–600
      frameIndex = 500 + (currentFrame % 100);
    } 
    else if (currentMode == 2) {
      // 😠 ANGRY → 600–700
      frameIndex = 600 + (currentFrame % 100);
    } 
    else {
      // 🎞️ NORMAL → 0–600 + 700–771
      int totalNormalFrames = 600 + 72;
      int f = currentFrame % totalNormalFrames;

      if (f < 600) {
        frameIndex = f;
      } else {
        frameIndex = 700 + (f - 600);
      }
    }

    display.drawBitmap(0, 0, frames[frameIndex], FRAME_WIDTH, FRAME_HEIGHT, SSD1306_WHITE);
    display.display();

    currentFrame++;
  }
}