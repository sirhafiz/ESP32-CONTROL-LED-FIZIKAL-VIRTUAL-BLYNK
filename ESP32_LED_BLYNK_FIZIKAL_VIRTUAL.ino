#define BLYNK_TEMPLATE_ID "TMPL69uxsFREi" // Ganti dengan Template ID 
#define BLYNK_TEMPLATE_NAME "esp32led"    // Ganti dengan Template NAME 
#define BLYNK_AUTH_TOKEN "Pg-otJBzZyF7fM5JCuaUQ3hyd2BqL3xL" // Paste Auth Token dari Blynk

#include <WiFi.h>  //panggil library wifi 
#include <BlynkSimpleEsp32.h>    //panggil library blynk 

#define LED_PIN 27         // set Pin LED 27

char ssid[] = "HafizTM 2.4GHz";      // Nama WiFi 
char pass[] = "h@f1z5335";        // Password WiFi

// Variable global untuk simpan status LED (supaya sync dua hala fizikal dan virtual)
bool ledState = false;     // Mula OFF

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);  //mulai LED off 

  //credential ke blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Connecting to Blynk...");
}

void loop() {
  Blynk.run();  // Wajib untuk Blynk sync
 }

// Fungsi ni dipanggil auto bila kau tekan button/switch di Blynk (Virtual Pin V0)
BLYNK_WRITE(V0) {
  // ledState = param.asInt();   // 0 = OFF, 1 = ON (dari Blynk button/switch)
  ledState = param.asInt();      // Lebih selamat guna asInt()

  // Kawal LED fizikal ikut arahan dari Blynk
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);

  // Debug Serial Monitor
  Serial.print("LED dari Blynk: ");
  Serial.println(ledState ? "ON" : "OFF");

  // Sync balik status ke widget LED di dashboard (kalau guna widget LED)
  Blynk.virtualWrite(V0, ledState ? 255 : 0);
}