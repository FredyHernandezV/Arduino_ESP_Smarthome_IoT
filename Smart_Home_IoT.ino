// ---------------- CONFIG BLYNK -------------------
#define BLYNK_TEMPLATE_ID   "TMPL2vcGet9Vr"
#define BLYNK_TEMPLATE_NAME "Proyecto entrega"
#define BLYNK_AUTH_TOKEN    "yv8peQq3OcasdKIuTWxTsmtJChmFnpjB"
#define PIR_PIN 26

// ---------------- LIBRERÍAS -------------------
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <BlynkSimpleEsp32.h>
#include <ArduinoJson.h>
#include <TimeLib.h>

// ---------------- CONFIG SUPABASE -------------------
const char* SUPABASE_URL = "https://vswfuhlwqyyuqfeadeaj.supabase.co";
const char* SUPABASE_KEY = "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJpc3MiOiJzdXBhYmFzZSIsInJlZiI6InZzd2Z1aGx3cXl5dXFmZWFkZWFqIiwicm9sZSI6ImFub24iLCJpYXQiOjE3NTk1OTk3NzMsImV4cCI6MjA3NTE3NTc3M30.amiyHS-KEQQu-_ppuQtB364VsZJtUWmUmtgcO6Pv4iU";

// ---------------- CONFIG WIFI -------------------
char ssid[] = "Prueba";
char pass[] = "K3395z=4";

// ---------------- CONFIG NTP -------------------
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", -5 * 3600, 60000); // UTC-5 (Colombia)

// ---------------- VARIABLES GLOBALES -------------------
int pwm = 0;
int frequency = 1000;
String horaActualStr;

BlynkTimer timer;
int prevPir = -1;

// ---------------- FUNCIONES AUXILIARES -------------------
int getSecondsFromTime(const String& timeStr) {
  int h = timeStr.substring(0, 2).toInt();
  int m = timeStr.substring(3, 5).toInt();
  int s = timeStr.substring(6, 8).toInt();
  return h * 3600 + m * 60 + s;
}

void sendToBlynk(const String& hora) {
  Blynk.virtualWrite(V5, hora);  // Mostrar hora
}

void updateDateTime() {
  timeClient.update();
  horaActualStr = timeClient.getFormattedTime();  // HH:MM:SS
  unsigned long epochTime = timeClient.getEpochTime();
  setTime(epochTime);

  Serial.printf("FECHA/HORA: %02d/%02d/%04d %s\n", day(), month(), year(), horaActualStr.c_str());
  sendToBlynk(horaActualStr);
}

void checkPir() {
  int pir = digitalRead(PIR_PIN);
  if (pir != prevPir) {
    prevPir = pir;
    Blynk.virtualWrite(V3, pir);
    Serial.println(pir ? "Movimiento detectado" : "Sin movimiento");
  }
}

void applyPWM(int pin, int freq, int duty) {
  // ledcSetup(0, freq, 8);       // Canal 0, frecuencia, resolución 8 bits
  // ledcAttachPin(pin, 0);
  // ledcWrite(0, duty);
  // Serial.printf("PWM aplicado: Pin=%d | Freq=%d | Duty=%d\n", pin, freq, duty);
  
  // Serial.print("MODO: ");
  // Serial.println(var);
  // selectModeByID(var);
  // analogWriteFrequency(2, freq);
  // // analogWrite(pin, duty * 0);
  // // delay(1000);
  analogWriteFrequency(2, freq);
  analogWrite(pin, duty);
  delay(2000);
  
}

// ---------------- SUPABASE -------------------
void selectModeByID(int idMode) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Sin conexión WiFi");
    return;
  }

  HTTPClient http;
  String endpoint = String(SUPABASE_URL) + "/rest/v1/modos?id=eq." + idMode;

  http.begin(endpoint);
  http.addHeader("apikey", SUPABASE_KEY);
  int httpResponseCode = http.GET();

  if (httpResponseCode == 200) {
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, http.getString());

    if (error) {
      Serial.println("Error parseando JSON!");
    } else {
      JsonObject obj = doc.as<JsonArray>()[0];
      String modeName = obj["mode_name"].as<String>();
      String startStr = obj["start_time"].as<String>();
      String endStr = obj["end_time"].as<String>();
      int pwmValue = obj["pwm"];
      int freqValue = obj["frequency"];
      bool status = obj["status"];

      Blynk.virtualWrite(V6, modeName);
      Serial.printf("Modo: %s | Inicio: %s | Fin: %s | PWM: %d | Freq: %d | Status: %s\n",
                    modeName.c_str(), startStr.c_str(), endStr.c_str(),
                    pwmValue, freqValue, status ? "true" : "false");

      int hInicio = getSecondsFromTime(startStr);
      int hFin = getSecondsFromTime(endStr);
      int hActual = getSecondsFromTime(horaActualStr);

      bool activo = (hInicio < hFin)
                        ? (hActual >= hInicio && hActual < hFin)
                        : (hActual >= hInicio || hActual < hFin);

      // if (activo && status) {
      //   pwm = pwmValue;
      //   frequency = freqValue;
      //   Serial.println("Modo activado");
      // } else {
      //   pwm = 0;
      //   frequency = 0;
      //   Serial.println("Modo desactivado");
      // }
      pwm = pwmValue;
      frequency = freqValue;
      applyPWM(2, frequency, pwm);
    }
  } else {
    Serial.printf("Error GET Supabase: %d\n", httpResponseCode);
  }

  http.end();
}

// ---------------- BLYNK CALLBACKS -------------------
BLYNK_WRITE(V4) {
  int idMode = param.asInt();
  Serial.printf("Modo recibido desde Blynk: %d\n", idMode);
  selectModeByID(idMode);
}

// ---------------- SETUP -------------------
void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);

  Serial.println("Conectando a WiFi...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timeClient.begin();

  // Timers: evita delays
  timer.setInterval(1000L, updateDateTime);  // Actualiza hora cada segundo
  timer.setInterval(5000L, checkPir);        // Revisa PIR cada 5 seg
  timer.setInterval(2000L, leerModoDesdeBlynk);// Relee modo cada 2 seg
  Blynk.syncVirtual(V4); // Carga el modo al iniciar
}

void leerModoDesdeBlynk() {
  Serial.println("Solicitando valor actual de V1 a Blynk Cloud...");
  Blynk.syncVirtual(V4);
}

// ---------------- LOOP -------------------
void loop() {
  Blynk.run();
  timer.run();
}