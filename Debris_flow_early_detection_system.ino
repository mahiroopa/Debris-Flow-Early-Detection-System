#include <Wire.h>
#include <math.h>

const int rainPin = A0;
const int soilPin = A1;
const int vibrationPin = 4;
const int trigPin = 5;
const int echoPin = 6;

const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 7;
const int buzzer = 8;

const int RAIN_LIMIT = 500;
const int SOIL_LIMIT = 500;
const int DIST_LIMIT = 20;

const bool VIBRATION_ACTIVE_LOW = false;
const bool BUZZER_ACTIVE_LOW = true;

const float MOVEMENT_LIMIT = 3.0;

const uint8_t MPU_ADDR = 0x68;

int rainValue = 0;
int soilValue = 0;
int vibrationValue = 0;
int distance = 999;

float accelerationMagnitude = 0.0;

bool heavyRain = false;
bool wetSoil = false;
bool vibrationDetected = false;
bool abnormalMovement = false;
bool nearbyObject = false;

int riskScore = 0;

bool mpuInit()
{
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);

  if (Wire.endTransmission() != 0)
    return false;

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1A);
  Wire.write(0x04);
  Wire.endTransmission();

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1C);
  Wire.write(0x10);
  Wire.endTransmission();

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1D);
  Wire.write(0x04);
  Wire.endTransmission();

  return true;
}

bool mpuRead(float &ax, float &ay, float &az)
{
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0)
    return false;

  if (Wire.requestFrom(MPU_ADDR, (uint8_t)6) != 6)
    return false;

  int16_t rawX = Wire.read() << 8;
  rawX |= Wire.read();

  int16_t rawY = Wire.read() << 8;
  rawY |= Wire.read();

  int16_t rawZ = Wire.read() << 8;
  rawZ |= Wire.read();

  ax = rawX / 4096.0 * 9.81;
  ay = rawY / 4096.0 * 9.81;
  az = rawZ / 4096.0 * 9.81;

  return true;
}

int readDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  unsigned long duration =
      pulseIn(echoPin, HIGH, 30000UL);

  if (duration == 0)
    return 999;

  return (int)(duration * 0.0343 / 2.0);
}

void turnOffIndicators()
{
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);

  // Active-LOW buzzer OFF
  digitalWrite(buzzer, HIGH);
}

void setup()
{
  Serial.begin(9600);

  Wire.begin();

  pinMode(vibrationPin, INPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(trigPin, LOW);

  turnOffIndicators();

  if (!mpuInit())
  {
    Serial.println("ERROR: MPU6050 not detected!");
    Serial.println("Check VCC, GND, SDA and SCL.");

    while (true)
    {
      digitalWrite(redLED, HIGH);
      delay(300);

      digitalWrite(redLED, LOW);
      delay(300);
    }
  }

  Serial.println("================================");
  Serial.println(" DEBRIS FLOW DETECTION SYSTEM");
  Serial.println("================================");
  Serial.println("System is ready.");
  Serial.println("--------------------------------");
}

void loop()
{
  
  rainValue = analogRead(rainPin);
  soilValue = analogRead(soilPin);

  vibrationValue = digitalRead(vibrationPin);

  distance = readDistance();

  float ax = 0.0;
  float ay = 0.0;
  float az = 9.81;

  if (mpuRead(ax, ay, az))
  {
    accelerationMagnitude =
        sqrt(ax * ax + ay * ay + az * az);

    abnormalMovement =
        fabs(accelerationMagnitude - 9.81)
        > MOVEMENT_LIMIT;
  }
  else
  {
    accelerationMagnitude = 0.0;
    abnormalMovement = false;

    Serial.println("WARNING: MPU6050 read failed.");
  }

  heavyRain = (rainValue < RAIN_LIMIT);

  wetSoil = (soilValue < SOIL_LIMIT);

  if (VIBRATION_ACTIVE_LOW)
  {
    vibrationDetected = (vibrationValue == LOW);
  }
  else
  {
    vibrationDetected = (vibrationValue == HIGH);
  }

  nearbyObject =
      (distance != 999 && distance < DIST_LIMIT);

  
  riskScore = 0;

  if (heavyRain)
    riskScore++;

  if (wetSoil)
    riskScore++;

  if (vibrationDetected)
    riskScore++;

  if (abnormalMovement)
    riskScore++;

  if (nearbyObject)
    riskScore++;

  
  turnOffIndicators();

  if (riskScore >= 3)
  {
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, LOW);

    Serial.println("STATUS: HIGH RISK");
    Serial.println("Check the model immediately.");
  }

  else if (riskScore >= 1)
  {
    digitalWrite(yellowLED, HIGH);

    digitalWrite(buzzer, HIGH);

    Serial.println("STATUS: WARNING");
    Serial.println("Warning conditions detected.");
  }

  else
  {
    digitalWrite(greenLED, HIGH);

    digitalWrite(buzzer, HIGH);

    Serial.println("STATUS: NORMAL");
    Serial.println("No configured warning conditions.");
  }

  Serial.print("Rain: ");
  Serial.print(rainValue);

  Serial.print(" | Soil: ");
  Serial.print(soilValue);

  Serial.print(" | Vibration: ");
  Serial.print(vibrationValue);

  Serial.print(" | Distance: ");

  if (distance == 999)
  {
    Serial.print("No echo");
  }
  else
  {
    Serial.print(distance);
    Serial.print(" cm");
  }

  Serial.print(" | Acceleration: ");
  Serial.print(accelerationMagnitude, 2);
  Serial.print(" m/s^2");

  Serial.print(" | Movement: ");
  Serial.print(abnormalMovement ? "YES" : "NO");

  Serial.print(" | Risk Score: ");
  Serial.print(riskScore);
  Serial.println("/5");

  Serial.println("--------------------------------");

  delay(500);
}