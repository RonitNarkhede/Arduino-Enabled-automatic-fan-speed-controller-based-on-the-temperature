#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHT_PIN   4
#define FAN_PIN   9
#define DHTTYPE   DHT11

#define TEMP_LOW   25     
#define TEMP_MED   30     
#define TEMP_HIGH  35      
#define TEMP_MAX   45      

DHT dht(DHT_PIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); 

void setup() {
  delay(3000);
  Serial.begin(9600);

  pinMode(FAN_PIN, OUTPUT);
  analogWrite(FAN_PIN, 0);

  dht.begin();

  Wire.begin();
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("  TEMP MONITOR  ");
  lcd.setCursor(0, 1);
  lcd.print(" FAN CONTROLLER ");
  delay(3000);
  lcd.clear();
}

void loop() {
  float temp1 = dht.readTemperature();
  delay(500);
  float temp2 = dht.readTemperature();
  delay(500);
  float temp = (temp1 + temp2) / 2.0;  
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SENSOR ERROR    ");
    lcd.setCursor(0, 1);
    lcd.print("CHECK PIN 4     ");
    analogWrite(FAN_PIN, 0);
    Serial.println("ERROR: DHT11 not found!");
    delay(2000);
    return;
  }

  int pwmValue = 0;
  String sts = "";
  int fanPercent = 0;

  if (temp < TEMP_LOW) {
    pwmValue   = 0;
    sts        = "OFF ";
    fanPercent = 0;

  } else if (temp >= TEMP_LOW && temp < TEMP_MED) {
    pwmValue   = map((int)temp, TEMP_LOW, TEMP_MED, 80, 130);
    sts        = "LOW ";
    fanPercent = map(pwmValue, 0, 255, 0, 100);

  } else if (temp >= TEMP_MED && temp < TEMP_HIGH) {
    pwmValue   = map((int)temp, TEMP_MED, TEMP_HIGH, 130, 200);
    sts        = "MED ";
    fanPercent = map(pwmValue, 0, 255, 0, 100);

  } else if (temp >= TEMP_HIGH && temp < TEMP_MAX) {
    pwmValue   = map((int)temp, TEMP_HIGH, TEMP_MAX, 200, 255);
    sts        = "HIGH";
    fanPercent = map(pwmValue, 0, 255, 0, 100);

  } else {
    pwmValue   = 255;
    sts        = "MAX ";
    fanPercent = 100;
  }

  analogWrite(FAN_PIN, pwmValue);

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 1);
  lcd.print((char)223);
  lcd.print("C H:");
  lcd.print((int)hum);
  lcd.print("%  ");

  lcd.setCursor(0, 1);
  lcd.print("Fan:");
  lcd.print(sts);
  lcd.print(" ");
  lcd.print(fanPercent);
  lcd.print("%   ");

  Serial.print("Temp:");
  Serial.print(temp, 1);
  Serial.print("C | Hum:");
  Serial.print(hum, 1);
  Serial.print("% | PWM:");
  Serial.print(pwmValue);
  Serial.print(" | Fan:");
  Serial.print(sts);
  Serial.print(" ");
  Serial.print(fanPercent);
  Serial.println("%");

  delay(1000);
}