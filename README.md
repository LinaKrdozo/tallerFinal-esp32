# Taller ESP32 – Arquitectura de Computadores

Proyectos con la placa **ESP32 DOIT DEVKIT V1** y el sensor **DHT11** para medir temperatura y humedad. Los datos se envían a la plataforma **ThingSpeak**, donde se guardan y se ven en gráficas, y al celular por medio de un **bot de Telegram**.

**Autora:** Lina Margarita Cardozo Rosas
**Universidad Libre – Seccional Pereira**
**Materia:** Arquitectura de Computadores

---

## Contenido del repositorio

| Carpeta | Proyecto | Qué hace |
|---|---|---|
| `taller_final_thinkSpeak` | 1. ThingSpeak | Envía temperatura, humedad e índice de calor a un canal de ThingSpeak cada 30 s |
| `proyecto_finalTelegram` | 2. Telegram + ThingSpeak | Bot de Telegram que responde con las lecturas, y sigue enviando datos a ThingSpeak |
| `TALLER_PRACTICA_MICROCONTROLADOR_ESP32.pdf` | Informe final | Informe del taller con el código, las capturas de pantalla, los resultados y las conclusiones |

> Cada proyecto de código es una carpeta con un archivo `.ino` del mismo nombre, como pide el Arduino IDE.

---

## Materiales

| Elemento | Para qué sirve |
|---|---|
| ESP32 DOIT DEVKIT V1 | Microcontrolador con WiFi y Bluetooth |
| Sensor DHT11 (módulo de 3 pines) | Mide temperatura y humedad |
| Cables dupont | Conectan el sensor con la placa |
| Cable micro USB | Alimenta la placa y permite subir el código |
| Arduino IDE 2.x | Escribir, compilar y subir los programas |

## Conexión

| Pin del DHT11 | Pin del ESP32 |
|---|---|
| S (datos) | GPIO 14 (D14) |
| + (alimentación) | 3V3 |
| − (tierra) | GND |

El módulo DHT11 ya trae la resistencia pull-up, así que no hace falta agregar una.

---

## Librerías

Se instalan en Arduino IDE desde **Sketch → Include Library → Manage Libraries**:

| Librería | Autor | Se usa en |
|---|---|---|
| DHT sensor library | Adafruit | Ambos proyectos |
| Adafruit Unified Sensor | Adafruit | Ambos proyectos |
| ThingSpeak | MathWorks | Ambos proyectos |
| UniversalTelegramBot | Brian Lough | Telegram |
| ArduinoJson | Benoit Blanchon | Telegram |

`WiFi.h` y `WiFiClientSecure.h` vienen incluidas con el paquete de placas **esp32** de Espressif (se instala desde el Boards Manager).

---

## Cómo usar los proyectos

1. Abre el `.ino` del proyecto en Arduino IDE.
2. Cambia los datos del inicio del código por los tuyos:

   ```cpp
   const char* ssid     = "NOMBRE_DE_TU_WIFI";   // red de 2.4 GHz
   const char* password = "CLAVE_DE_TU_WIFI";

   unsigned long myChannelNumber = 0000000;       // Channel ID de ThingSpeak
   const char* myWriteAPIKey     = "TU_WRITE_API_KEY";

   // Solo en el proyecto de Telegram:
   #define BOT_TOKEN "TU_TOKEN_DE_BOTFATHER"
   #define CHAT_ID   "TU_CHAT_ID"
   ```

   Si la red no tiene clave, borra la línea de `password` y usa `WiFi.begin(ssid);`.

3. Selecciona la placa **DOIT ESP32 DEVKIT V1** y el puerto USB.
4. Dale **Upload**. Si se queda en "Connecting…", mantén presionado el botón **BOOT**.
5. Abre el **Monitor Serie** a **9600 baudios** y presiona **EN** para reiniciar la placa.

---

## Detalle de cada proyecto

### 1. ThingSpeak

1. Crea una cuenta en [thingspeak.mathworks.com](https://thingspeak.mathworks.com).
2. Crea un canal con 3 campos: **Field 1** Temperatura, **Field 2** Humedad, **Field 3** Índice de calor.
3. Copia el **Channel ID** y la **Write API Key** (pestaña *API Keys*) en el código.

El ESP32 envía los datos cada **30 s** con `ThingSpeak.writeFields()`. La cuenta gratuita no permite enviar más seguido que cada 15 s. Si el envío sale bien, el Monitor Serie muestra *"Canal actualizado correctamente en ThingSpeak"*.

### 2. Bot de Telegram + ThingSpeak

1. En Telegram, habla con **@BotFather**, escribe `/newbot` y sigue los pasos. Copia el **token** que te entrega.
2. Habla con **@userinfobot** para obtener tu **Chat ID**.
3. Abre el chat de tu bot y toca **Iniciar**.
4. Pon el token y el Chat ID en el código y súbelo.

Comandos del bot:

| Comando | Qué hace |
|---|---|
| `/start` | Muestra el menú de ayuda |
| `/lecturas` | Envía la temperatura, la humedad y el índice de calor actuales |
| `/auto_on` | Envía las lecturas automáticamente cada 5 minutos |
| `/auto_off` | Apaga el envío automático |

El bot solo responde al Chat ID configurado; a cualquier otra persona le contesta *"Usuario no autorizado"*.

---

## Informe final

El archivo `TALLER_PRACTICA_MICROCONTROLADOR_ESP32.pdf` es el informe completo del taller. Incluye:

- Objetivo, materiales, conexión del sensor y librerías usadas.
- Las cuatro partes del taller: lectura del DHT11 en el Monitor Serie, servidor web, ThingSpeak y Telegram.
- El código de cada parte, explicado línea por línea en tablas.
- Capturas de pantalla de los resultados (Figuras 1 a 10).
- Una comparación entre código síncrono y asíncrono.
- Conclusiones.

---

## Problemas comunes

| Problema | Solución |
|---|---|
| Se queda en "Connecting to WiFi.." | El ESP32 solo funciona con redes de **2.4 GHz**. Revisa el nombre y la clave, o usa el hotspot del celular |
| "Failed to read from DHT sensor!" | Revisa los cables y que el código diga `DHT11` y pin `14` |
| Error de ThingSpeak (código distinto de 200) | Revisa el Channel ID y la Write API Key. Algunas redes públicas bloquean la salida a internet |
| El bot no responde | Revisa el token y el Chat ID, y que hayas tocado **Iniciar** en el chat del bot |
| Símbolos raros en el Monitor Serie | Pon la velocidad en **9600 baudios** |

---

## Seguridad

No subas a GitHub tu clave del WiFi, tu Write API Key ni el token del bot. En este repositorio esos datos están reemplazados por textos de ejemplo. Si una clave se publica por error, cámbiala: en ThingSpeak con **Generate New Write API Key** y en BotFather con `/revoke`.
