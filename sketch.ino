#define BLYNK_TEMPLATE_ID   "TMPL63WfNvIv5"
#define BLYNK_TEMPLATE_NAME "UAS Raihan Jauhar Ibrahim Deteksi Gas"
#define BLYNK_AUTH_TOKEN    "3jdjUFXbftnCNm1pXafVEoehFVMpXPxi"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Wokwi-GUEST"; 
char pass[] = "";

const int pinSensorGas = 34; 
const int pinBuzzer = 25;    

void periksaGas() {
  int nilaiGas = digitalRead(pinSensorGas);

  // Jika nilaiGas == LOW artinya sensor mendeteksi asap/gas tebal
  if (nilaiGas == LOW) {
    digitalWrite(pinBuzzer, HIGH); // Buzzer Bunyi
    Blynk.virtualWrite(V0, 1);     // Kirim status Bahaya (1) ke Blynk
  } else {
    digitalWrite(pinBuzzer, LOW);  // Buzzer Mati
    Blynk.virtualWrite(V0, 0);     // Kirim status Aman (0) ke Blynk
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(pinSensorGas, INPUT);
  pinMode(pinBuzzer, OUTPUT);
  
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();
  periksaGas();
  delay(500); 
}
