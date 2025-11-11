#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize the LCD with the I2C address (adjust if necessary)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  while (!Serial);

  Serial.println("LoRa Receiver");

  // Initialize LoRa on the same frequency as the transmitter
  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }

  // Initialize the LCD
  lcd.begin();
  lcd.backlight(); // Turn on the backlight
  lcd.print("LoRa Receiver");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Try to parse incoming LoRa packets
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String incoming = "";

    // Read the incoming packet
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }

    Serial.println("Received packet: " + incoming);

    // Check what kind of data we received
    if (incoming.startsWith("Date: ")) {
      // Display Date on LCD
      String date = incoming.substring(6); // Extract date after "Date: "
      Serial.println("Date: " + date);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Date:");
      lcd.setCursor(0, 1);
      lcd.print(date);
    } else if (incoming.startsWith("Latitude: ")) {
      // Parse Latitude and Longitude
      int latIndex = incoming.indexOf("Latitude: ");
      int lonIndex = incoming.indexOf(", Longitude: ");

      if (latIndex != -1 && lonIndex != -1) {
        String latitude = incoming.substring(latIndex + 10, lonIndex);
        String longitude = incoming.substring(lonIndex + 13);

        Serial.print("Latitude: ");
        Serial.println(latitude);
        Serial.print("Longitude: ");
        Serial.println(longitude);

        // Display Latitude and Longitude on LCD
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Lat: " + latitude);
        lcd.setCursor(0, 1);
        lcd.print("Lon: " + longitude);
      } else {
        Serial.println("Invalid location data");
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Invalid location");
      }
    } else {
      Serial.println("Unknown packet type");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Unknown data");
    }
  }
}
