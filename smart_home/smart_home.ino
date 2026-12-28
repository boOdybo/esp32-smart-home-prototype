// ═══════════════════════════════════════════════════════════════
//  Smart Home v3 — smart_home.ino
//  ESP32 38-Pin | ATX PSU | TCA9548A | 4×PCF8574 | 2×ADS1115
//
//  المكتبات المطلوبة (Library Manager):
//    - ESPAsyncWebServer  (من GitHub: me-no-dev)
//    - AsyncTCP           (من GitHub: me-no-dev)
//    - Adafruit ADS1X15
//    - DHT sensor library (Adafruit)
//    - LiquidCrystal I2C
// ═══════════════════════════════════════════════════════════════

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <Preferences.h>
#include <Adafruit_ADS1X15.h>
#include <DHT.h>
#include <esp_task_wdt.h>

#include "config.h"
#include "web_page.h"

// ══════════════════════════════════════════════
//  STRUCTS
// ══════════════════════════════════════════════

struct SensorData {
  float mq5[5]     = {0};
  float temp[4]    = {0};
  float hum[4]     = {0};
  float ldr[5]     = {0};
  float dist[3]    = {-1, -1, -1};
  bool  dhtValid[4] = {false};
  bool  mq5Ready   = false;   // warmup done
};

enum RelayMode { AUTO = 0, MANUAL = 1 };

struct RelayState {
  RelayMode mode  = AUTO;
  bool  forced    = false;  // يدوي: القيمة المطلوبة
  bool  actual    = false;  // الحالة الفعلية
};

struct SystemConfig {
  float gasThr   = DEFAULT_GAS_THR;
  float smokeThr = DEFAULT_SMOKE_THR;
  float tempThr  = DEFAULT_TEMP_THR;
  float humThr   = DEFAULT_HUM_THR;
  float distThr  = DEFAULT_DIST_THR;
  float darkThr  = DEFAULT_DARK_THR;
};

// ══════════════════════════════════════════════
//  GLOBALS
// ══════════════════════════════════════════════

SensorData    sensors;
RelayState    relays[TOTAL_RELAYS + 1];  // 1-indexed [1..14]
SystemConfig  cfg;

SemaphoreHandle_t i2cMutex;
SemaphoreHandle_t stateMutex;

AsyncWebServer  server(80);
AsyncWebSocket  ws("/ws");
Preferences     prefs;
Adafruit_ADS1115 adsMQ5, adsLDR;
DHT dht[4] = {
  DHT(DHT_PIN_1, DHT22),
  DHT(DHT_PIN_2, DHT22),
  DHT(DHT_PIN_3, DHT22),
  DHT(DHT_PIN_4, DHT22)
};

// ── PCF state (Active LOW: 0xFF = all OFF) ──
uint8_t pcfA_state = 0xFF;   // Relay 1-8  on CH7
uint8_t pcfB_state = 0xFF;   // Relay 9-14 on CH6

// ── Safety counters ──
uint8_t activeRelayCount = 0;
uint32_t warmupStartMs   = 0;

// ══════════════════════════════════════════════
//  I2C HELPERS
// ══════════════════════════════════════════════

void selectChannel(uint8_t ch) {
  Wire.beginTransmission(TCA_ADDR);
  Wire.write(1 << ch);
  Wire.endTransmission();
}

void closeAllChannels() {
  Wire.beginTransmission(TCA_ADDR);
  Wire.write(0x00);
  Wire.endTransmission();
}

bool writePCF(uint8_t ch, uint8_t addr, uint8_t data) {
  selectChannel(ch);
  Wire.beginTransmission(addr);
  Wire.write(data);
  bool ok = (Wire.endTransmission() == 0);
  closeAllChannels();
  return ok;
}

// ══════════════════════════════════════════════
//  RELAY MANAGER
// ══════════════════════════════════════════════

// تطبيق حالة relay على PCF — يُستدعى مع I2C mutex مأخوذ
void _applyRelay(uint8_t num, bool on) {
  if (num < 1 || num > TOTAL_RELAYS) return;

  if (num <= 8) {
    uint8_t bit = num - 1;
    if (on) pcfA_state &= ~(1 << bit);
    else    pcfA_state |=  (1 << bit);
    writePCF(CH_RELAY_A, PCF_RELAY_A_ADDR, pcfA_state);
  } else {
    uint8_t bit = num - 9;
    if (on) pcfB_state &= ~(1 << bit);
    else    pcfB_state |=  (1 << bit);
    // P6, P7 لا ريليه عليهما — يبقيان HIGH
    uint8_t safe = pcfB_state | 0xC0;
    writePCF(CH_RELAY_B, PCF_RELAY_B_ADDR, safe);
  }
}

// تشغيل/إيقاف ريليه بأمان مع Stagger و Safety limit
void setRelay(uint8_t num, bool on) {
  if (num < 1 || num > TOTAL_RELAYS) return;

  // Safety: لا تشغّل أكثر من MAX
  if (on && !relays[num].actual && activeRelayCount >= MAX_SIMULT_RELAYS) {
    Serial.printf("[SAFETY] Max relays (%d) reached, R%d blocked\n", MAX_SIMULT_RELAYS, num);
    return;
  }

  if (xSemaphoreTake(i2cMutex, pdMS_TO_TICKS(100)) != pdTRUE) return;

  bool wasOn = relays[num].actual;
  _applyRelay(num, on);
  relays[num].actual = on;

  if (on && !wasOn)  activeRelayCount++;
  if (!on && wasOn && activeRelayCount > 0) activeRelayCount--;

  xSemaphoreGive(i2cMutex);

  if (on && !wasOn) vTaskDelay(pdMS_TO_TICKS(RELAY_STAGGER_MS));
}

void allRelaysOff() {
  if (xSemaphoreTake(i2cMutex, pdMS_TO_TICKS(200)) != pdTRUE) return;
  pcfA_state = 0xFF;
  pcfB_state = 0xFF;
  writePCF(CH_RELAY_A, PCF_RELAY_A_ADDR, pcfA_state);
  writePCF(CH_RELAY_B, PCF_RELAY_B_ADDR, pcfB_state);
  xSemaphoreGive(i2cMutex);
  for (int i = 1; i <= TOTAL_RELAYS; i++) relays[i].actual = false;
  activeRelayCount = 0;
  Serial.println("[RELAY] ALL OFF");
}

// ══════════════════════════════════════════════
//  SENSOR TASK — Core 0
// ══════════════════════════════════════════════

void sensorTask(void* param) {
  esp_task_wdt_add(NULL);

  // ─ Warmup MQ5 ─
  warmupStartMs = millis();
  Serial.println("[SENSOR] MQ5 warmup started (60s)...");
  while (millis() - warmupStartMs < MQ5_WARMUP_MS) {
    uint32_t rem = (MQ5_WARMUP_MS - (millis() - warmupStartMs)) / 1000;
    Serial.printf("[SENSOR] Warmup: %lus remaining\n", (unsigned long)rem);
    esp_task_wdt_reset();
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
  sensors.mq5Ready = true;
  Serial.println("[SENSOR] MQ5 warmup complete — readings valid");

  for (;;) {
    esp_task_wdt_reset();

    // ── MQ5 via ADS#1 (CH1) ──
    if (xSemaphoreTake(i2cMutex, pdMS_TO_TICKS(200)) == pdTRUE) {
      selectChannel(CH_MQ5_ADS);
      for (int i = 0; i < 4; i++) {
        // متوسط 4 قراءات
        int32_t sum = 0;
        for (int j = 0; j < 4; j++) { sum += adsMQ5.readADC_SingleEnded(i); delayMicroseconds(200); }
        sensors.mq5[i] = (sum / 4) * ADS_VPERCOUNT;
      }
      closeAllChannels();
      xSemaphoreGive(i2cMutex);
    }

    // ── MQ5 #5 direct ADC ──
    {
      int32_t sum = 0;
      for (int j = 0; j < 8; j++) { sum += analogRead(MQ5_5_PIN); delayMicroseconds(100); }
      sensors.mq5[4] = GPIO_VOLTS(sum / 8);
    }

    // ── LDR via ADS#2 (CH0) ──
    if (xSemaphoreTake(i2cMutex, pdMS_TO_TICKS(200)) == pdTRUE) {
      selectChannel(CH_LDR_ADS);
      for (int i = 0; i < 4; i++) {
        int32_t sum = 0;
        for (int j = 0; j < 4; j++) { sum += adsLDR.readADC_SingleEnded(i); delayMicroseconds(200); }
        sensors.ldr[i] = (sum / 4) * ADS_VPERCOUNT;
      }
      closeAllChannels();
      xSemaphoreGive(i2cMutex);
    }

    // ── LDR #5 direct ADC ──
    {
      int32_t sum = 0;
      for (int j = 0; j < 8; j++) { sum += analogRead(LDR_5_PIN); delayMicroseconds(100); }
      sensors.ldr[4] = GPIO_VOLTS(sum / 8);
    }

    // ── DHT22 ──
    for (int i = 0; i < 4; i++) {
      float t = dht[i].readTemperature();
      float h = dht[i].readHumidity();
      if (!isnan(t) && !isnan(h)) {
        sensors.temp[i] = t;
        sensors.hum[i]  = h;
        sensors.dhtValid[i] = true;
      }
      vTaskDelay(pdMS_TO_TICKS(50)); // DHT22 يحتاج وقت بين القراءات
    }

    // ── Ultrasonic ──
    const uint8_t TRIG[] = {US1_TRIG, US2_TRIG, US3_TRIG};
    const uint8_t ECHO[] = {US1_ECHO, US2_ECHO, US3_ECHO};
    for (int i = 0; i < 3; i++) {
      digitalWrite(TRIG[i], LOW);  delayMicroseconds(2);
      digitalWrite(TRIG[i], HIGH); delayMicroseconds(10);
      digitalWrite(TRIG[i], LOW);
      long dur = pulseIn(ECHO[i], HIGH, 30000);
      sensors.dist[i] = (dur == 0) ? -1.0f : dur * 0.034f / 2.0f;
      vTaskDelay(pdMS_TO_TICKS(30));
    }

    vTaskDelay(pdMS_TO_TICKS(2000));  // قراءة كل 2 ثانية
  }
}

// ══════════════════════════════════════════════
//  AUTOMATION TASK — Core 0
//  خوارزمية التحكم التلقائي مع Hysteresis
// ══════════════════════════════════════════════

void automationTask(void* param) {
  esp_task_wdt_add(NULL);
  vTaskDelay(pdMS_TO_TICKS(500)); // انتظر init

  for (;;) {
    esp_task_wdt_reset();

    // ──────────────────────────────────────
    //  R1: مروحة المطبخ ← MQ5 #1 (غاز)
    // ──────────────────────────────────────
    if (relays[1].mode == AUTO && sensors.mq5Ready) {
      bool on = sensors.mq5[0] > cfg.gasThr;
      bool off = sensors.mq5[0] < (cfg.gasThr - HYSTERESIS_VOLT);
      if (on  && !relays[1].actual) setRelay(1, true);
      if (off &&  relays[1].actual) setRelay(1, false);
    }

    // ──────────────────────────────────────
    //  R2-R5: مضخات ← MQ5 #2-5 (دخان)
    // ──────────────────────────────────────
    if (sensors.mq5Ready) {
      for (int i = 0; i < 4; i++) {
        uint8_t r = i + 2;
        if (relays[r].mode != AUTO) continue;
        bool on  = sensors.mq5[i+1] > cfg.smokeThr;
        bool off = sensors.mq5[i+1] < (cfg.smokeThr - HYSTERESIS_VOLT);
        if (on  && !relays[r].actual) setRelay(r, true);
        if (off &&  relays[r].actual) setRelay(r, false);
      }
    }

    // ──────────────────────────────────────
    //  R6-R9: مراوح مناطق ← DHT22 #1-4
    // ──────────────────────────────────────
    for (int i = 0; i < 4; i++) {
      uint8_t r = i + 6;
      if (relays[r].mode != AUTO || !sensors.dhtValid[i]) continue;
      bool on = (sensors.temp[i] > cfg.tempThr) ||
                (sensors.hum[i]  > cfg.humThr);
      bool off = (sensors.temp[i] < (cfg.tempThr - HYSTERESIS_TEMP)) &&
                 (sensors.hum[i]  < (cfg.humThr  - HYSTERESIS_HUM));
      if (on  && !relays[r].actual) setRelay(r, true);
      if (off &&  relays[r].actual) setRelay(r, false);
    }

    // ──────────────────────────────────────
    //  R10-R12: لمبات غرف ← US + LDR
    //  شرط الإضاءة: مظلم AND يوجد شخص
    // ──────────────────────────────────────
    for (int i = 0; i < 3; i++) {
      uint8_t r = i + 10;
      if (relays[r].mode != AUTO) continue;

      bool dark     = sensors.ldr[i] < cfg.darkThr;
      bool presence = (sensors.dist[i] > 0) && (sensors.dist[i] < cfg.distThr);
      bool on  = dark && presence;
      bool off = !dark || !presence;

      if (on  && !relays[r].actual) setRelay(r, true);
      if (off &&  relays[r].actual) setRelay(r, false);
    }

    // ──────────────────────────────────────
    //  R13: لمبة مطبخ ← LDR #4 فقط
    //  R14: لمبة حمام ← LDR #5 فقط
    // ──────────────────────────────────────
    {
      // R13
      if (relays[13].mode == AUTO) {
        bool on  = sensors.ldr[3] < cfg.darkThr;
        bool off = sensors.ldr[3] > (cfg.darkThr + HYSTERESIS_VOLT);
        if (on  && !relays[13].actual) setRelay(13, true);
        if (off &&  relays[13].actual) setRelay(13, false);
      }
      // R14
      if (relays[14].mode == AUTO) {
        bool on  = sensors.ldr[4] < cfg.darkThr;
        bool off = sensors.ldr[4] > (cfg.darkThr + HYSTERESIS_VOLT);
        if (on  && !relays[14].actual) setRelay(14, true);
        if (off &&  relays[14].actual) setRelay(14, false);
      }
    }

    // ── Manual override ──
    for (int i = 1; i <= TOTAL_RELAYS; i++) {
      if (relays[i].mode == MANUAL) {
        if (relays[i].forced != relays[i].actual)
          setRelay(i, relays[i].forced);
      }
    }

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

// ══════════════════════════════════════════════
//  WEB BROADCAST TASK — Core 1
// ══════════════════════════════════════════════

// بناء JSON للحالة الكاملة
String buildStateJSON() {
  uint32_t warmupRem = 0;
  if (!sensors.mq5Ready && warmupStartMs > 0) {
    uint32_t elapsed = millis() - warmupStartMs;
    warmupRem = elapsed < MQ5_WARMUP_MS ? (MQ5_WARMUP_MS - elapsed) / 1000 : 0;
  }

  String j = "{\"type\":\"state\",\"warmup\":" + String(warmupRem) + ",";

  // Sensors
  j += "\"sensors\":{";
  j += "\"mq5\":[";
  for (int i = 0; i < 5; i++) j += String(sensors.mq5[i], 3) + (i<4?",":"");
  j += "],\"temp\":[";
  for (int i = 0; i < 4; i++) j += String(sensors.temp[i], 1) + (i<3?",":"");
  j += "],\"hum\":[";
  for (int i = 0; i < 4; i++) j += String(sensors.hum[i], 1) + (i<3?",":"");
  j += "],\"ldr\":[";
  for (int i = 0; i < 5; i++) j += String(sensors.ldr[i], 3) + (i<4?",":"");
  j += "],\"dist\":[";
  for (int i = 0; i < 3; i++) j += String(sensors.dist[i], 1) + (i<2?",":"");
  j += "]},";

  // Relays
  j += "\"relays\":[";
  for (int i = 1; i <= TOTAL_RELAYS; i++) {
    j += "{\"id\":" + String(i) +
         ",\"mode\":" + String(relays[i].mode) +
         ",\"state\":" + String(relays[i].actual ? "true" : "false") + "}";
    if (i < TOTAL_RELAYS) j += ",";
  }
  j += "],";

  // Config
  j += "\"cfg\":{";
  j += "\"gasThr\":"   + String(cfg.gasThr,   2) + ",";
  j += "\"smokeThr\":" + String(cfg.smokeThr, 2) + ",";
  j += "\"tempThr\":"  + String(cfg.tempThr,  1) + ",";
  j += "\"humThr\":"   + String(cfg.humThr,   1) + ",";
  j += "\"distThr\":"  + String(cfg.distThr,  0) + ",";
  j += "\"darkThr\":"  + String(cfg.darkThr,  2);
  j += "}}";

  return j;
}

void broadcastTask(void* param) {
  esp_task_wdt_add(NULL);
  for (;;) {
    esp_task_wdt_reset();
    if (ws.count() > 0) {
      String json = buildStateJSON();
      ws.textAll(json);
    }
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

// ══════════════════════════════════════════════
//  COMMAND HANDLER (WebSocket)
// ══════════════════════════════════════════════

void handleCommand(const String& raw) {
  // Parse manual JSON (no library dependency)
  // Format examples:
  //  {"cmd":"relay","id":1,"mode":1,"state":true}
  //  {"cmd":"relay","id":1,"mode":0}
  //  {"cmd":"cfg","data":{...}}
  //  {"cmd":"allOff"}
  //  {"cmd":"allAuto"}
  //  {"cmd":"cfgReset"}

  Serial.println("[CMD] " + raw);

  // Extract cmd
  int cmdStart = raw.indexOf("\"cmd\":\"") + 7;
  int cmdEnd   = raw.indexOf("\"", cmdStart);
  if (cmdStart < 7 || cmdEnd < 0) return;
  String cmd = raw.substring(cmdStart, cmdEnd);

  if (cmd == "allOff") {
    allRelaysOff();
    return;
  }

  if (cmd == "allAuto") {
    for (int i = 1; i <= TOTAL_RELAYS; i++) relays[i].mode = AUTO;
    return;
  }

  if (cmd == "cfgReset") {
    cfg = SystemConfig();
    saveConfig();
    return;
  }

  if (cmd == "relay") {
    int id = 0;
    int idPos = raw.indexOf("\"id\":") + 5;
    if (idPos >= 5) id = raw.substring(idPos).toInt();
    if (id < 1 || id > TOTAL_RELAYS) return;

    int modePos = raw.indexOf("\"mode\":") + 7;
    int mode = raw.substring(modePos).toInt();

    relays[id].mode = (mode == 1) ? MANUAL : AUTO;

    if (mode == 1) {  // manual — read state
      bool st = raw.indexOf("\"state\":true") >= 0;
      relays[id].forced = st;
      setRelay(id, st);
    }
    return;
  }

  if (cmd == "cfg") {
    // Extract key-value pairs from "data":{...}
    int dataStart = raw.indexOf("\"data\":{") + 8;
    if (dataStart < 8) return;
    int dataEnd = raw.indexOf("}", dataStart);
    String data = raw.substring(dataStart, dataEnd);

    auto extractFloat = [&](const String& key) -> float {
      int pos = data.indexOf("\"" + key + "\":") + key.length() + 3;
      if (pos < (int)(key.length() + 3)) return -1;
      return data.substring(pos).toFloat();
    };

    float v;
    if ((v = extractFloat("gasThr"))   > 0) cfg.gasThr   = constrain(v, 0.1f, 3.3f);
    if ((v = extractFloat("smokeThr")) > 0) cfg.smokeThr = constrain(v, 0.1f, 3.3f);
    if ((v = extractFloat("tempThr"))  > 0) cfg.tempThr  = constrain(v, 15.0f, 50.0f);
    if ((v = extractFloat("humThr"))   > 0) cfg.humThr   = constrain(v, 20.0f, 100.0f);
    if ((v = extractFloat("distThr"))  > 0) cfg.distThr  = constrain(v, 10.0f, 400.0f);
    if ((v = extractFloat("darkThr"))  > 0) cfg.darkThr  = constrain(v, 0.05f, 3.3f);

    saveConfig();
    Serial.printf("[CFG] gasThr=%.2f smokeThr=%.2f tempThr=%.1f\n",
                  cfg.gasThr, cfg.smokeThr, cfg.tempThr);
  }
}

// ══════════════════════════════════════════════
//  NVS — LOAD / SAVE CONFIG
// ══════════════════════════════════════════════

void loadConfig() {
  prefs.begin(NVS_NAMESPACE, true);  // read-only
  cfg.gasThr   = prefs.getFloat(NVS_GAS_THR,   DEFAULT_GAS_THR);
  cfg.smokeThr = prefs.getFloat(NVS_SMOKE_THR,  DEFAULT_SMOKE_THR);
  cfg.tempThr  = prefs.getFloat(NVS_TEMP_THR,   DEFAULT_TEMP_THR);
  cfg.humThr   = prefs.getFloat(NVS_HUM_THR,    DEFAULT_HUM_THR);
  cfg.distThr  = prefs.getFloat(NVS_DIST_THR,   DEFAULT_DIST_THR);
  cfg.darkThr  = prefs.getFloat(NVS_DARK_THR,   DEFAULT_DARK_THR);
  prefs.end();
  Serial.printf("[NVS] Config loaded: gasThr=%.2f tempThr=%.1f\n", cfg.gasThr, cfg.tempThr);
}

void saveConfig() {
  prefs.begin(NVS_NAMESPACE, false);  // read-write
  prefs.putFloat(NVS_GAS_THR,   cfg.gasThr);
  prefs.putFloat(NVS_SMOKE_THR, cfg.smokeThr);
  prefs.putFloat(NVS_TEMP_THR,  cfg.tempThr);
  prefs.putFloat(NVS_HUM_THR,   cfg.humThr);
  prefs.putFloat(NVS_DIST_THR,  cfg.distThr);
  prefs.putFloat(NVS_DARK_THR,  cfg.darkThr);
  prefs.end();
  Serial.println("[NVS] Config saved");
}

// ══════════════════════════════════════════════
//  WEB SERVER SETUP
// ══════════════════════════════════════════════

void onWsEvent(AsyncWebSocket* srv, AsyncWebSocketClient* client,
               AwsEventType type, void* arg, uint8_t* data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("[WS] Client #%u connected\n", client->id());
    // إرسال فوري عند الاتصال
    String json = buildStateJSON();
    client->text(json);
  } else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("[WS] Client #%u disconnected\n", client->id());
  } else if (type == WS_EVT_DATA) {
    AwsFrameInfo* info = (AwsFrameInfo*)arg;
    if (info->final && info->index == 0 && info->len == len) {
      data[len] = 0;
      handleCommand(String((char*)data));
    }
  }
}

void setupWebServer() {
  ws.onEvent(onWsEvent);
  server.addHandler(&ws);

  server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) {
    req->send_P(200, "text/html", INDEX_HTML);
  });

  server.onNotFound([](AsyncWebServerRequest* req) {
    req->send(404, "text/plain", "Not found");
  });

  server.begin();
  Serial.println("[WEB] Server started");
}

// ══════════════════════════════════════════════
//  DEVICE CHECK
// ══════════════════════════════════════════════

void checkDevices() {
  auto check = [](uint8_t ch, uint8_t addr, const char* name) {
    selectChannel(ch);
    Wire.beginTransmission(addr);
    bool ok = (Wire.endTransmission() == 0);
    closeAllChannels();
    Serial.printf("[I2C] %s @ 0x%02X CH%d: %s\n", name, addr, ch, ok ? "OK ✓" : "NOT FOUND ✗");
  };

  check(CH_RELAY_A, PCF_RELAY_A_ADDR, "PCF#1 Relay1-8 ");
  check(CH_RELAY_B, PCF_RELAY_B_ADDR, "PCF#2 Relay9-14");
  check(CH_KEYPAD,  PCF_KEYPAD_ADDR,  "PCF#3 Keypad   ");
  check(CH_LCD,     LCD_I2C_ADDR,     "PCF#4 LCD      ");
  check(CH_MQ5_ADS, ADS_ADDR,         "ADS MQ5        ");
  check(CH_LDR_ADS, ADS_ADDR,         "ADS LDR        ");
}

// ══════════════════════════════════════════════
//  SETUP
// ══════════════════════════════════════════════

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println("\n╔══════════════════════════╗");
  Serial.println("║  Smart Home v3 — Boot    ║");
  Serial.println("╚══════════════════════════╝");

  // ── Mutexes ──
  i2cMutex   = xSemaphoreCreateMutex();
  stateMutex = xSemaphoreCreateMutex();

  // ── I2C ──
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);
  delay(200);

  // ── فحص الأجهزة ──
  checkDevices();

  // ── إيقاف كل الريليه عند الإقلاع ──
  writePCF(CH_RELAY_A, PCF_RELAY_A_ADDR, 0xFF);
  writePCF(CH_RELAY_B, PCF_RELAY_B_ADDR, 0xFF);
  Serial.println("[RELAY] All OFF at boot");

  // ── GPIO ──
  const uint8_t TRIG[] = {US1_TRIG, US2_TRIG, US3_TRIG};
  const uint8_t ECHO[] = {US1_ECHO, US2_ECHO, US3_ECHO};
  for (int i = 0; i < 3; i++) {
    pinMode(TRIG[i], OUTPUT);
    pinMode(ECHO[i], INPUT);
  }
  analogReadResolution(12);
  pinMode(MQ5_5_PIN, INPUT);
  pinMode(LDR_5_PIN, INPUT);

  // ── ADS1115 ──
  selectChannel(CH_MQ5_ADS);
  if (!adsMQ5.begin()) Serial.println("[ADS] MQ5 ADS NOT FOUND!");
  adsMQ5.setGain(GAIN_ONE);
  closeAllChannels();

  selectChannel(CH_LDR_ADS);
  if (!adsLDR.begin()) Serial.println("[ADS] LDR ADS NOT FOUND!");
  adsLDR.setGain(GAIN_ONE);
  closeAllChannels();

  // ── DHT22 ──
  for (int i = 0; i < 4; i++) dht[i].begin();

  // ── NVS Config ──
  loadConfig();

  // ── WiFi AP ──
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  IPAddress ip = WiFi.softAPIP();
  Serial.printf("[WiFi] AP: %s | IP: %s\n", AP_SSID, ip.toString().c_str());

  // ── Web Server + WebSocket ──
  setupWebServer();

  // ── Watchdog ──
  esp_task_wdt_config_t wdt_cfg = {
    .timeout_ms     = WDT_TIMEOUT_S * 1000,
    .idle_core_mask = (1 << 0) | (1 << 1),
    .trigger_panic  = true
  };
  esp_task_wdt_init(&wdt_cfg);

  // ── FreeRTOS Tasks ──
  xTaskCreatePinnedToCore(sensorTask,    "Sensors",   STACK_SENSOR, NULL, 2, NULL, 0);
  xTaskCreatePinnedToCore(automationTask,"Automation",STACK_AUTO,   NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(broadcastTask, "Broadcast", STACK_WSCAST, NULL, 1, NULL, 1);

  Serial.println("[SYSTEM] All tasks launched. Ready!");
  Serial.printf("[SYSTEM] Connect to WiFi '%s' then open http://%s\n", AP_SSID, ip.toString().c_str());
}

// ══════════════════════════════════════════════
//  LOOP — Main Task (Core 1)
// ══════════════════════════════════════════════

void loop() {
  ws.cleanupClients();
  esp_task_wdt_reset();
  vTaskDelay(pdMS_TO_TICKS(500));
}
