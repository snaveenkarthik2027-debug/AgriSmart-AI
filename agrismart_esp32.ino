#include <WiFi.h>
#include <Adafruit_MQTT.h>
#include <Adafruit_MQTT_Client.h>
#include "DHT.h"

// --- WI-FI SETTINGS ---
#define WLAN_SSID       "YOUR_WIFI_SSID"       // Your 2.4GHz hotspot name
#define WLAN_PASS       "YOUR_WIFI_PASSWORD"   // Your hotspot password

// --- ADAFRUIT IO SETTINGS ---
#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883
#define AIO_USERNAME    "YOUR_ADAFRUIT_USERNAME"
#define AIO_KEY         "YOUR_ADAFRUIT_AIO_KEY"

// --- HARDWARE PINS ---
#define DHTPIN 4
#define DHTTYPE DHT11
const int soilPin = 34;
const int relayPin = 26;

// --- SENSOR OBJECT & MQTT CLIENT SETUP ---
DHT dht(DHTPIN, DHTTYPE);
WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

// --- FEEDS SETUP ---
Adafruit_MQTT_Publish soilFeed = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/soil");
Adafruit_MQTT_Publish tempFeed = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/temp");
Adafruit_MQTT_Publish humFeed  = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/humidity");

// --- MQTT RECONNECT FUNCTION ---
void MQTT_connect() {
  int8_t ret;
  if (mqtt.connected()) {
    return;
  }

  Serial.print("Connecting to Adafruit IO MQTT... ");
  uint8_t retries = 3;
  while ((ret = mqtt.connect()) != 0) {
    Serial.println(mqtt.connectErrorString(ret));
    Serial.println("Retrying connection in 5 seconds...");
    mqtt.disconnect();
    delay(5000);
    retries--;
    if (retries == 0) {
      Serial.println("Failed to connect to MQTT!");
      return;
    }
  }
  Serial.println("MQTT Connected!");
}

void setup() {
  Serial.begin(115200);
  delay(10);

  // Pin modes
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); // Initial standby state

  dht.begin();

  // Connect to Wi-Fi
  Serial.println();
  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(WLAN_SSID);
  WiFi.begin(WLAN_SSID, WLAN_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Ensure MQTT connection is active
  MQTT_connect();

  // Read sensors
  int soilValue = analogRead(soilPin);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Validate DHT readings
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    temperature = 0.0;
    humidity = 0.0;
  }

  // --- EDGE DECISION LOGIC ---
  // Threshold: > 2500 indicates dry soil (pump ON)
  if (soilValue > 2500) {
    digitalWrite(relayPin, HIGH); // Relay ON
    Serial.println(">> [ALERT] CRITICAL LOW MOISTURE -> PUMP ACTIVATED!");
  } else {
    digitalWrite(relayPin, LOW);  // Relay OFF (STANDBY)
    Serial.println(">> [STATUS] MOISTURE OPTIMAL -> PUMP STANDBY");
  }

  // Serial monitor debug output
  Serial.print("Soil ADC: ");
  Serial.print(soilValue);
  Serial.print(" | Temp: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // Publish telemetry to Adafruit IO
  Serial.print("Publishing to Adafruit IO... ");
  if (!soilFeed.publish((int32_t)soilValue)) {
    Serial.print("Soil Failed! ");
  }
  if (!tempFeed.publish(temperature)) {
    Serial.print("Temp Failed! ");
  }
  if (!humFeed.publish(humidity)) {
    Serial.print("Humidity Failed! ");
  }
  Serial.println("Sent Successfully!");

  // 7-second delay to prevent Adafruit IO free tier rate throttling (Max 30 pts/min)
  delay(7000);
}