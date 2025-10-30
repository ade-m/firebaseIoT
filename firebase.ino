/*
  ---------------------------------
  IMPORTANT: CONFIGURATION REQUIRED
  ---------------------------------
  
  Before running this code, make sure to check the "secrets.h" file
  for important configuration details such as WiFi credentials and 
  Firebase settings.

  The "secrets.h" file should include:
  - Your WiFi SSID and Password
  - Your Firebase Realtime Database URL
  - (OPTIONAL) Firebase Authentication Token

  Ensure that "secrets.h" is properly configured and includes the correct
  information for your project. Failure to do so may result in connection
  errors or incorrect behavior of your application.
*/

#include "secrets.h"
#include <Firebase.h>
#include "DHT.h"


#define ledR 21
#define ledG 23
#define ledY 22

#define DHTPIN 14       // Pin D14 pada ESP32
#define DHTTYPE DHT11   // Tipe sensor

/* Use the following instance for Test Mode (No Authentication) */
DHT dht(DHTPIN, DHTTYPE);
Firebase fb(REFERENCE_URL);

/* Use the following instance for Locked Mode (With Authentication) */
// Firebase fb(REFERENCE_URL, AUTH_TOKEN);

void setup() {
    Serial.begin(115200);
    
    // Board-specific initialization
    #if !defined(ARDUINO_UNOWIFIR4)
        WiFi.mode(WIFI_STA);
    #else
        pinMode(LED_BUILTIN, OUTPUT);
        digitalWrite(LED_BUILTIN, LOW);
    #endif
    
    WiFi.disconnect();
    delay(1000);

    /* Connect to WiFi */
    Serial.println();
    Serial.println();
    Serial.print("Connecting to: ");
    Serial.println(WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        Serial.print("-");
        delay(500);
    }

    Serial.println();
    Serial.println("WiFi Connected");
    Serial.println();

    // Turn on built-in LED for UNO R4 WiFi
    #if defined(ARDUINO_UNOWIFIR4)
        digitalWrite(LED_BUILTIN, HIGH);
    #endif

    /* ===== SETTING DATA IN FIREBASE ===== */
    
    Serial.println("Setting data in Firebase...");
    
    /*
      Set String, Int, Float, or Bool in Firebase
      
      Parameters:
        - path: The path in Firebase where the data will be stored
        - data: The value to set (String, Int, Float, or Bool)

      Returns:
        - HTTP response code as an integer
          - 200: Success
          - 400: Bad Request
          - 401: Unauthorized
          - 403: Forbidden
          - 404: Not Found
          - Other codes indicate various errors
    */
    
   
    dht.begin();  // ← Tambahkan ini

    pinMode(ledR, OUTPUT);
    digitalWrite(ledR, LOW);
    pinMode(ledG, OUTPUT);
    digitalWrite(ledG, LOW);
    pinMode(ledY, OUTPUT);
    digitalWrite(ledY, LOW);
}

void loop() {
    bool retrievedBool;
    int responseCode;
    responseCode = fb.getBool("lalulintas/merah", retrievedBool);
    Serial.print("Get Bool - Response Code: ");
    Serial.println(responseCode);
    Serial.print("Retrieved Bool: ");
    Serial.println(retrievedBool);
    if(retrievedBool){
      digitalWrite(ledR, HIGH);
    }else{
      digitalWrite(ledR, LOW);
    }
    
    responseCode = fb.getBool("lalulintas/hijau", retrievedBool);
    Serial.print("Get Bool - Response Code: ");
    Serial.println(responseCode);
    Serial.print("Retrieved Bool: ");
    Serial.println(retrievedBool);
    if(retrievedBool){
      digitalWrite(ledG, HIGH);
    }else{
      digitalWrite(ledG, LOW);
    }

    responseCode = fb.getBool("lalulintas/kuning", retrievedBool);
    Serial.print("Get Bool - Response Code: ");
    Serial.println(responseCode);
    Serial.print("Retrieved Bool: ");
    Serial.println(retrievedBool);
    if(retrievedBool){
      digitalWrite(ledY, HIGH);
    }else{
      digitalWrite(ledY, LOW);
    }

     // Baca suhu dan kelembapan
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Cek apakah pembacaan berhasil
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Gagal membaca dari sensor DHT11!");
    return;
  }
  // Tampilkan hasil
  Serial.print("Kelembapan: ");
  Serial.print(humidity);
  Serial.print(" %\t");
  Serial.print("Suhu: ");
  Serial.print(temperature);
  Serial.println(" °C");

    responseCode = fb.setFloat("lalulintas/suhu", temperature);
    Serial.print("Set Float - Response Code: ");
    Serial.println(responseCode);

    responseCode = fb.setFloat("lalulintas/kelembapan", humidity);
    Serial.print("Set Float - Response Code: ");
    Serial.println(responseCode);

}