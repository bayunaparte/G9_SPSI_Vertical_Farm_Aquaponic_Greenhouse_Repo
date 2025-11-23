#include <Adafruit_Sensor.h>

#include <DHT22.h>

#include <DHT22.h>

/*
  VIVA Assignment: Vertical Farm Aquaponic Greenhouse (VFAG)
  
  Course: MFB2012 - Structured Programming and System Interfacing
  
  Lecturer: Mr. Syaifuddin Bin Mohd

  Title: VFAG C++ Code for Arduino IDE Prototype Testing

  Name_1: Mohammad Sultan Albany bin Husnul Afif
  Student_ID_1: 22009459

  Name_2: Muhammad Ziyad Zubaiyr Bin Mohd Azman
  Student_ID_2: 22010899

  Name_3: Muhammad Rafif Rahizal Bin Muhammad Rizal
  Student_ID_3: 22011218

  Name_4: Ummi Khalidah Binti Azman
  Student_ID_4: 24006619
*/

// Library Inclusion (Arduino IDE)
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Pin Definitions (Arduino IDE)
#define DHTPIN 7
#define DHTTYPE DHT22
#define RelayPin1 2
#define RelayPin2 3
#define LEDRedPin 8
#define LEDYellowPin 9
#define LEDGreenPin 10
#define BuzzerPin 11
int MoistureSensor1 = A0;
int MoistureSensor2 = A1;
int MoistureSensorMin = 0;
int MoistureSensorMax = 1023;
int WaterLvlSensor = A2;
int WaterLvlMin = 0;
int WaterLvlMax = 699;

// Temperature & Humidity Sensor Setup (Digital Input)
DHT dht(DHTPIN, DHTTYPE);

// LCD Setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Global Variables
float temperature = 0.0;
int humidity = 0.0;
int MoistValue1 = 0;
int MoistValue2 = 0;
int WaterSensor = 0;

void setup() {
  
  Serial.begin(9600);
  Serial.println("==================================");
  Serial.println("Vertical Farm Aquaponic Greenhouse");
  Serial.println("==================================");
  delay(50);

  dht.begin(); // DHT22 Reading Initialization

  // Water Pump Output Relay Pins Setup
  pinMode(RelayPin1, OUTPUT);
  pinMode(RelayPin2, OUTPUT);

  // LED Output Pins Setup
  pinMode(LEDGreenPin, OUTPUT);
  pinMode(LEDYellowPin, OUTPUT);
  pinMode(LEDRedPin, OUTPUT);

  // LCD Screen Setup
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print(" Initializing.. ");
  delay(1000);
  lcd.setCursor(0,1);
  lcd.print("Display Mode: ON");
  delay(1000);
  lcd.clear(); // Clearance of Display Mode Initialization

  // Buzzer Output Pins Setup
  pinMode(BuzzerPin, OUTPUT);

}

void loop() {

  // 1st Code Segment: Obtain Input Data from Sensors

  // Soil Moisture Sensor1 Readings
  MoistValue1 = analogRead(MoistureSensor1);
  float RH1 = map(MoistValue1, MoistureSensorMin, MoistureSensorMax, 100, 0);
  Serial.print("Moisture Content [RH1]: ");
  Serial.print(RH1, 2);
  Serial.print("%");
  delay(100);

  Serial.println(); // New Line Monitor Display

  // Soil Moisture Sensor2 Readings
  MoistValue2 = analogRead(MoistureSensor2);
  float RH2 = map(MoistValue2, MoistureSensorMin, MoistureSensorMax, 100, 0);
  Serial.print("Moisture Content [RH2]: ");
  Serial.print(RH2, 2);
  Serial.print("%");
  delay(100);

  Serial.println(); // New Line Monitor Display

  // Water Level Depth Sensor Reading
  WaterSensor = analogRead(WaterLvlSensor);
  int WaterDepthLvl = map(WaterSensor, WaterLvlMin, WaterLvlMax, 0, 100);
  Serial.print("Water Depth Level: ");
  Serial.print(WaterDepthLvl);
  Serial.print("%");

  Serial.println(); // New Line Monitor Display

  // Temperature and Humidity Readings
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  if (isnan(temperature) || isnan(humidity)){
    Serial.print("Failed to read from DHT Sensor!");
    Serial.println();
    lcd.setCursor(1,0);
    lcd.print("Failed to read");
    lcd.setCursor(0,1);
    lcd.print("from DHT Sensor!");
    return;
  }

  Serial.println(); // New Line Monitor Display

  // 2nd Code Segment: Data Processing by Microcontroller

  // Conditional Processes for Soil Moisture Sensor #1 & Water Pump
  if (RH1 > 70) {
    digitalWrite(RelayPin1, 1);
    Serial.println("1st Soil Moisture Content: SOAKED");
    Serial.println("Water Pump: OFF");
    delay(500);
  }
  else if (RH1 >= 50 && RH1 <= 70) {
    digitalWrite(RelayPin1, 1);
    Serial.println("1st Soil Moisture Content: MOIST");
    Serial.println("Water Pump: OFF");
    delay(500);
  }
  else if (RH1 >= 0 && RH1 < 50) { // Debugging for Removal of Soil Moisture Sensor
    digitalWrite(RelayPin1, 0);
    Serial.println("1st Soil Moisture Content: DRY");
    Serial.println("Water Pump: ON");
    delay(500);
  }
  
  // Conditional Processes for Soil Moisture Sensor #2 & Water Pump
  if (RH2 > 70) {
    digitalWrite(RelayPin2, 1);
    Serial.println("2nd Soil Moisture Content: SOAKED");
    Serial.println("Water Pump: OFF");
    delay(500);
  }
  else if (RH2 >= 50 && RH2 <= 70) {
    digitalWrite(RelayPin2, 1);
    Serial.println("2nd Soil Moisture Content: MOIST");
    Serial.println("Water Pump: OFF");
    delay(500);
  }
  else if (RH2 >= 0 && RH2 < 50) {
    digitalWrite(RelayPin2, 0);
    Serial.println("2nd Soil Moisture Content: DRY");
    Serial.println("Water Pump: ON");
    delay(500);
  }

  // Conditional Processes for LEDs Based on Water Depth Level
  if (WaterDepthLvl >= 0 && WaterDepthLvl < 40) {
    digitalWrite(LEDRedPin, HIGH);
    delay(200);
    digitalWrite(LEDRedPin, LOW);
    delay(20);
    digitalWrite(BuzzerPin, HIGH); // Alarm Activated
  }
  else if (WaterDepthLvl >= 40 && WaterDepthLvl < 80) {
    digitalWrite(LEDYellowPin, HIGH);
    delay(200);
    digitalWrite(LEDYellowPin, LOW);
    delay(20);
    digitalWrite(BuzzerPin, LOW); // Alarm Deactivated
  }
  else {
    digitalWrite(LEDGreenPin, HIGH);
    delay(200);
    digitalWrite(LEDGreenPin, LOW);
    delay(20);
    digitalWrite(BuzzerPin, LOW); // Alarm Deactivated
  }

  // 3rd Code Segment: Processed Data Display on LCD Screen

  // LCD Screen for Temperature and Relative Humidity Display on LCD Screen
  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temperature, 2);
  lcd.print("C|RH:");
  lcd.print(humidity);
  lcd.print("%");

  // LCD Screen for Soil Moisture Content Display on LCD Screen
  lcd.setCursor(0,1);
  if (RH1 > 50 && RH2 > 50) {
    lcd.print("S1:DAMP|S2:DAMP");
  }
  else if (RH1 < 50 && RH2 > 50) {
    lcd.print("S1:DRY | S2:DAMP");
  }
  else if (RH1 > 50 && RH2 < 50) {
    lcd.print("S1:DAMP | S2:DRY");
  }
  else if (RH1 < 50 && RH2 < 50) {
    lcd.print("S1:DRY | S2:DRY");
  }
  else {
    lcd.print("Reading Failed!");
  }
  
} 
