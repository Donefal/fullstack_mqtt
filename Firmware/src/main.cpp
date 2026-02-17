#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#define red D5
#define green D6

// Wifi Settings
const char* ssid = "realme 8i";
const char* password = "avinavin";

// MQTT Broker Settings
const char *mqtt_broker = "broker.emqx.io";  
const char *mqtt_topic = "avinavin/test";     
const char *mqtt_username = "emqx";  
const char *mqtt_password = "public";  
const int mqtt_port = 1883;  

// Connection innit
WiFiClient espClient;
PubSubClient mqtt_client(espClient);

// Global Variable
bool ledState = false;

// Function Declaration
void connectToWifi();
void connectToMqttBroker();
void mqttCallback(char *topic, byte *payload, unsigned int length);

// -------------- Main  ----------------
void setup() {
  Serial.begin(115200);
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);

  connectToWifi();
  mqtt_client.setServer(mqtt_broker, mqtt_port);
  mqtt_client.setCallback(mqttCallback);
  connectToMqttBroker();
}

void loop() {
  if (!mqtt_client.connected()) {
    connectToMqttBroker();
  }

  mqtt_client.loop();
}
// -------------- End of Main  ----------------

// Function Definition
void connectToWifi() {
  WiFi.begin(ssid, password);

  Serial.print("\nConnecting to WiFi");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to the Wifi Network");
}

void connectToMqttBroker() {
  while(!mqtt_client.connected()) {
    String client_id = "esp8266-client" + String(WiFi.macAddress());
    Serial.printf("Connecting to MQTT Broker as %s...\n", client_id.c_str());

    if(mqtt_client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Connected to MQTT Broker");
      mqtt_client.subscribe(mqtt_topic);
      mqtt_client.publish(mqtt_topic, "Hi, this is ESP8266");
    } else {
      Serial.print("Failed to connect to MQTT broker, rc=");
      Serial.print(mqtt_client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void mqttCallback(char *topic, byte *payload, unsigned int length) {
  Serial.print("Message received on topic: ");
  Serial.println(topic);
  Serial.print("Message: ");

  String message;
  for(unsigned int i = 0; i < length; i++) {
    message += (char) payload[i];
  }

  JsonDocument data;
  deserializeJson(data, message.c_str());
  serializeJson(data, Serial);
  
  if(data["redOn"]) {
    digitalWrite(red, HIGH);
  } else {
    digitalWrite(red, LOW);
  }

  if(data["greenOn"]) {
    digitalWrite(green, HIGH);
  } else {
    digitalWrite(green, LOW);
  }

  Serial.println();
  Serial.println("------------------");
}

