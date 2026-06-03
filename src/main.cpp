#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

const char* ssid = "Andy";
const char* password = "agvbe26.";

const char* mqtt_server = "b4185255.ala.us-east-1.emqxsl.com";
const int mqtt_port = 8883;

const char* mqtt_user = "andy-vallejos";
const char* mqtt_pass = "agvbe26.";

const int LED_PIN = 21;

WiFiClientSecure secureClient;
PubSubClient client(secureClient);

void callback(char* topic, byte* payload, unsigned int length) {

  String msg = "";
  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  Serial.println(msg);

  if (msg == "1") digitalWrite(LED_PIN, HIGH);
  if (msg == "0") digitalWrite(LED_PIN, LOW);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando MQTT...");

    if (client.connect("esp32Client", mqtt_user, mqtt_pass)) {
      Serial.println("OK");

      client.subscribe("led/control");
    } else {
      Serial.print("fail ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  secureClient.setInsecure();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }

  client.loop();
}