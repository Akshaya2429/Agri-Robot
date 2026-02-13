#include <DHT.h>
#include <Servo.h>

// ===== Motor Driver Pins =====
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11
#define ENA 5
#define ENB 6

int speedValue = 180;
char command;

// ===== Soil Sensor =====
#define SOIL_PIN A0
int soilThreshold = 600;

// ===== Pump Relay =====
#define PUMP 7   // Relay IN pin

// ===== DHT11 =====
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ===== Servo =====
Servo soilServo;
#define SERVO_PIN 3

unsigned long previousMillis = 0;
unsigned long interval = 10000;  // Auto check every 10 sec
int irrigationTime = 2000;
void setup()
{
  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Pump
  pinMode(PUMP, OUTPUT);
  digitalWrite(PUMP, HIGH);  // OFF (Relay Active LOW)

  // Bluetooth
  Serial.begin(9600);

  // DHT
  dht.begin();

  // Servo
  soilServo.attach(SERVO_PIN);
  soilServo.write(90);  // Sensor up position
}

void loop()
{
  // ===== Bluetooth Control =====
  if (Serial.available() > 0)
  {
    command = Serial.read();

    if (command == 'F') forward();
    else if (command == 'B') backward();
    else if (command == 'L') left();
    else if (command == 'R') right();
    else if (command == 'S') stopRobot();
    else if (command == 'P') digitalWrite(PUMP, LOW);   // Manual Pump ON
    else if (command == 'O') digitalWrite(PUMP, HIGH);  // Manual Pump OFF
    else if (command == 'C') checkSoil();               // Manual Soil Check
    else if (command == 'T') sendDHT();                 // Read Temp
  }

  // ===== Automatic Irrigation (Works Even If Robot Not Moving) =====
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval)
  {
    previousMillis = currentMillis;
    checkSoil();
  }
}

/////////////////////////////////////////////////////
// ===== SOIL CHECK FUNCTION (SERVO INSERT/REMOVE)
/////////////////////////////////////////////////////

void checkSoil()
{
  Serial.println("Checking Soil...");

  // Insert Sensor
  soilServo.write(0);
  delay(2000);

  int soilValue = analogRead(SOIL_PIN);

  // Remove Sensor
  soilServo.write(90);
  delay(1000);

  Serial.print("Soil Value: ");
  Serial.println(soilValue);

  if (soilValue > soilThreshold)
  {
    Serial.println("Soil Dry - Pump ON");

    digitalWrite(PUMP, LOW);   // Pump ON
    delay(irrigationTime);     // Watering duration
    digitalWrite(PUMP, HIGH);  // Pump OFF

    Serial.println("Irrigation Completed");
  }
  else
  {
    Serial.println("Soil Wet - Pump OFF");
    digitalWrite(PUMP, HIGH);
  }
}

// ===================================================
// ================= MANUAL PUMP =====================
// ===================================================

void manualPumpOn()
{
  digitalWrite(PUMP, LOW);
  Serial.println("Manual Pump ON");
}

void manualPumpOff()
{
  digitalWrite(PUMP, HIGH);
  Serial.println("Manual Pump OFF");
}

/////////////////////////////////////////////////////
// ===== DHT FUNCTION
/////////////////////////////////////////////////////

void sendDHT()
{
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum))
  {
    Serial.println("DHT Error");
    return;
  }

  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" C  Hum: ");
  Serial.print(hum);
  Serial.println(" %");
}

/////////////////////////////////////////////////////
// ===== MOVEMENT FUNCTIONS (UNCHANGED)
/////////////////////////////////////////////////////

void forward()
{
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward()
{
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left()
{
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right()
{
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

