#include <Servo.h>
#include "DHT.h"

#define DHTPIN 2     // Digital pin connected to the DHT11 data pin
#define DHTTYPE DHT11   // DHT 11

DHT dht(DHTPIN, DHTTYPE);
float temp = 0;

//moisture
int moisturePin = A0;
float moistureVal = 0;

int relayPin = 5;
int wateringStatus = 0;

float soilHumidityPercentage = 0;

const int dryValue = 614; //dry value = 3 volt. 3/5 *1023 = 614 
const int wetValue = 205; //wet value = 1 volt. 1/5 *1023 = 205

const int ldrPin = A1;
int ldrValue = 0;//raw light reading 0--1023
const int highLight = 750;
const int lowLight = 250;

const int servoPin = 9;
Servo servo1;
int covered = 90;
int servoAngle = 0;

void setup() {
  Serial.begin(9600);
  pinMode(moisturePin, INPUT);
  pinMode(ldrPin, INPUT);
  pinMode(relayPin, OUTPUT);

  servo1.attach(servoPin);
  servo1.write(0);//moves servo1 to 0deg starting position
  dht.begin();//initializes the dht sensor so its ready to take readings
}

void loop() {
  
 //moisture level between 1 and 3 V, 250 to 850 analog read.
  moistureVal = analogRead(moisturePin);
  soilHumidityPercentage = (dryValue - moistureVal)/(dryValue - wetValue) * 100;

  ldrValue = analogRead(ldrPin);

  servoAngle = constrain(servoAngle,0,180);//clamps the angle range
  
  if(ldrValue >= highLight){
    servoAngle = covered;
    Serial.println("Mini tent centered above plant due to bright light");
  }
  else if(ldrValue > lowLight){
    servoAngle = 0;
    Serial.println("Mini tent removed due to moderate light");
  }
  else{
    servoAngle = 0;
    Serial.println("Mini tent removed due to low light");
  }
  
  //temperature sensor:
  temp = dht.readTemperature();

  // Check if reading failed
  if (isnan(temp)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    delay(1000);
    return;
  }

  if(temp <= 10.0){
    Serial.println("OVERRIDING WATERING SYSTEM!");
    Serial.println("Watering blocked due to low temperature!");
    digitalWrite(relayPin, LOW);
    wateringStatus = 0;
    delay(1000);
  }
  else if(soilHumidityPercentage <= 30){
      wateringStatus = 1;
      digitalWrite(relayPin, HIGH);
      Serial.println("Watering Status: True");
      Serial.println("Soil moisture level is severe!");
      Serial.print("Humidity level: ");
      Serial.print(soilHumidityPercentage);
      Serial.println("%");
      delay(1000);
  } else if(soilHumidityPercentage <= 50){
      wateringStatus = 1;
      digitalWrite(relayPin, HIGH); //ON
      Serial.println("Watering Status: True");
      Serial.println("Soil moisture level is concerning!");
      Serial.print("Humidity level: ");
      Serial.print(soilHumidityPercentage);
      Serial.println("%");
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
      delay(1000);
  }
    servo1.write(servoAngle);//moves servo to final angle

  Serial.println("ldrmodule1 reading: ");
  Serial.print(ldrValue);
  Serial.println("servo1 angle: ");
  Serial.print(servoAngle);

  delay(1000);
  }

