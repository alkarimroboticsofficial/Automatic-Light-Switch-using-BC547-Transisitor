#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Custom I2C Pin Definitions
const int I2C_SDA = 21;
const int I2C_SCL = 20;

// Hardware Pin Definition for Transistor Base Trigger
#define TRANSISTOR_PIN 41

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup()
{
  // Set the transistor trigger pin as output
  pinMode(TRANSISTOR_PIN, OUTPUT);

  // FIX: Force ESP32 to route the I2C bus through Pins 21 and 20
  Wire.begin(I2C_SDA, I2C_SCL);

  // Initialize and turn on backlight for the 16x2 LCD
  lcd.init();
  lcd.backlight();

  // Display Title on First Row
  lcd.setCursor(0, 0);
  lcd.print("LED Control");
}

void loop()
{
  // Send 3.3V to BC547 Base (Transistor turns ON, closing the circuit)
  digitalWrite(TRANSISTOR_PIN, HIGH);

  lcd.setCursor(0, 1);
  lcd.print("LED: ON  "); // Extra spaces erase old characters cleanly

  delay(3000); // Keep ON for 3 seconds

  // Send 0V to BC547 Base (Transistor turns OFF, opening the circuit)
  digitalWrite(TRANSISTOR_PIN, LOW);

  lcd.setCursor(0, 1);
  lcd.print("LED: OFF ");

  delay(3000); // Keep OFF for 3 seconds
}
