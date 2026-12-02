#include <WiFi.h>
#include "ThingSpeak.h"
#include "DHT.h"

const char* ssid = "RED_DE_INTERNET";   

unsigned long myChannelNumber = "CANAL_THINKSPEAK";          // Canal ID de ThingSpeak
const char* myWriteAPIKey     = "WRITE_API_KEY"; // API Key

#define DHTPIN 14
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

WiFiClient client;

unsigned long lastTime = 0;
unsigned long timerDelay = 30000;

void conectarWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.print("Conectando a WiFi");
  WiFi.begin(ssid);   // red sin clave
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConectado. IP: " + WiFi.localIP().toString());
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  WiFi.mode(WIFI_STA);
  conectarWiFi();
  ThingSpeak.begin(client);
}

void loop() {
  if ((millis() - lastTime) > timerDelay || lastTime == 0) {
    conectarWiFi();

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t)) {
      Serial.println("Error leyendo el DHT11, reintento en 2 s");
      delay(2000);
      return;
    }

    float hic = dht.computeHeatIndex(t, h, false);

    Serial.print("Temperatura: "); Serial.print(t);   Serial.print(" °C  ");
    Serial.print("Humedad: ");     Serial.print(h);   Serial.print(" %  ");
    Serial.print("Indice calor: ");Serial.print(hic); Serial.println(" °C");

    ThingSpeak.setField(1, t);
    ThingSpeak.setField(2, h);
    ThingSpeak.setField(3, hic);

    int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
    if (x == 200) {
      Serial.println("Canal actualizado correctamente en ThingSpeak.");
    } else {
      Serial.println("Problema al actualizar el canal. Codigo HTTP: " + String(x));
    }

    lastTime = millis();
  }
}