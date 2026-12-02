#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include "ThingSpeak.h"
#include "DHT.h"

const char* ssid = "RED_INTERNET";  

unsigned long myChannelNumber = "CANAL_THINKSPEAK";            // Canal ID de ThingSpeak
const char* myWriteAPIKey     = "WRITE_API_KEY";  // API Key

#define BOT_TOKEN "TOKEN_DE_BOTFATHER"      // token botfather
#define CHAT_ID   "CLAVE_CHAT_ID"                       
// ------------------------------------------

#define DHTPIN 14
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

WiFiClient clientTS;               // para ThingSpeak (HTTP)
WiFiClientSecure clientTG;         // para Telegram (HTTPS)
UniversalTelegramBot bot(BOT_TOKEN, clientTG);

// Tiempos
unsigned long lastThingSpeak = 0;
const unsigned long thingSpeakDelay = 30000;    // 30 s

unsigned long lastBotCheck = 0;
const unsigned long botCheckDelay = 1000;       // revisa mensajes cada 1 s

bool autoTelegram = false;
unsigned long lastAuto = 0;
const unsigned long autoDelay = 300000;         // 5 minutos

// Última lectura válida
float t = NAN, h = NAN, hic = NAN;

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

bool leerSensor() {
  float nh = dht.readHumidity();
  float nt = dht.readTemperature();
  if (isnan(nh) || isnan(nt)) {
    Serial.println("Error leyendo el DHT11");
    return false;
  }
  h = nh;
  t = nt;
  hic = dht.computeHeatIndex(t, h, false);
  return true;
}

String textoLecturas() {
  if (!leerSensor()) {
    return "No pude leer el sensor DHT11, intenta de nuevo.";
  }
  String msg = "Lecturas del ESP32 (DHT11)\n\n";
  msg += "Temperatura: " + String(t, 1) + " °C\n";
  msg += "Humedad: " + String(h, 1) + " %\n";
  msg += "Indice de calor: " + String(hic, 1) + " °C";
  return msg;
}

void manejarMensajes(int numNuevos) {
  for (int i = 0; i < numNuevos; i++) {
    String chat_id = bot.messages[i].chat_id;
    String texto   = bot.messages[i].text;
    String nombre  = bot.messages[i].from_name;

    // Solo responde a tu chat
    if (chat_id != CHAT_ID) {
      bot.sendMessage(chat_id, "Usuario no autorizado.", "");
      continue;
    }

    Serial.println("Telegram -> " + texto);

    if (texto == "/start") {
      String ayuda = "Hola " + nombre + ", soy el bot del ESP32.\n\n";
      ayuda += "/lecturas - ver temperatura y humedad\n";
      ayuda += "/auto_on - recibir lecturas cada 5 minutos\n";
      ayuda += "/auto_off - apagar el envio automatico";
      bot.sendMessage(chat_id, ayuda, "");
    }
    else if (texto == "/lecturas") {
      bot.sendMessage(chat_id, textoLecturas(), "");
    }
    else if (texto == "/auto_on") {
      autoTelegram = true;
      lastAuto = millis();
      bot.sendMessage(chat_id, "Envio automatico activado (cada 5 minutos).", "");
    }
    else if (texto == "/auto_off") {
      autoTelegram = false;
      bot.sendMessage(chat_id, "Envio automatico desactivado.", "");
    }
    else {
      bot.sendMessage(chat_id, "No entiendo ese comando. Escribe /start", "");
    }
  }
}

void setup() {
  Serial.begin(9600);
  dht.begin();

  WiFi.mode(WIFI_STA);
  conectarWiFi();

  clientTG.setCACert(TELEGRAM_CERTIFICATE_ROOT);  // certificado de api.telegram.org
  ThingSpeak.begin(clientTS);

  bot.sendMessage(CHAT_ID, "ESP32 encendido y conectado. Escribe /start", "");
}

void loop() {
  conectarWiFi();

  // 1) Revisar mensajes de Telegram
  if (millis() - lastBotCheck > botCheckDelay) {
    int numNuevos = bot.getUpdates(bot.last_message_received + 1);
    while (numNuevos) {
      manejarMensajes(numNuevos);
      numNuevos = bot.getUpdates(bot.last_message_received + 1);
    }
    lastBotCheck = millis();
  }

  // 2) Enviar a ThingSpeak cada 30 s
  if (millis() - lastThingSpeak > thingSpeakDelay) {
    if (leerSensor()) {
      Serial.print("Temp: "); Serial.print(t);
      Serial.print(" °C  Hum: "); Serial.print(h);
      Serial.print(" %  IC: "); Serial.print(hic); Serial.println(" °C");

      ThingSpeak.setField(1, t);
      ThingSpeak.setField(2, h);
      ThingSpeak.setField(3, hic);
      int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
      if (x == 200) Serial.println("ThingSpeak actualizado.");
      else Serial.println("Error ThingSpeak, codigo HTTP: " + String(x));
    }
    lastThingSpeak = millis();
  }

  // 3) Envío automático por Telegram
  if (autoTelegram && millis() - lastAuto > autoDelay) {
    bot.sendMessage(CHAT_ID, textoLecturas(), "");
    lastAuto = millis();
  }
}