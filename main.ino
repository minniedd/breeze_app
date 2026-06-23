#include <DHT.h>
#include <ESP8266WiFi.h>
#include <FirebaseESP8266.h>
#include <addons/TokenHelper.h>
#include <addons/RTDBHelper.h>

// secret environment configuration
#include "config.h" 

#define DHTPIN 5
#define DHTTYPE DHT11 

DHT dht(DHTPIN, DHTTYPE);
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;
WiFiClient  client;

unsigned long previousMillis = 0;
const long interval = 2000; // reading every 2 seconds

void setup() {
  Serial.begin(115200);
  delay(500);
  
  WiFi.mode(WIFI_STA);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
    while (WiFi.status() != WL_CONNECTED)
      {
        Serial.print(".");
        delay(300);
      }
  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println();

  Serial.printf("Firebase Client v%s\n\n", FIREBASE_CLIENT_VERSION);

  // assigning api key
  config.api_key = API_KEY;

  // assigning credidentals
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  // rtdb 
  config.database_url = DATABASE_URL;

  // callback function
  config.token_status_callback = tokenStatusCallback;


  Firebase.begin(&config, &auth);

  Firebase.reconnectWiFi(true);

  Firebase.setDoubleDigits(5);
  
  dht.begin();
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Error");
      return;
    }

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.print("%  Temperature: ");
    Serial.print(temperature);
    Serial.println("°C");

    // sending humidity to firebase
    if (Firebase.setFloat(fbdo, "/humi", humidity)) {
      Serial.println("humidity sent to firebase successfully");
    } else {
      Serial.println("failed to send humidity: " + fbdo.errorReason());
    }

    // sending temp to firebase
    if (Firebase.setFloat(fbdo, "/temp", temperature)) {
      Serial.println("temperature sent to firebase successfully");
    } else {
      Serial.println("failed to send temperature: " + fbdo.errorReason());
    }
  }
}
