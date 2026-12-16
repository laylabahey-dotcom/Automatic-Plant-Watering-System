#include <Servo.h>
#include "DHT.h"

#include <Wire.h> //I2C commuication library for OLED
#include <Adafruit_GFX.h>//core graphics library for drawing text/shapes on OLED
#include <Adafruit_SSD1306.h>

#define DHTPIN 2     // Digital pin connected to the DHT11 data pin
#define DHTTYPE DHT11   // DHT 11

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); //OLED display object

DHT dht(DHTPIN, DHTTYPE);
float temp = 0;

//moisture
int moisturePin = A0;
float moistureVal = 0;

int relayPin = 5;
int wateringStatus = 0;

float soilHumidityPercentage = 0;

const int dryValue = 205; //dry value = 1 volt. 1/5 *1023 = 205 
const int wetValue = 614; //wet value = 3 volt. 3/5 *1023 = 614

const int ldrPin = 4;
int ldrValue = 0;
const int highLight = 750;

const int servoPin = 9;
Servo servo1;
int covered = 90;
int servoAngle = 0;

  
void servocontrol(int lightVal) {
  if (lightVal >= highLight) {
    servoAngle = 90;
    Serial.println(F("Mini tent centered above plant due to bright light"));
  } else {
    servoAngle = 0;
    Serial.println(F("Mini tent removed due to low light"));
  }
  servoAngle = constrain(servoAngle, 0, 180);
  servo1.write(servoAngle);
}

void oledDisplay() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.print(F("Soil: "));
  display.print(soilHumidityPercentage, 1);
  display.println(F("%"));

  display.print(F("Temp: "));
  display.print(temp, 1);
  display.println(F(" C"));

  display.print(F("LDR: "));
  display.print(ldrValue);
  display.print(F(" Tent: "));
  display.print(servoAngle);
  display.println(F(" deg"));

  display.print(F("Pump Status: "));
  display.println(wateringStatus == 1 ? F("ON") : F("OFF"));

  display.display();
}

void setup() {
  Serial.begin(9600);
  pinMode(moisturePin, INPUT);
  pinMode(ldrPin, INPUT);
  pinMode(relayPin, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) { //initializes OLED and checks I2C response
    Serial.println(F("SSD1306 allocation failed"));
  }
  else { //runs when OLED initializes properly
    display.clearDisplay(); 
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE); 
    display.setCursor(0, 0); 
    display.println("Plant System Ready"); 
    display.display();
    delay(2000);
    display.clearDisplay();
  }
  
  servo1.attach(servoPin);
  servo1.write(0);//moves servo1 to 0deg starting position
  dht.begin();//initializes the dht sensor so its ready to take readings
}

void loop() {
  
   //moisture level between 1 and 3 V, 250 to 850 analog read.
  moistureVal = analogRead(moisturePin);
  //moisture level between 1 and 3 V.
  soilHumidityPercentage = (dryValue - moistureVal)/(dryValue - wetValue) * 100;
  
  ldrValue = digitalRead(ldrPin);
  
  //temperature sensor:
  temp = dht.readTemperature();

  moistureVal = analogRead(soilHumidityPercentage);
  Serial.println(soilHumidityPercentage);
    if(temp<20){
      wateringStatus = 0;
      digitalWrite(relayPin, LOW);
      Serial.println("Overriding watering system because of cold weather!");
      servocontrol(ldrValue);
    }
    else if(soilHumidityPercentage <= 30){
        wateringStatus = 1;
        digitalWrite(relayPin, HIGH);
        Serial.println("Watering Status: True");
        Serial.println("Soil moisture level is severe!");
        Serial.print("Humidity level: ");
        Serial.print(soilHumidityPercentage);
        Serial.println("%");
      servocontrol(ldrValue);
        delay(1000);
    } else if(soilHumidityPercentage <= 50){
        wateringStatus = 1;
        digitalWrite(relayPin, HIGH); 
        Serial.println("Watering Status: True");
        Serial.println("Soil moisture level is concerning!");
        Serial.print("Humidity level: ");
        Serial.print(soilHumidityPercentage);
        Serial.println("%");
      servocontrol(ldrValue);
        delay(1000);
    }
      else if(soilHumidityPercentage <= 80){
        wateringStatus = 0;
        digitalWrite(relayPin, LOW);
        Serial.println("Watering Status: False");
        Serial.println("Soil moisture level is alright!");
        Serial.print("Humidity level: ");
        Serial.print(soilHumidityPercentage);
        Serial.println("%");
        servocontrol(ldrValue);
        delay(1000);
      }
    else {
      wateringStatus = 0;
        digitalWrite(relayPin, LOW);  
        Serial.println("Watering Status: False");
        Serial.println("Soil moisture level is excellent!");
        Serial.print("Humidity level: ");
        Serial.print(soilHumidityPercentage);
        Serial.println("%");
      servocontrol(ldrValue);
        delay(1000);
    }
  
  oledDisplay();
  delay(1000);
  
}


