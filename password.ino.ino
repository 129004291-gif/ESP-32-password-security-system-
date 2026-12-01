#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Keypad.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(128, 64, &Wire, -1);

const byte ROWS = 4;
const byte COLS = 3;

char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

byte rowPins[ROWS] = {13, 14, 27, 26};
byte colPins[COLS] = {25, 32, 33};

Keypad keypad = Keypad(makeKeymap(keys),
  rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 15);
  display.println("Press Key");
  display.display();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    Serial.println(key);

    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(10, 15);
    display.println("You Pressed:");

    display.setTextSize(3);
    display.setCursor(50, 40);
    display.println(key);

    display.display();
  }
}


