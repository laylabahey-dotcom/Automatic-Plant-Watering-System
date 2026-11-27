int moistureRead = A0;
float moistureVal = 0;
int relaypin = 5;
int wateringStatus = 0;
float humidityPercentage = 0;

const int dryValue = 614; //dry value = 3 volt. 3/5 *1023 = 614 
const int wetValue = 205; //wet value = 1 volt. 1/5 *1023 = 205

void setup() {
  Serial.begin(9600);
  pinMode(moistureRead, INPUT);
  pinMode(relaypin, OUTPUT);
}

void loop() {
    moistureVal = analogRead(moistureRead);

  //moisture level between 1 and 3 V.
    humidityPercentage = (dryValue - moistureVal)/(dryValue - wetValue) * 100;

    Serial.println(humidityPercentage);
    if(humidityPercentage <= 30){
        wateringStatus = 1;
        digitalWrite(relaypin, HIGH);
        Serial.println("Watering Status: True");
        Serial.println("Soil moisture level is severe!");
        Serial.print("Humidity level: ");
        Serial.print(humidityPercentage);
        Serial.println("%");
        delay(1000);
    } else if(humidityPercentage <= 50){
        wateringStatus = 1;
        digitalWrite(relaypin, HIGH); 
        Serial.println("Watering Status: True");
        Serial.println("Soil moisture level is concerning!");
        Serial.print("Humidity level: ");
        Serial.print(humidityPercentage);
        Serial.println("%");
        delay(1000);
    }
      else if(humidityPercentage <= 80){
        wateringStatus = 0;
        digitalWrite(relaypin, LOW);
        Serial.println("Watering Status: False");
        Serial.println("Soil moisture level is alright!");
        Serial.print("Humidity level: ");
        Serial.print(humidityPercentage);
        Serial.println("%");
        delay(1000);
      }
    else {
      wateringStatus = 0;
        digitalWrite(relaypin, LOW);  
        Serial.println("Watering Status: False");
        Serial.println("Soil moisture level is excellent!");
        Serial.print("Humidity level: ");
        Serial.print(humidityPercentage);
        Serial.println("%");
        delay(1000);
    }
  }

