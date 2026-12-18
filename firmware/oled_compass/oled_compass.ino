#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <QMC5883LCompass.h>

// OLED display dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

QMC5883LCompass compass;

void setup() {
  Serial.begin(9600);
  compass.init();
  
  // Set calibration offsets and scales
  compass.setCalibrationOffsets(361.00, 310.00, -426.00);
  compass.setCalibrationScales(1.01, 1.18, 0.86);

  // Initialize the OLED display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.display();
  delay(2000);  // Pause for 2 seconds
  display.clearDisplay();
  display.display();
}

void loop() {
  int a;
  
  // Read compass values
  compass.read();

  // Return Azimuth reading
  a = compass.getAzimuth();
  
  // Ensure azimuth is within 0-360 range
  if (a < 0) {
    a += 360;
  } else if (a >= 360) {
    a -= 360;
  }
  
  // Determine direction
  String direction;
  if (a >= 338 || a < 23)
    direction = "N";
  else if (a >= 23 && a < 68)
    direction = "NE";
  else if (a >= 68 && a < 113)
    direction = "E";
  else if (a >= 113 && a < 158)
    direction = "SE";
  else if (a >= 158 && a < 203)
    direction = "S";
  else if (a >= 203 && a < 248)
    direction = "SW";
  else if (a >= 248 && a < 293)
    direction = "W";
  else if (a >= 293 && a < 338)
    direction = "NW";

  // Display on OLED
  display.clearDisplay();
  display.setTextSize(2);  // Decrease text size
  display.setTextColor(SSD1306_WHITE);
  
  // Move text and circle positions
  int textX = 10;  // Adjust the text position to the left
  int textY = 20;  // Move text down

  display.setCursor(textX, textY);
  display.print(a);
  
  display.setCursor(textX, textY + 15);  // Move direction text down slightly
  display.print(direction);

  // Move circle down slightly
  int offsetX = 30; // Offset to move the circle to the right
  int centerX = SCREEN_WIDTH / 2 + offsetX;
  int centerY = SCREEN_HEIGHT / 2 + 8; // Move circle down slightly
  int radius = 26;

  // Draw circle and direction line
  display.drawCircle(centerX, centerY, radius, SSD1306_WHITE);

  // Calculate end point of the direction line
  float angle = (90 - a) * 0.0174533; // Adjust angle calculation
  int lineX = centerX + radius * cos(angle);
  int lineY = centerY - radius * sin(angle); // Adjust for Y axis

  display.drawLine(centerX, centerY, lineX, lineY, SSD1306_WHITE);

  // Label the circle with N, S, E, W
  display.setTextSize(1); // Smaller text size for labels
  display.setCursor(centerX - 3, centerY - radius - 8);
  display.print("N");

  display.display();
  
  delay(250);
}