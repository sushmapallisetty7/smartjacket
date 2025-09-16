#include <SPI.h>
#include <LoRa.h>
#include <TinyGPS.h>
#include <SoftwareSerial.h>
#include <LiquidCrystal.h>
LiquidCrystal lcd(A2, A3, A4, 5, 6, 7);
#include <TinyGPS.h>
#include <DHT.h>

String uno = "";

#include <PulseSensorPlayground.h>

#include <OneWire.h>
#include <DallasTemperature.h>
#define ONE_WIRE_BUS 4
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

#define DHTPIN 3
#define DHTTYPE DHT11  // DHT sensor type     
DHT dht(DHTPIN, DHTTYPE);


int switch1 = A5;


const int PulseWire = A0;           // The analog input pin where the pulse sensor is connected.
const int LED = LED_BUILTIN;        // The LED pin to blink when a pulse is detected.
int Threshold = 550;                // Threshold for detecting a heartbeat.
PulseSensorPlayground pulseSensor;  // Create a PulseSensor object.
int myBPM;                          // Variable to hold the beats per minute.

float tempC;
float gpslat, gpslon;
TinyGPS gps;
SoftwareSerial sgps(8, 9);  // rx tx
String glat;
String glon;
int set = 10;  // sos

void setup() {
  sensors.begin();
  Serial.begin(9600);
  dht.begin();  // Start the DHT sensor

  while (!Serial)
    ;

  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1)
      ;
  }
  Serial.println("LoRa sender Started");

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Smart jacket");
  lcd.setCursor(0, 1);
  lcd.print(" - TX");
  delay(2000);

  pinMode(LED, OUTPUT);  // Set the LED pin as an output.

  pulseSensor.analogInput(PulseWire);   // Set the pulse sensor input pin.
  pulseSensor.blinkOnPulse(LED);        // Blink the LED on every pulse.
  pulseSensor.setThreshold(Threshold);  // Set the threshold for detecting a pulse.

  if (pulseSensor.begin()) {  // Initialize the PulseSensor.
    // PulseSensor object created successfully.
  }

  pinMode(switch1, INPUT_PULLUP);  // Use internal pull-up resistor
}


void loop() {
  if (pulseSensor.sawStartOfBeat()) {         // Check if a pulse is detected.
    myBPM = pulseSensor.getBeatsPerMinute();  // Get the beats per minute (BPM).
  }

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  float t = dht.readTemperature();  // Read temperature
  float h = dht.readHumidity();        // Read humidity

  int switchvalue = digitalRead(switch1);
  bool newData = false;
  smartDelay(5000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("BPM: ");
  lcd.print(myBPM);
  delay(1000);


  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(t);
  lcd.setCursor(0, 1);
  lcd.print("Hum: ");
  lcd.print(h);
  delay(1000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Switch: ");
  lcd.print(switchvalue);
  delay(1000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("TempC: ");
  lcd.print(tempC);
  delay(1000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Lat: ");
  lcd.print(glat);
  lcd.setCursor(0, 1);
  lcd.print("Lon: ");
  lcd.print(glon);
  delay(1000);

  uno = String("a") + String(myBPM) + String("b") + String(t) + String("c") + String(h) + String("d") + String(switchvalue) + String("e") + String(tempC) + String("f") + String(glat) + String("g") + String(glon) + String("h");
  Serial.println(uno);
  delay(1000);
  loratx();
}

void loratx() {
  unsigned long start = millis();
  do {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("data sending...");
    delay(100);
    LoRa.beginPacket();
    LoRa.print(uno);
    Serial.println(uno);
    LoRa.endPacket();
  } while (millis() - start < 2000);
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("data sent.....");
  // Serial.println("data");
  delay(2000);
}


static void smartDelay(unsigned long ms) {
  unsigned long start = millis();

  do {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("TRACKING GPS ");
    lcd.setCursor(0, 1);
    lcd.print("location....");
    delay(50);
    while (Serial.available()) {
      int c = Serial.read();
      if (gps.encode(c)) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Reading GPS ");
        lcd.setCursor(0, 1);
        lcd.print("location....");
        delay(50);
        float gpslat, gpslon;
        gps.f_get_position(&gpslat, &gpslon);
        glon = String(gpslon, 6);
        glat = String(gpslat, 6);
      }
    }
  } while (millis() - start < ms);
}
