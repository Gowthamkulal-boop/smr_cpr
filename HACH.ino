#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED settings for ESP32-C3 SuperMini
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 8
#define OLED_SCL 9
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// Existing component pins
#define FSR_PIN 0

#define RED_PIN 3
#define GREEN_PIN 4
#define BLUE_PIN 5

#define BUZZER_PIN 6

// Existing pressure thresholds
#define LIGHT_LIMIT 100
#define GOOD_LIMIT 700
#define HIGH_LIMIT 950

int compressionCount = 0;
bool compressionActive = false;

unsigned long lastDisplayTime = 0;

void setColor(bool red, bool green, bool blue) {
  // Common-cathode RGB LED
  digitalWrite(RED_PIN, red);
  digitalWrite(GREEN_PIN, green);
  digitalWrite(BLUE_PIN, blue);
}

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  setColor(false, false, false);
  noTone(BUZZER_PIN);

  // Start I2C using ESP32-C3 pins
  Wire.begin(OLED_SDA, OLED_SCL);

  // Initialize OLED
  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {
    Serial.println("OLED initialization failed!");
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(10, 10);
    display.println("SMART CPR GLOVE");

    display.setCursor(10, 30);
    display.println("System Starting...");

    display.display();

    Serial.println("OLED working!");
  }

  Serial.println("==============================");
  Serial.println("SMART CPR GLOVE");
  Serial.println("==============================");

  Serial.println("System Starting...");
  delay(1500);
  Serial.println("System Ready!");
}

void loop() {
  int fsrValue = analogRead(FSR_PIN);

  const char* statusText = "";

  // NO PRESSURE
  if (fsrValue <= LIGHT_LIMIT) {
    setColor(false, false, false);
    noTone(BUZZER_PIN);

    compressionActive = false;

    statusText = "NO PRESSURE";
  }

  // LIGHT PRESSURE
  else if (fsrValue < GOOD_LIMIT) {
    setColor(false, false, true);
    noTone(BUZZER_PIN);

    statusText = "LIGHT PRESSURE";
  }

  // TARGET DEMONSTRATION RANGE
  else if (fsrValue <= HIGH_LIMIT) {
    setColor(false, true, false);
    tone(BUZZER_PIN, 2000);

    if (!compressionActive) {
      compressionCount++;
      compressionActive = true;
    }

    statusText = "TARGET DEMO RANGE";
  }

  // HIGH PRESSURE
  else {
    setColor(true, false, false);
    noTone(BUZZER_PIN);

    compressionActive = true;

    statusText = "HIGH PRESSURE";
  }

  // Update OLED and Serial Monitor every 200 ms
  if (millis() - lastDisplayTime >= 200) {
    lastDisplayTime = millis();

    // OLED display
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("SMART CPR GLOVE");

    display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

    display.setCursor(0, 18);
    display.print("FSR: ");
    display.println(fsrValue);

    display.setCursor(0, 30);
    display.println("STATUS:");

    display.setCursor(0, 40);
    display.println(statusText);

    display.setCursor(0, 54);
    display.print("COUNT: ");
    display.println(compressionCount);

    display.display();

    // Serial Monitor
    Serial.print("FSR VALUE: ");
    Serial.print(fsrValue);

    Serial.print(" | STATUS: ");
    Serial.print(statusText);

    Serial.print(" | COMPRESSION COUNT: ");
    Serial.println(compressionCount);
  }

  delay(20);
}