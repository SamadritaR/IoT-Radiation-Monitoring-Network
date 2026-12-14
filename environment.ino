// Wireless Sensor Network for Environmental Radiation Monitoring using IoT
// NodeMCU firmware (Arduino IDE 1.8.15), transcribed from the project presentation.
// Reads DHT11 (temperature, humidity), BMP280 (pressure), a gas sensor and a sound sensor,
// shows readings on a 16x2 LCD, sounds a buzzer and sends an SMS through a SIM800 GSM module
// when any reading crosses its threshold.

const String PHONE = "+10000000000";   // alert number (placeholder)
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_BMP280.h>
#include "DHT.h"
#define DHT11PIN 13
#include <LiquidCrystal.h>
int sound_analog = 12;
int sound = 5;

#define rxPin 4
#define txPin 2
#define BAUD_RATE 9600
HardwareSerial sim800(1);

String smsStatus, senderNumber, receivedDate, msg;
boolean isReply = false;

#define BMP_SCK  (13)
#define BMP_MISO (12)
#define BMP_MOSI (11)
#define BMP_CS   (10)

LiquidCrystal lcd(19, 23, 18, 17, 16, 15);

int buzzer = 14;

Adafruit_BMP280 bmp; // I2C
//Adafruit_BMP280 bmp(BMP_CS); // hardware SPI
//Adafruit_BMP280 bmp(BMP_CS, BMP_MOSI, BMP_MISO, BMP_SCK);

DHT dht(DHT11PIN, DHT11);

void setup()
{
  lcd.begin(16, 2);
  Serial.begin(9600);
  /* Start the DHT11 Sensor */
  dht.begin();
  pinMode(sound, INPUT);
  pinMode(buzzer, OUTPUT);
  lcd.setCursor(0, 0);
  lcd.print("  ENVIRONMENTAL ");
  lcd.setCursor(0, 1);
  lcd.print(" SENSOR NETWORK ");

  sim800.begin(BAUD_RATE, SERIAL_8N1, rxPin, txPin);
  Serial.println("SIM800L serial initialize");

  smsStatus = "";
  senderNumber = "";
  receivedDate = "";
  msg = "";

  sim800.print("AT+CMGF=1\r"); // SMS text mode

  Serial.println(F("BMP280 test"));

  //if (!bmp.begin(BMP280_ADDRESS_ALT, BMP280_CHIPID)) {
  if (!bmp.begin(0x76)) {
    Serial.println(F("Could not find a valid BMP280 sensor, check wiring or "
                     "try a different address!"));
    while (1) delay(10);
  }
  delay(2000);

  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     /* Operating Mode. */
                  Adafruit_BMP280::SAMPLING_X2,     /* Temp. oversampling */
                  Adafruit_BMP280::SAMPLING_X16,    /* Pressure oversampling */
                  Adafruit_BMP280::FILTER_X16,      /* Filtering. */
                  Adafruit_BMP280::STANDBY_MS_500); /* Standby time. */
}

void Reply(String text)
{
  sim800.print("AT+CMGF=1\r");
  delay(1000);
  sim800.print("AT+CMGS=\"" + PHONE + "\"\r");
  delay(1000);
  sim800.print(text);
  delay(100);
  sim800.write(0x1A); // ascii code for ctrl-26
  delay(1000);
}

void loop()
{
  float humi = dht.readHumidity();
  float temp = dht.readTemperature();
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print(" C ");
  Serial.print("Humidity: ");
  Serial.println(humi);
  lcd.setCursor(0, 0);
  lcd.print("TEMP:");
  lcd.print(temp);
  lcd.print(" cel");
  lcd.setCursor(0, 1);
  lcd.print("HUMIDITY:");
  lcd.print(humi);
  delay(2000);

  if (temp > 30)
  {
    Serial.print("Alert...!!!! High temperature detected ");
    lcd.setCursor(0, 0);
    lcd.print("Alert..!!!");
    lcd.setCursor(0, 1);
    lcd.print("High Temperature");
    digitalWrite(buzzer, HIGH);
    Reply("High Temperature");
    delay(2000);
    digitalWrite(buzzer, LOW);
  }
  if (humi > 60)
  {
    Serial.print("Alert...!!!! High Humidity level detected ");
    lcd.setCursor(0, 0);
    lcd.print("Alert..!!!");
    lcd.setCursor(0, 1);
    lcd.print("High Humidity level");
    digitalWrite(buzzer, HIGH);
    Reply("High Humidity level");
    delay(2000);
    digitalWrite(buzzer, LOW);
  }

  lcd.clear();
  int val_analog = analogRead(sound_analog);
  Serial.print(val_analog);
  lcd.setCursor(0, 0);
  lcd.print("GAS LEVEL:");
  lcd.print(val_analog);
  delay(2000);
  if (val_analog > 800)
  {
    Serial.print("Alert...!!!! High Gas detected ");
    lcd.setCursor(0, 0);
    lcd.print("Alert..!!!");
    lcd.setCursor(0, 1);
    lcd.print("High GAS level");
    digitalWrite(buzzer, HIGH);
    Reply("High gas leakage detected");
    delay(2000);
    digitalWrite(buzzer, LOW);
  }

  Serial.print(F("Temperaturebmp = "));
  Serial.print(bmp.readTemperature());
  Serial.println(" *C");

  Serial.print(F("Pressure = "));
  Serial.print(bmp.readPressure());
  Serial.println(" Pa");
  lcd.setCursor(0, 1);
  lcd.print("pressure:");
  lcd.print(bmp.readPressure());
  delay(2000);
  if (bmp.readPressure() < 91225)
  {
    lcd.setCursor(0, 0);
    lcd.print("Alert...!!!!!");
    lcd.setCursor(0, 1);
    lcd.print("High Air pressure");
    digitalWrite(buzzer, HIGH);
    Reply("High pressure detected");
    delay(2000);
    digitalWrite(buzzer, LOW);
  }

  Serial.print(F("Approx altitude = "));
  Serial.print(bmp.readAltitude(1013.25)); /* Adjusted to local forecast! */
  Serial.println(" m");

  Serial.println();
  delay(2000);

  lcd.clear();
  if (digitalRead(sound))
  {
    digitalWrite(buzzer, HIGH);
    lcd.setCursor(0, 0);
    lcd.print("high sound detected");
    Reply("high sound detected");
    delay(500);
    digitalWrite(buzzer, LOW);
  }
  // The presentation shows the sketch up to this point. The remaining else branch
  // and the ThingSpeak upload step were not captured in the slides.
}
