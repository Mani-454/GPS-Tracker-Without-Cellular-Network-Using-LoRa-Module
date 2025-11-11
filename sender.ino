#include <SPI.h>
#include <LoRa.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>

// GPS module connections
static const int RXPin = 4, TXPin = 3; // Arduino RX pin 4 connected to GPS TX, Arduino TX pin 3 to GPS RX
static const uint32_t GPSBaud = 9600;

TinyGPSPlus gps;
SoftwareSerial ss(RXPin, TXPin);

// LED pins
#define RED_LED_PIN 7
#define GREEN_LED_PIN 8

void setup()
{
  // Initialize Serial Monitor
  Serial.begin(9600);
  
  // Initialize Software Serial for GPS
  ss.begin(GPSBaud);

  // Initialize LoRa
  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  
  // Initialize LED pins
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  
  Serial.println("LoRa GPS Sender");
}

void loop()
{
  // Read data from GPS module
  while (ss.available() > 0)
  {
    char c = ss.read();
    gps.encode(c);
    // Uncomment to see raw GPS data
    // Serial.write(c); 
  }
  
  // Send data every 2 seconds
  static unsigned long lastTransmission = 0;
  if (millis() - lastTransmission >= 2000)
  {
    lastTransmission = millis();
    sendDate();
    delay(1000); // Wait for 1 second before sending the next packet
    sendLocation();
  }
}

void sendDate()
{
  String packet = "";

  // Prepare date packet
  packet += "Date: ";
  if (gps.date.isValid())
  {
    packet += String(gps.date.month());
    packet += "/";
    packet += String(gps.date.day());
    packet += "/";
    packet += String(gps.date.year());
  }
  else
  {
    packet += "INVALID";
  }

  Serial.println("Sending packet: " + packet);

  // Send packet over LoRa
  LoRa.beginPacket();
  LoRa.print(packet);
  LoRa.endPacket();
}

void sendLocation()
{
  String packet = "";

  // Prepare location packet
  if (gps.location.isValid())
  {
    // Turn on Green LED and turn off Red LED
    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(RED_LED_PIN, LOW);

    double latitude = gps.location.lat();
    double longitude = gps.location.lng();

    packet += "Latitude: ";
    packet += String(latitude,6);
    packet += ", Longitude: ";
    packet += String(longitude,6);
  }
  else
  {
    // Turn on Red LED and turn off Green LED
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);

    packet += "Latitude: INVALID, Longitude: INVALID";
  }

  Serial.println("Sending packet: " + packet);

  // Send packet over LoRa
  LoRa.beginPacket();
  LoRa.print(packet);
  LoRa.endPacket();
}
