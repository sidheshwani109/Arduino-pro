#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {

  Wire.begin(8, 9);   // SDA = GPIO8, SCL = GPIO9 (ESP32-C3)

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    while(true); // OLED not found
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 10);
  display.println("ESP32-C3");
  display.display();

  delay(2000);
}

void loop() {

  display.clearDisplay();
  
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("Counter:");

  static int count = 0;

  display.setTextSize(3);
  display.setCursor(20,25);
  display.println(count);

  display.display();

  count++;
  delay(1000);
}
