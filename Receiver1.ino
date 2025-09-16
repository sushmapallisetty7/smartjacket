// RX
#include <SPI.h>
#include <LoRa.h>
#include <SoftwareSerial.h>

#include <LiquidCrystal.h>
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

String inString = "";  // string to hold input
String data = "";

String msg;
float lat = 0.0;  // ✅ Fixed: Declared globally
float lon = 0.0;  // ✅ Fixed: Declared globally

const int Buzzer = 8;

void setup() {
  Serial.begin(9600);
  while (!Serial)

    ;

  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1)
      ;
  }
  Serial.println("LoRa Receiver Started");
  pinMode(Buzzer, OUTPUT);
  digitalWrite(Buzzer, LOW);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart Jacket  ");
  lcd.setCursor(0, 1);
  lcd.print(" - RX");
  delay(2000);
}

void loop() {
  unsigned long start = millis();
  do {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("waiting for data...");
    delay(100);
    // try to parse packet
    int packetSize = LoRa.parsePacket();
    if (packetSize) {
      // read packet
      while (LoRa.available()) {
        inString = LoRa.readString();
        // inString += (char)inChar;
        data = inString;
      }
      inString = "";
      LoRa.packetRssi();
    }
  } while (millis() - start < 2000);

  if (data.indexOf('a') != -1 && data.length() > 1) {
    Serial.println(data);
    // Serial.println("data");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("data received");
    delay(1000);

    int indexA = data.indexOf("a") + 1;
    int indexB = data.indexOf("b") + 1;
    int indexC = data.indexOf("c") + 1;
    int indexD = data.indexOf("d") + 1;
    int indexE = data.indexOf("e") + 1;
    int indexF = data.indexOf("f") + 1;
    int indexG = data.indexOf("g") + 1;
    int indexH = data.indexOf("h") + 1;

    String valueA = data.substring(indexA, indexB - 1);
    String valueB = data.substring(indexB, indexC - 1);
    String valueC = data.substring(indexC, indexD - 1);
    String valueD = data.substring(indexD, indexE - 1);
    String valueE = data.substring(indexE, indexF - 1);
    String valueF = data.substring(indexF, indexG - 1);
    String valueG = data.substring(indexG, indexH - 1);
    String valueH = data.substring(indexH);  // Assuming it goes to the end of the string

    Serial.println("Value a: " + valueA);
    Serial.println("Value b: " + valueB);
    Serial.println("Value c: " + valueC);
    Serial.println("Value d: " + valueD);
    Serial.println("Value e: " + valueE);
    Serial.println("Value f: " + valueF);
    Serial.println("Value g: " + valueG);
    Serial.println("Value h: " + valueH);

    int myBPM = valueA.toInt();
    float temp = valueB.toFloat();
    float hum = valueC.toFloat();
    int swi = valueD.toInt();
    float tempC = valueE.toInt();
    float lat = valueF.toFloat();
    float lon = valueG.toFloat();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("MyBPM:");
    lcd.print(myBPM);
    delay(1000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temp:");
    lcd.print(temp);
    lcd.setCursor(0, 1);
    lcd.print("Hum:");
    lcd.print(hum);
    delay(1000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Switch Value: ");
    lcd.print(swi);
    delay(1000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("TempC: ");
    lcd.print(tempC);
    delay(1000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Lat: ");
    lcd.print(lat);
    lcd.setCursor(0, 1);
    lcd.print("Lon: ");
    lcd.print(lon);

    if (swi == 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      digitalWrite(Buzzer, HIGH);
      delay(500);
      digitalWrite(Buzzer, LOW);
      lcd.print("Emergency Alert..!");
      msg = "NEED HELP...!";
      SendMessage();
      delay(2000);
    } else if (temp >= 32) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Temperature");
      lcd.setCursor(0, 1);
      lcd.print("Increases");
      digitalWrite(Buzzer, HIGH);
      delay(500);
      digitalWrite(Buzzer, LOW);
      msg = "Temperature Increases...!";
      SendMessage();
      delay(2000);
    } else if (tempC >= 32) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("High");
      lcd.setCursor(0, 1);
      lcd.print("Temperature");
      digitalWrite(Buzzer, HIGH);
      delay(500);
      digitalWrite(Buzzer, LOW);
      msg = "Abnormal Temperature...!";
      SendMessage();
      delay(2000);
    } else if (myBPM >= 100) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Abnormal ");
      lcd.setCursor(0, 1);
      lcd.print("Heart Rate");
      digitalWrite(Buzzer, HIGH);
      delay(500);
      digitalWrite(Buzzer, LOW);
      msg = "Abnormal Heart Rate!";
      SendMessage();
      delay(2000);
    }
  }
  data = "";
}

void SendMessage() {
  Serial.println("AT");  //test check communication with gsm module
  delay(500);
  Serial.println("ATE0");  //ATE0: Switch echo off. ATE1: Switch echo on.
  delay(500);
  Serial.println("AT+CMGF=1");  //set sms text mode
  delay(500);
  Serial.println("AT+CMGS=\"+918309548580\"\r");  //send specfic number
  delay(500);
  Serial.println("LOCATION");
  // Convert flat and flon to 6-digit precision strings
  String flatStr = String(lat, 6);
  String flonStr = String(lon, 6);

  Serial.println(msg);
  Serial.println("This is location click to direction");
  Serial.println("http://www.google.com/maps/place/" + flatStr + "," + flonStr);  //link

  delay(500);
  Serial.write(26);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Message sent..");
  //Serial.println("Message sent..");
  delay(1000);
}
//RX
