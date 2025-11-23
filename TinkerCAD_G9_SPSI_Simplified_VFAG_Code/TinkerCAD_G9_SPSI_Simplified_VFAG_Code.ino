/*
  VIVA Assignment: Vertical Farm Aquaponic Greenhouse
  
  Course: MFB2012 - Structured Programming and System Interfacing
  
  Lecturer: Mr. Syaifuddin Bin Mohd

  Title: VFAG C++ Code for TinkerCAD Simulation

  Name_1: Mohammad Sultan Albany bin Husnul Afif
  Student_ID_1: 22009459

  Name_2: Muhammad Ziyad Zubaiyr Bin Mohd Azman
  Student_ID_2: 22010899

  Name_3: Muhammad Rafif Rahizal Bin Muhammad Rizal
  Student_ID_3: 22011218

  Name_4: Ummi Khalidah Binti Azman
  Student_ID_4: 24006619
*/

// Library Inclusion (TinkerCAD)
#include <Adafruit_LiquidCrystal.h>
#include "Adafruit_LEDBackpack.h"

// Pin Definitions (TinkerCAD)
const int TMP36PIN = A3;
const int RelayPin1 = 2;
const int RelayPin2 = 3;
const int LEDRedPin = 8;
const int LEDYellowPin = 9;
const int LEDGreenPin = 10;
const int BuzzerPin = 11;
const int MoistureSensor1 = A0;
const int MoistureSensor2 = A1;
const int MoistureSensorMin = 0;
const int MoistureSensorMax = 1023;
const int WaterLvlSensor = A2;
const int WaterLvlMin = 0;
const int WaterLvlMax = 1023;

// LCD Setup
Adafruit_LiquidCrystal lcd(0);
Adafruit_7segment led_display1 = Adafruit_7segment();

// Global variables
float temperature = 0.0;
int MoistValue1 = 0;
int MoistValue2 = 0;
int WaterSensor = 0;

void setup() {
  
  // Serial Monitor Output Display Setup
  Serial.begin(9600);
  Serial.println("==================================");
  Serial.println("Vertical Farm Aquaponic Greenhouse");
  Serial.println("==================================");
  delay(50);
  
  // LCD Display Setup
  lcd.begin(16,2);
  lcd.setCursor(0,0);
  lcd.print("Intializing...");
  delay(1000);
  lcd.setCursor(0,1);
  lcd.print("Display Mode: ON");
  delay(1000);
  lcd.clear(); // Clears Setup Text Parameters
  
  // Water Pump Output Relay Pins Setup
  pinMode(RelayPin1, OUTPUT);
  pinMode(RelayPin2, OUTPUT);
  
  // LED Output Pins Setup
  pinMode(LEDGreenPin, OUTPUT);
  pinMode(LEDYellowPin, OUTPUT);
  pinMode(LEDRedPin, OUTPUT);

  // Buzzer Output Pins Setup
  pinMode(BuzzerPin, OUTPUT);
  
}

void loop() {
  
  // 1st Code Segment: Obtain Input Data from Sensors
  
  // Soil Moisture Sensor #1 Readings
  MoistValue1 = analogRead(MoistureSensor1);
  float RH1 = map(MoistValue1, MoistureSensorMin, MoistureSensorMax, 0, 100);
  Serial.print("Moisture Content [RH1]: ");
  Serial.print(RH1, 2);
  Serial.print("%");
  delay(100);
  
  Serial.println(); // New Line Monitor Display
  
  // Soil Moisture Sensor #2 Readings
  MoistValue2 = analogRead(MoistureSensor2);
  float RH2 = map(MoistValue2, MoistureSensorMin, MoistureSensorMax, 0, 100);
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
  
  // Temperature (TMP36 Only for TinkerCAD Simulation) Readings
  int tempReading = analogRead(TMP36PIN);
  float voltage = tempReading * (5.0 / 1023.0);
  temperature = (voltage - 0.5) * 100.0;
  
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
  else if (RH1 >= 0 && RH1 < 50) { // Debugging for Removal of Soil Moisture Sensor #1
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
  else if (RH2 >= 0 && RH2 < 50) { // Debugging for Removal of Soil Moisture Sensor #2
    digitalWrite(RelayPin2, 0);
    Serial.println("2nd Soil Moisture Content: DRY");
    Serial.println("Water Pump: ON");
    delay(500);
  }
  
  // Conditional Processes for LEDs and Buzzer Pin Based on Water Depth Level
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
  
  // LCD Screen for Temperature Display
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.print("C");
  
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