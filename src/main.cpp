#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

const char* ssid = "Andy";
const char* password = "agvbe26.";

const char* mqtt_server = "b4185255.ala.us-east-1.emqxsl.com";
const int mqtt_port = 8883;

const char* mqtt_user = "andy-vallejos";
const char* mqtt_pass = "agvbe26.";

const int LED_PIN = 21;

#define ONE_WIRE_BUS 23

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

WiFiClientSecure secureClient;
PubSubClient client(secureClient);

unsigned long lastMsg = 0;

void callback(char* topic, byte* payload, unsigned int length) {

  String msg = "";

  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  Serial.print("Mensaje recibido: ");
  Serial.println(msg);

  if (msg == "1") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED ENCENDIDO");
  }

  if (msg == "0") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED APAGADO");
  }
}

void reconnect() {

  while (!client.connected()) {

    Serial.print("Conectando MQTT...");

    if (client.connect("esp32Client", mqtt_user, mqtt_pass)) {

      Serial.println(" OK");

      client.subscribe("led/control");

    } else {

      Serial.print(" Error: ");
      Serial.print(client.state());
      Serial.println(" - Reintentando en 2 segundos");

      delay(2000);
    }
  }
}

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando ESP32...");

  pinMode(LED_PIN, OUTPUT);

  // Inicializar sensor
  sensors.begin();

  Serial.println("DS18B20 iniciado");

  // Conexión WiFi
  WiFi.begin(ssid, password);

  Serial.print("Conectando WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi conectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  secureClient.setInsecure();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {

  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  if (millis() - lastMsg > 5000) {

    lastMsg = millis();

    sensors.requestTemperatures();

    float temperatura = sensors.getTempCByIndex(0);

    if (temperatura == DEVICE_DISCONNECTED_C) {

      Serial.println("ERROR: DS18B20 no detectado");

      return;
    }

    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.println(" °C");

    char tempStr[16];
    dtostrf(temperatura, 1, 2, tempStr);

    if (client.publish("sensor/temperatura", tempStr)) {
      Serial.print("Temperatura enviada por MQTT: ");
      Serial.println(tempStr);
    } else {
      Serial.println("Error enviando temperatura por MQTT");
    }
  }
}