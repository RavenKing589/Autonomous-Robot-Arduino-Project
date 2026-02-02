#include <Servo.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <SoftwareSerial.h> 

#define DHTPIN 7
#define DHTTYPE DHT22
DHT_Unified dht(DHTPIN, DHTTYPE);

Servo myservo;
int Echo = A4;
int Trig = A5;
int IN1 = 7;
int IN2 = 8;
int IN3 = 9;
int IN4 = 11;
int ENA = 5;
int ENB = 6;
int speed = 140;
int rightDistance = 0;
int leftDistance = 0;
int middleDistance = 0;
float temperatureF = 0.0;
float humidity = 0.0;

SoftwareSerial bluetooth(12, 13);

int Distance_test() {
  digitalWrite(Trig, LOW);
  delayMicroseconds(2);
  digitalWrite(Trig, HIGH);
  delayMicroseconds(20);
  digitalWrite(Trig, LOW);
  float Fdistance = pulseIn(Echo, HIGH);
  Fdistance = Fdistance / 58;
  return (int)Fdistance;
}

int Stop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

int Forward() {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

int Back() {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

int Left() {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

int Right() {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void setup() {
  myservo.attach(3);
  Serial.begin(9600);
  bluetooth.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(A4, INPUT);
  pinMode(A5, OUTPUT);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  pinMode(10, INPUT);
  pinMode(4, INPUT);
  pinMode(2, INPUT);

  while (!Serial) {
    yield();
  }
  Serial.print(F("\nSmart Garden System\n\n"));
  dht.begin();
}

int Humid() {
  float y;
  sensors_event_t temp_event, humidity_event;
  dht.humidity().getEvent(&humidity_event);

  if (isnan(temp_event.temperature) || isnan(humidity_event.relative_humidity)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    bluetooth.println(F("Failed to read from DHT sensor!"));
  } else {
    humidity = humidity_event.relative_humidity;
    y = humidity;
  }
  return y;
}

int Temper() {
  float z;
  sensors_event_t temp_event, humidity_event;
  dht.temperature().getEvent(&temp_event);
  if (isnan(temp_event.temperature) || isnan(humidity_event.relative_humidity)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    bluetooth.println(F("Failed to read from DHT sensor!"));
  } else {
    temperatureF = (temp_event.temperature * 9.0 / 5.0) + 32.0;
    z = temperatureF;
  }
  return z;
}

int tooth() {
  temperatureF = Temper();
  humidity = Humid();
  if (temperatureF > 75) {
    bluetooth.print(F("DANGEROUOS HEAT WARNING! Stopping and backing up."));
  } else {
    bluetooth.print(F("Temperature:"));
    bluetooth.print(temperatureF);
    bluetooth.print(F(" *F, Humidity: "));
    bluetooth.print(humidity);
    bluetooth.println(F(" %"));
  }
}

void loop() {
  float a;
  a = Temper();
  tooth();
  while (a < 70) {
    a = Temper();
    tooth();
    myservo.write(90);
    delay(300);
    Forward();
    middleDistance = Distance_test();
    if (middleDistance <= 35) {
      Stop();
      a = Temper();
      tooth();
      myservo.write(0);
      delay(300);
      rightDistance = Distance_test();
      delay(300);
      myservo.write(180);
      delay(300);
      leftDistance = Distance_test();
      delay(300);
      if (rightDistance > leftDistance) {
        a = Temper();
        tooth();
        Right();
        delay(350);
      } else if (leftDistance > rightDistance) {
        a = Temper();
        tooth();
        Left();
        delay(350);
      }
    } else {
      Forward();
    }
  }
  Back();
  delay(200);
  Stop();
  delay(3000);
  a = Temper();
  tooth();
  Stop();
}
