#include <Arduino.h>
#include <Wire.h>
/*###GPS*/
#include <TinyGPSPlus.h>
#define RXD2 16
#define TXD2 17
#define GPS_BAUD 9600
int page = 0;
unsigned long lastChange = 0;
// Create an instance of the HardwareSerial class for Serial 2
HardwareSerial gpsSerial(2);
// GPS
TinyGPSPlus gps;

/coucou je suis sur la branche de dev
/*Afficheur*/
// OLED
#include <U8g2lib.h>
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);


/*BME280*/
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#define SEALEVELPRESSURE_HPA (1013.25)
Adafruit_BME280 bme; // I2C
void pageGPS() {
  if (gps.location.isValid()) {
    u8g2.setCursor(0, 12);
    u8g2.print("Lat:");
    u8g2.print(gps.location.lat(), 4);

    u8g2.setCursor(0, 28);
    u8g2.print("Lng:");
    u8g2.print(gps.location.lng(), 4);

    u8g2.setCursor(0, 44);
    u8g2.print("Alt:");
    u8g2.print(gps.altitude.meters()); 

  } else {
    u8g2.setCursor(10, 30);
    u8g2.print("Recherche GPS...");
  }
}
void pageBME() {
  u8g2.setCursor(0, 12);
  u8g2.print("Temp:");
  u8g2.print(bme.readTemperature());
  u8g2.print("C");

  u8g2.setCursor(0, 28);
  u8g2.print("Hum:");
  u8g2.print(bme.readHumidity());
  u8g2.print("%");

  u8g2.setCursor(0, 44);
  u8g2.print("Pres:");
  u8g2.print(bme.readPressure() / 100.0F);
}

void setup_oled()
{
  u8g2.begin();
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(0, 12, "Projet BTS 2026 : Localisation");
}
void setup_gps()
{
  gpsSerial.begin(GPS_BAUD, SERIAL_8N1, RXD2, TXD2);
}
void setup_bme280()
{
  unsigned status;
    
    // default settings
    status = bme.begin(0x76);  
    // You can also pass in a Wire library object like &Wire2
    // status = bme.begin(0x76, &Wire2)
    if (!status) {
        Serial.println("Could not find a valid BME280 sensor, check wiring, address, sensor ID!");
        Serial.print("SensorID was: 0x"); Serial.println(bme.sensorID(),16);
        Serial.print("        ID of 0xFF probably means a bad address, a BMP 180 or BMP 085\n");
        Serial.print("   ID of 0x56-0x58 represents a BMP 280,\n");
        Serial.print("        ID of 0x60 represents a BME 280.\n");
        Serial.print("        ID of 0x61 represents a BME 680.\n");
        while (1) delay(10);
    }
}

void printValues() {

 u8g2.setCursor(0, 10);
  u8g2.print("T:");
  u8g2.print(bme.readTemperature());
  u8g2.print("C");

  u8g2.setCursor(0, 22);
  u8g2.print("P:");
  u8g2.print(bme.readPressure() / 100.0F);
  u8g2.print("hPa");

  u8g2.setCursor(0, 34);
  u8g2.print("Alt:");
  u8g2.print(bme.readAltitude(SEALEVELPRESSURE_HPA));
  u8g2.print("m");

  u8g2.setCursor(0, 46);
  u8g2.print("Hum:");
  u8g2.print(bme.readHumidity());
  u8g2.print("%");


 Serial.println();
}
void setup(){
  // Serial Monitor
  Serial.begin(115200);
  setup_oled();
  setup_gps();  
  setup_bme280();
 
}

void loop(){
   // Lecture GPS (tu gardes ça)
  while (gpsSerial.available() > 0) {
    char gpsData = gpsSerial.read();
    gps.encode(gpsData);
  }

  // Changement automatique de page (toutes les 5 sec)
  if (millis() - lastChange > 5000) {
    page++;
    if (page > 1) page = 0;
    lastChange = millis();
  }

  // Affichage
  u8g2.clearBuffer();

  if (page == 0) {
    pageGPS();
  } 
  else if (page == 1) {
    pageBME();
  }

  u8g2.sendBuffer();
}