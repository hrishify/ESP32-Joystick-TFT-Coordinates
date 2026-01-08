#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ===== TFT PINS (YOUR DIAGRAM) =====
#define TFT_CS     5
#define TFT_DC     21
#define TFT_RST    22

// ===== JOYSTICK PINS =====
#define JOY_X 34
#define JOY_Y 35

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

int center = 2048;
int deadzone = 400;

void setup() {
  Serial.begin(115200);

  // ESP32 SPI explicit init (IMPORTANT)
  SPI.begin(18, -1, 23, 5);

  analogSetAttenuation(ADC_11db);

  tft.initR(INITR_BLACKTAB);   // 🔴 if blank, try GREENTAB
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
}

void loop() {
  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);

  String dir = "CENTER";

  if (x > center + deadzone) dir = "RIGHT";
  else if (x < center - deadzone) dir = "LEFT";
  else if (y > center + deadzone) dir = "DOWN";
  else if (y < center - deadzone) dir = "UP";

  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(10, 20);

  tft.print("X: ");
  tft.println(x);

  tft.print("Y: ");
  tft.println(y);

  tft.setCursor(10, 80);
  tft.print("DIR:");
  tft.println(dir);

  delay(100);
}

