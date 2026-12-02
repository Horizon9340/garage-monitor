#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// def pins
const int buttonPin = 25;

// buttons and screen number
int currentScreen = 0;
bool previousButtonState = HIGH;

// declare functions so the program doesn't emasculate me
void drawProgressBar(int x, int y, int width, int height, double proportion);
void drawSystemMonitor();
void drawSecondScreen();

Adafruit_SSD1306 display(128, 64, &Wire, -1);

// defines RAM variables as unsigned 32-bit integers (beats me)
uint32_t freeRAM = 0;
uint32_t totalRAM = 0;
double percent = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  pinMode(buttonPin, INPUT_PULLUP);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3c)) {
    Serial.println("Display initialization failed.");
    while (true) {
      delay(1000);
    }
  }

  // OLED display configure setup
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

}

void loop() {
  display.clearDisplay();

  // RAM and usage percent calculations
  freeRAM = ESP.getFreeHeap();
  totalRAM = ESP.getHeapSize();
  percent = 1 - (static_cast<double>(freeRAM) / totalRAM); // turns freeRAM into a double to avoid integer division (prevents evisceration of decimal places)

  // button state bullcrap
  bool buttonState = digitalRead(buttonPin);

  if(buttonState == LOW && previousButtonState == HIGH) {
    currentScreen = (currentScreen + 1) % 3;
  }

  previousButtonState = buttonState;

  // screen switch statement
  switch (currentScreen){
    case 0:
      break;
    case 1:
      drawSystemMonitor();
      break;
    case 2:
      drawSecondScreen();
      break;
  }

  display.display();

}

// custom helper functions

// creates a progress/loading bar, or a usage bar
void drawProgressBar(int x, int y, int width, int height, double proportion) {
  display.drawRect(x, y, width, height, SSD1306_WHITE);
  display.fillRect(x + 2, y + 2, (width - 4) * proportion, height - 4, SSD1306_WHITE);
};

// Creates the initial status screen
void drawSystemMonitor() {
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("ESP32 SYSTEM MONITOR");
  display.drawLine(0, 14 ,127, 14, SSD1306_WHITE);

  display.setCursor(0, 20);

  display.printf("Uptime: %lums\n", millis());
  display.printf("CPU: %lu MHz\n", ESP.getCpuFreqMHz()); 
  display.printf("RAM: %luKB/%luKB\n", (freeRAM / 1000), (totalRAM / 1000));
  
  drawProgressBar(0, 45, 128, 10, percent); // configure progress bar

  display.setCursor(0, 57);
  display.printf("%.1f%% used", percent * 100);
};

void drawSecondScreen() {
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("This is new screen");
  display.drawLine(0, 14 ,127, 14, SSD1306_WHITE);
};
