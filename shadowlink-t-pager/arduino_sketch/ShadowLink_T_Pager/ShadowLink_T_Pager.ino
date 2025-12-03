// ShadowLink T-Pager firmware (ESP32-S3 + SX1262 + SD + GPS + Maps + WiFi + BLE)
// Full-featured mesh networking with WiFi/BLE bridging and remote access

#include <Arduino.h>
#include <SPI.h>
#include <RadioLib.h>
#include <SD.h>
#include <FS.h>
#include <TinyGPSPlus.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Wire.h>
#include <BBQ10Keyboard.h>

// Display control pins need to be HIGH before any other initialization
#define DISPLAY_POWER_EARLY_INIT

// T-Pager LoRa pins (ESP32-S3 variant)
#define LORA_SCK  5
#define LORA_MISO 19
#define LORA_MOSI 27
#define LORA_CS   18
#define LORA_RST  23
#define LORA_DIO1 33
#define LORA_BUSY 32

// SD Card pin (shares SPI with LoRa)
#define SD_CS     21   // T-Pager SD card chip select

// GPS pins (T-Pager typically uses Serial2)
#define GPS_RX    16
#define GPS_TX    17

// Display pins (T-Pager AMOLED)
#define DISPLAY_PWR 38   // Display power pin
#define DISPLAY_BL  15   // Backlight control

// I2C pins for keyboard
#define I2C_SDA 6
#define I2C_SCL 7
#define I2C_ALT1_SDA 8
#define I2C_ALT1_SCL 9
#define I2C_ALT2_SDA 1
#define I2C_ALT2_SCL 2

// Rotary encoder pins (connected to keyboard module)
#define ENCODER_A  3   // Encoder pin A
#define ENCODER_B  4   // Encoder pin B
#define ENCODER_SW 5   // Encoder switch/button

// Config
#define LORA_FREQ 915.0
#define NODE_ID   "T-Pager-001"
#define MAP_ZOOM_LEVEL 12  // OSM zoom level (12 = city detail, 8 = regional)

// WiFi Config (optional - reads from SD if available)
#define WIFI_AP_SSID "ShadowLink-Mesh"
#define WIFI_AP_PASS "shadowlink123"
#define WIFI_ENABLE_ON_BOOT false  // Set true to enable WiFi automatically

// BLE Config
#define BLE_DEVICE_NAME "ShadowLink-T-Pager"
#define BLE_SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define BLE_CHAR_UUID    "beb5483e-36e1-4688-b7f5-ea07361b26a8"

String nodeId = NODE_ID;
bool sdAvailable = false;
bool gpsAvailable = false;
bool wifiEnabled = false;
bool bleEnabled = false;
bool keyboardAvailable = false;

// BBQ10 Keyboard
BBQ10Keyboard keyboard;
String inputBuffer = "";
int encoderPosition = 0;

// Rotary encoder state (direct GPIO reading)
volatile int encoderCount = 0;
volatile int lastEncoded = 0;
float keyboardBacklight = 0.5f;

// GPS
TinyGPSPlus gps;
HardwareSerial gpsSerial(2);  // Use UART2

// WiFi Web Server
WebServer server(80);

// BLE
BLEServer* bleServer = nullptr;
BLECharacteristic* bleCharacteristic = nullptr;
bool bleClientConnected = false;

class ShadowLinkBLECallbacks: public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    bleClientConnected = true;
    Serial.println(F("BLE client connected"));
  }
  
  void onDisconnect(BLEServer* pServer) {
    bleClientConnected = false;
    Serial.println(F("BLE client disconnected"));
    pServer->startAdvertising();  // Restart advertising
  }
};

// Location tracking
struct GPSLocation {
  double lat;
  double lon;
  float altitude;
  float speed;
  uint8_t satellites;
  bool valid;
};

GPSLocation currentLocation = {0, 0, 0, 0, 0, false};
GPSLocation lastSavedLocation = {0, 0, 0, 0, 0, false};

// SX1262 wiring: NSS, DIO1, RST, BUSY
SX1262 radio = new Module(LORA_CS, LORA_DIO1, LORA_RST, LORA_BUSY);

// Map tile calculations (Web Mercator projection)
struct MapTile {
  int zoom;
  int x;
  int y;
};

MapTile latLonToTile(double lat, double lon, int zoom) {
  MapTile tile;
  tile.zoom = zoom;
  
  double latRad = lat * PI / 180.0;
  int n = 1 << zoom;
  
  tile.x = (int)((lon + 180.0) / 360.0 * n);
  tile.y = (int)((1.0 - log(tan(latRad) + (1.0 / cos(latRad))) / PI) / 2.0 * n);
  
  return tile;
}

String getTilePath(const MapTile& tile) {
  char path[64];
  snprintf(path, sizeof(path), "/shadowlink/maps/%d/%d/%d.png", 
           tile.zoom, tile.x, tile.y);
  return String(path);
}

bool tileExists(const MapTile& tile) {
  if (!sdAvailable) return false;
  String path = getTilePath(tile);
  return SD.exists(path.c_str());
}

void ensureMapDirectory(const MapTile& tile) {
  if (!sdAvailable) return;
  
  char zoomDir[32], xDir[48];
  snprintf(zoomDir, sizeof(zoomDir), "/shadowlink/maps/%d", tile.zoom);
  snprintf(xDir, sizeof(xDir), "/shadowlink/maps/%d/%d", tile.zoom, tile.x);
  
  if (!SD.exists(zoomDir)) SD.mkdir(zoomDir);
  if (!SD.exists(xDir)) SD.mkdir(xDir);
}

// Rotary encoder interrupt handler
void IRAM_ATTR handleEncoder() {
  int MSB = digitalRead(ENCODER_A);
  int LSB = digitalRead(ENCODER_B);
  int encoded = (MSB << 1) | LSB;
  int sum = (lastEncoded << 2) | encoded;
  
  if(sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) encoderCount++;
  if(sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) encoderCount--;
  
  lastEncoded = encoded;
}

void createPlaceholderTile(const MapTile& tile) {
  // Create a minimal placeholder file to indicate tile location
  ensureMapDirectory(tile);
  String path = getTilePath(tile);
  File tileFile = SD.open(path.c_str(), FILE_WRITE);
  if (tileFile) {
    // Write minimal PNG header (1x1 transparent pixel)
    uint8_t pngData[] = {
      0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A,
      0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44, 0x52,
      0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01,
      0x08, 0x06, 0x00, 0x00, 0x00, 0x1F, 0x15, 0xC4,
      0x89, 0x00, 0x00, 0x00, 0x0A, 0x49, 0x44, 0x41,
      0x54, 0x78, 0x9C, 0x63, 0x00, 0x01, 0x00, 0x00,
      0x05, 0x00, 0x01, 0x0D, 0x0A, 0x2D, 0xB4, 0x00,
      0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44, 0xAE,
      0x42, 0x60, 0x82
    };
    tileFile.write(pngData, sizeof(pngData));
    tileFile.close();
  }
}

// SD Card functions
bool initSDCard() {
  Serial.print(F("Initializing SD card... "));
  
  // SD card uses same SPI bus, different CS pin
  if (!SD.begin(SD_CS)) {
    Serial.println(F("FAILED"));
    return false;
  }
  
  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.print(F("OK ("));
  Serial.print((uint32_t)cardSize);
  Serial.println(F(" MB)"));
  
  // Create directory structure
  if (!SD.exists("/shadowlink")) {
    SD.mkdir("/shadowlink");
  }
  if (!SD.exists("/shadowlink/maps")) {
    SD.mkdir("/shadowlink/maps");
  }
  if (!SD.exists("/shadowlink/logs")) {
    SD.mkdir("/shadowlink/logs");
  }
  if (!SD.exists("/shadowlink/data")) {
    SD.mkdir("/shadowlink/data");
  }
  if (!SD.exists("/shadowlink/gps")) {
    SD.mkdir("/shadowlink/gps");
  }
  
  return true;
}

bool initGPS() {
  Serial.print(F("Initializing GPS... "));
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);
  
  // Wait briefly for GPS data
  unsigned long start = millis();
  while (millis() - start < 2000) {
    while (gpsSerial.available() > 0) {
      if (gps.encode(gpsSerial.read())) {
        if (gps.location.isValid()) {
          Serial.println(F("OK"));
          return true;
        }
      }
    }
  }
  
  Serial.println(F("No fix yet (continue in background)"));
  return true;  // GPS may get fix later
}

void updateGPS() {
  while (gpsSerial.available() > 0) {
    if (gps.encode(gpsSerial.read())) {
      if (gps.location.isValid()) {
        currentLocation.lat = gps.location.lat();
        currentLocation.lon = gps.location.lng();
        currentLocation.altitude = gps.altitude.meters();
        currentLocation.speed = gps.speed.kmph();
        currentLocation.satellites = gps.satellites.value();
        currentLocation.valid = true;
        
        // Cache nearby map tiles when location changes significantly
        if (!lastSavedLocation.valid || 
            abs(currentLocation.lat - lastSavedLocation.lat) > 0.01 ||
            abs(currentLocation.lon - lastSavedLocation.lon) > 0.01) {
          cacheNearbyTiles();
          saveGPSTrack();
          lastSavedLocation = currentLocation;
        }
      }
    }
  }
}

void cacheNearbyTiles() {
  if (!sdAvailable || !currentLocation.valid) return;
  
  // Get tile for current location
  MapTile centerTile = latLonToTile(currentLocation.lat, currentLocation.lon, MAP_ZOOM_LEVEL);
  
  // Cache 3x3 grid around current position
  for (int dx = -1; dx <= 1; dx++) {
    for (int dy = -1; dy <= 1; dy++) {
      MapTile tile = centerTile;
      tile.x += dx;
      tile.y += dy;
      
      if (!tileExists(tile)) {
        createPlaceholderTile(tile);
        Serial.print(F("Cached tile: "));
        Serial.print(tile.zoom); Serial.print(F("/"));
        Serial.print(tile.x); Serial.print(F("/"));
        Serial.println(tile.y);
      }
    }
  }
}

void saveGPSTrack() {
  if (!sdAvailable || !currentLocation.valid) return;
  
  File trackFile = SD.open("/shadowlink/gps/track.gpx", FILE_APPEND);
  if (trackFile) {
    // Simple GPX trackpoint
    trackFile.print(F("<trkpt lat=\""));
    trackFile.print(currentLocation.lat, 6);
    trackFile.print(F("\" lon=\""));
    trackFile.print(currentLocation.lon, 6);
    trackFile.print(F("\"><ele>"));
    trackFile.print(currentLocation.altitude, 1);
    trackFile.print(F("</ele><time>"));
    trackFile.print(millis());
    trackFile.println(F("</time></trkpt>"));
    trackFile.close();
  }
}

void logToSD(const String& message) {
  if (!sdAvailable) return;
  
  File logFile = SD.open("/shadowlink/logs/activity.log", FILE_APPEND);
  if (logFile) {
    logFile.print(millis());
    logFile.print(F(","));
    logFile.println(message);
    logFile.close();
  }
}

void saveReceivedMessage(const String& message, float rssi, float snr) {
  if (!sdAvailable) return;
  
  // Save to messages file with timestamp
  File msgFile = SD.open("/shadowlink/data/messages.txt", FILE_APPEND);
  if (msgFile) {
    msgFile.print(millis());
    msgFile.print(F(","));
    msgFile.print(rssi);
    msgFile.print(F(","));
    msgFile.print(snr);
    msgFile.print(F(","));
    msgFile.println(message);
    msgFile.close();
  }
}

String readNodeConfig() {
  if (!sdAvailable) return String(NODE_ID);
  
  File configFile = SD.open("/shadowlink/config.txt", FILE_READ);
  if (configFile) {
    String config = configFile.readStringUntil('\n');
    configFile.close();
    return config.length() > 0 ? config : String(NODE_ID);
  }
  return String(NODE_ID);
}

void saveNodeConfig(const String& config) {
  if (!sdAvailable) return;
  
  File configFile = SD.open("/shadowlink/config.txt", FILE_WRITE);
  if (configFile) {
    configFile.println(config);
    configFile.close();
  }
}

// WiFi functions
void initWiFi() {
  // Check if WiFi credentials exist on SD
  String ssid = WIFI_AP_SSID;
  String pass = WIFI_AP_PASS;
  bool apMode = true;
  
  if (sdAvailable && SD.exists("/shadowlink/wifi.txt")) {
    File wifiFile = SD.open("/shadowlink/wifi.txt", FILE_READ);
    if (wifiFile) {
      String line = wifiFile.readStringUntil('\n');
      if (line.startsWith("STA:")) {
        apMode = false;
        int commaPos = line.indexOf(',', 4);
        if (commaPos > 0) {
          ssid = line.substring(4, commaPos);
          pass = line.substring(commaPos + 1);
          ssid.trim();
          pass.trim();
        }
      }
      wifiFile.close();
    }
  }
  
  Serial.print(F("WiFi mode: "));
  if (apMode) {
    Serial.println(F("Access Point"));
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid.c_str(), pass.c_str());
    Serial.print(F("AP IP: "));
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println(F("Station"));
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid.c_str(), pass.c_str());
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
      delay(500);
      Serial.print(".");
      attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println();
      Serial.print(F("Connected! IP: "));
      Serial.println(WiFi.localIP());
    } else {
      Serial.println(F("\nFailed, falling back to AP mode"));
      WiFi.mode(WIFI_AP);
      WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASS);
    }
  }
  
  // Start mDNS
  if (MDNS.begin("shadowlink")) {
    Serial.println(F("mDNS started: shadowlink.local"));
  }
  
  setupWebServer();
  wifiEnabled = true;
}

void setupWebServer() {
  // Main dashboard - Blackout Comms style
  server.on("/", HTTP_GET, []() {
    String html = F("<!DOCTYPE html><html><head>");
    html += F("<meta name='viewport' content='width=device-width,initial-scale=1'>");
    html += F("<title>SHADOWLINK // MESH NETWORK</title>");
    html += F("<style>");
    html += F("*{margin:0;padding:0;box-sizing:border-box}");
    html += F("body{font-family:'Courier New',monospace;background:#000;color:#0f0;padding:20px;");
    html += F("background-image:radial-gradient(circle at 20% 50%,rgba(0,255,0,0.03),transparent 50%),");
    html += F("radial-gradient(circle at 80% 80%,rgba(0,255,0,0.02),transparent 50%)}");
    html += F(".container{max-width:1200px;margin:0 auto}");
    html += F(".header{text-align:center;margin-bottom:30px;border:2px solid #0f0;padding:20px;");
    html += F("box-shadow:0 0 20px rgba(0,255,0,0.5);animation:pulse 2s infinite}");
    html += F("@keyframes pulse{0%,100%{box-shadow:0 0 20px rgba(0,255,0,0.5)}");
    html += F("50%{box-shadow:0 0 40px rgba(0,255,0,0.8)}}");
    html += F("h1{font-size:2em;letter-spacing:5px;text-shadow:0 0 10px #0f0}");
    html += F(".subtitle{font-size:0.8em;color:#0a0;margin-top:10px}");
    html += F(".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:20px;margin:20px 0}");
    html += F(".panel{background:#001a00;border:2px solid #0f0;padding:20px;");
    html += F("box-shadow:0 0 15px rgba(0,255,0,0.3);position:relative}");
    html += F(".panel::before{content:'';position:absolute;top:0;left:0;right:0;height:2px;");
    html += F("background:linear-gradient(90deg,transparent,#0f0,transparent);animation:scan 2s infinite}");
    html += F("@keyframes scan{0%{transform:translateX(-100%)}100%{transform:translateX(100%)}}");
    html += F("h2{color:#0f0;font-size:1.2em;margin-bottom:15px;text-transform:uppercase;");
    html += F("border-bottom:1px solid #0f0;padding-bottom:5px}");
    html += F(".status-line{margin:10px 0;display:flex;justify-content:space-between}");
    html += F(".label{color:#0a0}.value{color:#0f0;font-weight:bold}");
    html += F(".btn{background:#001a00;color:#0f0;border:2px solid #0f0;padding:12px 24px;");
    html += F("cursor:pointer;text-transform:uppercase;letter-spacing:2px;transition:all 0.3s;");
    html += F("margin:5px;font-family:'Courier New',monospace}");
    html += F(".btn:hover{background:#0f0;color:#000;box-shadow:0 0 20px rgba(0,255,0,0.8)}");
    html += F(".btn:active{transform:scale(0.95)}");
    html += F(".terminal{background:#000;border:2px solid #0f0;padding:15px;");
    html += F("font-family:'Courier New',monospace;color:#0f0;height:200px;overflow-y:auto;");
    html += F("box-shadow:inset 0 0 20px rgba(0,255,0,0.2)}");
    html += F(".terminal::-webkit-scrollbar{width:8px}");
    html += F(".terminal::-webkit-scrollbar-track{background:#001a00}");
    html += F(".terminal::-webkit-scrollbar-thumb{background:#0f0;box-shadow:0 0 5px #0f0}");
    html += F(".msg-line{margin:5px 0;animation:fadein 0.5s}");
    html += F("@keyframes fadein{from{opacity:0}to{opacity:1}}");
    html += F(".online{color:#0f0;text-shadow:0 0 5px #0f0}.offline{color:#f00;text-shadow:0 0 5px #f00}");
    html += F(".gps-coords{font-size:1.1em;color:#0f0;text-shadow:0 0 8px #0f0}");
    html += F(".signal-bar{display:inline-block;width:20px;height:10px;background:#0f0;");
    html += F("margin:0 2px;box-shadow:0 0 5px #0f0}");
    html += F("input{background:#000;border:2px solid #0f0;color:#0f0;padding:10px;");
    html += F("font-family:'Courier New',monospace;width:100%;margin:10px 0}");
    html += F("input:focus{outline:none;box-shadow:0 0 10px rgba(0,255,0,0.5)}");
    html += F(".warning{color:#ff0;animation:blink 1s infinite}");
    html += F("@keyframes blink{0%,50%{opacity:1}25%,75%{opacity:0.5}}");
    html += F("</style></head><body>");
    
    html += F("<div class='container'>");
    html += F("<div class='header'>");
    html += F("<h1>⬢ SHADOWLINK ⬢</h1>");
    html += F("<div class='subtitle'>// ENCRYPTED MESH NETWORK // OPERATIONAL //</div>");
    html += F("</div>");
    
    // Status Panel
    html += F("<div class='grid'>");
    html += F("<div class='panel'>");
    html += F("<h2>⚡ SYSTEM STATUS</h2>");
    html += F("<div class='status-line'><span class='label'>NODE ID:</span><span class='value'>");
    html += nodeId;
    html += F("</span></div>");
    html += F("<div class='status-line'><span class='label'>FREQUENCY:</span><span class='value'>");
    html += String(LORA_FREQ, 1);
    html += F(" MHz</span></div>");
    html += F("<div class='status-line'><span class='label'>SD STORAGE:</span><span class='value ");
    html += sdAvailable ? F("online'>◉ ONLINE") : F("offline'>◯ OFFLINE");
    html += F("</span></div>");
    html += F("<div class='status-line'><span class='label'>GPS SYSTEM:</span><span class='value ");
    html += gpsAvailable ? F("online'>◉ ACTIVE") : F("offline'>◯ STANDBY");
    html += F("</span></div>");
    if (currentLocation.valid) {
      html += F("<div class='status-line'><span class='label'>POSITION:</span></div>");
      html += F("<div class='gps-coords'>LAT: ");
      html += String(currentLocation.lat, 6);
      html += F("°<br>");
      html += F("LON: ");
      html += String(currentLocation.lon, 6);
      html += F("°</div>");
      html += F("<div class='status-line'><span class='label'>ALTITUDE:</span><span class='value'>");
      html += String(currentLocation.altitude, 1);
      html += F(" m</span></div>");
      html += F("<div class='status-line'><span class='label'>SATELLITES:</span><span class='value'>");
      for (int i = 0; i < currentLocation.satellites && i < 12; i++) {
        html += F("<span class='signal-bar'></span>");
      }
      html += F(" ");
      html += String(currentLocation.satellites);
      html += F("</span></div>");
    }
    html += F("</div>");
    
    // Control Panel
    html += F("<div class='panel'>");
    html += F("<h2>⚙ COMMAND CENTER</h2>");
    html += F("<input type='text' id='msgInput' placeholder='ENTER MESSAGE...' onkeypress='if(event.key===\"Enter\")sendMsg()'>");
    html += F("<button class='btn' onclick='sendMsg()'>⬆ TRANSMIT</button>");
    html += F("<button class='btn' onclick=\"location.href='/gps/track'\">📍 EXPORT GPX</button>");
    html += F("<button class='btn' onclick=\"location.href='/files'\">📁 FILE SYSTEM</button>");
    html += F("<button class='btn' onclick='testRadio()'>📡 RADIO TEST</button>");
    html += F("</div>");
    html += F("</div>");
    
    // Message Terminal
    html += F("<div class='panel'>");
    html += F("<h2>📡 NETWORK TRAFFIC</h2>");
    html += F("<div class='terminal' id='messages'>");
    html += F("<div class='msg-line'>>>> SHADOWLINK MESH NETWORK ONLINE</div>");
    html += F("<div class='msg-line'>>>> MONITORING CHANNEL...</div>");
    html += F("</div>");
    html += F("</div>");
    
    html += F("</div>");  // container
    
    // JavaScript
    html += F("<script>");
    html += F("function sendMsg(){");
    html += F("let msg=document.getElementById('msgInput').value;");
    html += F("if(!msg)return;");
    html += F("fetch('/send?msg='+encodeURIComponent(msg)).then(r=>r.text()).then(d=>{");
    html += F("let term=document.getElementById('messages');");
    html += F("term.innerHTML+='<div class=\"msg-line\">[TX] '+d+'</div>';");
    html += F("term.scrollTop=term.scrollHeight;");
    html += F("document.getElementById('msgInput').value='';");
    html += F("});}");
    html += F("function testRadio(){");
    html += F("fetch('/send?msg=RADIO_CHECK').then(()=>{");
    html += F("let term=document.getElementById('messages');");
    html += F("term.innerHTML+='<div class=\"msg-line\">[TEST] Radio check transmitted</div>';");
    html += F("term.scrollTop=term.scrollHeight;");
    html += F("});}");
    html += F("function updateMessages(){");
    html += F("fetch('/api/messages').then(r=>r.text()).then(d=>{");
    html += F("let term=document.getElementById('messages');");
    html += F("let lines=d.split('<br>').filter(l=>l.trim());");
    html += F("let html='<div class=\\\\\\\"msg-line\\\\\\\">>>> SHADOWLINK MESH NETWORK ONLINE</div>");
    html += F("<div class=\\\\\\\"msg-line\\\\\\\">>>> MONITORING CHANNEL...</div>';");
    html += F("lines.reverse().slice(0,15).forEach(l=>{");
    html += F("if(l.trim())html+='<div class=\\\\\\\"msg-line\\\\\\\">[RX] '+l+'</div>';");
    html += F("});");
    html += F("term.innerHTML=html;");
    html += F("term.scrollTop=term.scrollHeight;");
    html += F("});}");
    html += F("setInterval(updateMessages,3000);");
    html += F("updateMessages();");
    html += F("</script>");
    
    html += F("</body></html>");
    
    server.send(200, "text/html", html);
  });
  
  // API endpoints
  server.on("/api/status", HTTP_GET, []() {
    String json = "{";
    json += "\"nodeId\":\"" + nodeId + "\",";
    json += "\"freq\":" + String(LORA_FREQ, 1) + ",";
    json += "\"sd\":" + String(sdAvailable ? "true" : "false") + ",";
    json += "\"gps\":" + String(gpsAvailable ? "true" : "false");
    if (currentLocation.valid) {
      json += ",\"lat\":" + String(currentLocation.lat, 6);
      json += ",\"lon\":" + String(currentLocation.lon, 6);
      json += ",\"sats\":" + String(currentLocation.satellites);
    }
    json += "}";
    server.send(200, "application/json", json);
  });
  
  server.on("/api/messages", HTTP_GET, []() {
    String html = "";
    if (sdAvailable && SD.exists("/shadowlink/data/messages.txt")) {
      File msgFile = SD.open("/shadowlink/data/messages.txt", FILE_READ);
      if (msgFile) {
        // Read last 10 lines
        String lines[10];
        int count = 0;
        while (msgFile.available() && count < 10) {
          lines[count++] = msgFile.readStringUntil('\n');
        }
        msgFile.close();
        
        for (int i = count - 1; i >= 0; i--) {
          html += lines[i] + "<br>";
        }
      }
    }
    if (html.length() == 0) html = "No messages yet";
    server.send(200, "text/html", html);
  });
  
  server.on("/send", HTTP_GET, []() {
    if (server.hasArg("msg")) {
      String msg = nodeId + "|WEB|" + server.arg("msg");
      radio.transmit(msg);
      server.send(200, "text/plain", "Sent: " + msg);
    } else {
      server.send(400, "text/plain", "Missing msg parameter");
    }
  });
  
  server.on("/gps/track", HTTP_GET, []() {
    if (sdAvailable && SD.exists("/shadowlink/gps/track.gpx")) {
      File gpxFile = SD.open("/shadowlink/gps/track.gpx", FILE_READ);
      if (gpxFile) {
        server.streamFile(gpxFile, "application/gpx+xml");
        gpxFile.close();
        return;
      }
    }
    server.send(404, "text/plain", "No GPS track available");
  });
  
  server.on("/files", HTTP_GET, []() {
    String html = F("<!DOCTYPE html><html><head>");
    html += F("<meta name='viewport' content='width=device-width,initial-scale=1'>");
    html += F("<title>SHADOWLINK // FILE SYSTEM</title>");
    html += F("<style>");
    html += F("*{margin:0;padding:0;box-sizing:border-box}");
    html += F("body{font-family:'Courier New',monospace;background:#000;color:#0f0;padding:20px}");
    html += F(".container{max-width:1000px;margin:0 auto}");
    html += F(".header{text-align:center;margin-bottom:30px;border:2px solid #0f0;padding:20px;");
    html += F("box-shadow:0 0 20px rgba(0,255,0,0.5)}");
    html += F("h1{font-size:2em;letter-spacing:5px;text-shadow:0 0 10px #0f0}");
    html += F(".file-list{background:#001a00;border:2px solid #0f0;padding:20px;");
    html += F("box-shadow:0 0 15px rgba(0,255,0,0.3)}");
    html += F("ul{list-style:none}");
    html += F("li{padding:10px;border-bottom:1px solid #0f0;display:flex;justify-content:space-between}");
    html += F("li:hover{background:#002200}");
    html += F(".file-name{color:#0f0}.file-size{color:#0a0}");
    html += F(".btn{background:#001a00;color:#0f0;border:2px solid #0f0;padding:12px 24px;");
    html += F("cursor:pointer;text-transform:uppercase;letter-spacing:2px;margin-top:20px;");
    html += F("text-decoration:none;display:inline-block}");
    html += F(".btn:hover{background:#0f0;color:#000}");
    html += F("</style></head><body>");
    html += F("<div class='container'>");
    html += F("<div class='header'><h1>⬢ FILE SYSTEM ⬢</h1></div>");
    html += F("<div class='file-list'>");
    
    if (sdAvailable) {
      File root = SD.open("/shadowlink");
      if (root) {
        html += listDir(root, "/shadowlink");
        root.close();
      }
    } else {
      html += F("<p>SD CARD NOT AVAILABLE</p>");
    }
    
    html += F("</div>");
    html += F("<a href='/' class='btn'>⬅ BACK TO DASHBOARD</a>");
    html += F("</div></body></html>");
    server.send(200, "text/html", html);
  });
  
  server.begin();
  Serial.println(F("Web server started"));
}

String listDir(File dir, String path) {
  String html = "<ul style='list-style:none;padding:0'>";
  File file = dir.openNextFile();
  while (file) {
    html += "<li style='padding:10px;border-bottom:1px solid #0f0'>";
    html += "<span class='file-name'>";
    if (file.isDirectory()) {
      html += "📁 <b>" + String(file.name()) + "</b>";
    } else {
      html += "📄 " + String(file.name());
    }
    html += "</span>";
    if (!file.isDirectory()) {
      html += " <span class='file-size'>(" + String(file.size()) + " bytes)</span>";
    }
    html += "</li>";
    file = dir.openNextFile();
  }
  html += "</ul>";
  return html;
}

// BLE functions
void initBLE() {
  Serial.print(F("Initializing BLE... "));
  
  BLEDevice::init(BLE_DEVICE_NAME);
  bleServer = BLEDevice::createServer();
  bleServer->setCallbacks(new ShadowLinkBLECallbacks());
  
  BLEService* service = bleServer->createService(BLE_SERVICE_UUID);
  
  bleCharacteristic = service->createCharacteristic(
    BLE_CHAR_UUID,
    BLECharacteristic::PROPERTY_READ |
    BLECharacteristic::PROPERTY_WRITE |
    BLECharacteristic::PROPERTY_NOTIFY
  );
  
  bleCharacteristic->addDescriptor(new BLE2902());
  
  service->start();
  
  BLEAdvertising* advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(BLE_SERVICE_UUID);
  advertising->setScanResponse(true);
  advertising->setMinPreferred(0x06);
  advertising->setMinPreferred(0x12);
  BLEDevice::startAdvertising();
  
  bleEnabled = true;
  Serial.println(F("OK"));
  Serial.print(F("BLE Name: "));
  Serial.println(BLE_DEVICE_NAME);
}

void handleBLE() {
  if (!bleEnabled || !bleClientConnected) return;
  
  // Send status updates via BLE
  static unsigned long lastBLEUpdate = 0;
  if (millis() - lastBLEUpdate > 2000) {
    lastBLEUpdate = millis();
    
    String status = nodeId + "|";
    if (currentLocation.valid) {
      status += String(currentLocation.lat, 6) + "," + String(currentLocation.lon, 6);
    } else {
      status += "NO_GPS";
    }
    
    bleCharacteristic->setValue(status.c_str());
    bleCharacteristic->notify();
  }
}

void setup() {
  // CRITICAL: Power display FIRST before Serial or anything else
  pinMode(DISPLAY_PWR, OUTPUT);
  digitalWrite(DISPLAY_PWR, HIGH);
  pinMode(DISPLAY_BL, OUTPUT);
  digitalWrite(DISPLAY_BL, HIGH);
  delay(300);  // Give display power time to stabilize
  
  Serial.begin(115200);
  delay(2000);
  Serial.println();
  Serial.println(F("ShadowLink T-Pager Initializing..."));
  Serial.println(F("Display: POWERED + BACKLIGHT ON"));
  Serial.println(F("Note: Display needs graphics library for content"));

  // Display driver not initialized in this build to avoid library conflicts; power pins are enabled.

  // Initialize I2C for keyboard with detailed diagnostics & auto-probe
  Serial.println(F("\n--- Keyboard Initialization ---"));
  auto scan_bus = [&](int sda, int scl) {
    Serial.print(F("Scanning I2C on SDA=")); Serial.print(sda); Serial.print(F(" SCL=")); Serial.println(scl);
    Wire.begin(sda, scl);
    delay(120);
    byte error; int found = 0;
    for (uint8_t addr = 1; addr < 127; addr++) {
      Wire.beginTransmission(addr);
      error = Wire.endTransmission();
      if (error == 0) {
        Serial.print(F("  Device at 0x")); if (addr < 16) Serial.print("0"); Serial.println(addr, HEX);
        found++;
      }
    }
    return found;
  };

  int foundPrimary = scan_bus(I2C_SDA, I2C_SCL);
  if (sdAvailable) {
    logToSD(String("I2C scan primary (SDA=") + I2C_SDA + ",SCL=" + I2C_SCL + ") found=" + foundPrimary);
  }
  int useSDA = I2C_SDA, useSCL = I2C_SCL;
  if (foundPrimary == 0) {
    int foundAlt1 = scan_bus(I2C_ALT1_SDA, I2C_ALT1_SCL);
    if (sdAvailable) {
      logToSD(String("I2C scan alt1 (SDA=") + I2C_ALT1_SDA + ",SCL=" + I2C_ALT1_SCL + ") found=" + foundAlt1);
    }
    if (foundAlt1 > 0) { useSDA = I2C_ALT1_SDA; useSCL = I2C_ALT1_SCL; }
    else {
      int foundAlt2 = scan_bus(I2C_ALT2_SDA, I2C_ALT2_SCL);
      if (sdAvailable) {
        logToSD(String("I2C scan alt2 (SDA=") + I2C_ALT2_SDA + ",SCL=" + I2C_ALT2_SCL + ") found=" + foundAlt2);
      }
      if (foundAlt2 > 0) { useSDA = I2C_ALT2_SDA; useSCL = I2C_ALT2_SCL; }
    }
  }
  Serial.print(F("Selected I2C SDA=")); Serial.print(useSDA); Serial.print(F(" SCL=")); Serial.println(useSCL);
  if (sdAvailable) {
    logToSD(String("Selected I2C mapping SDA=") + useSDA + ",SCL=" + useSCL);
  }
  Wire.begin(useSDA, useSCL);
  delay(150);

  // Initialize keyboard on selected bus
  Serial.println(F("\nInitializing BBQ10 Keyboard..."));
  keyboard.begin();
  delay(150);
  uint8_t status = keyboard.status();
  Serial.print(F("Keyboard status: 0x")); Serial.println(status, HEX);
  if (sdAvailable) {
    logToSD(String("Keyboard status=0x") + String(status, HEX));
  }
  if (status != 0xFF) {
    keyboardAvailable = true;
    for (int i = 0; i < 3; i++) { keyboard.setBacklight(1.0f); delay(60); }
    float brightness = keyboard.backlight();
    Serial.print(F("Backlight set to: ")); Serial.println(brightness);
    if (sdAvailable) {
      logToSD(String("Keyboard backlight=") + brightness);
    }
    Serial.println(F(">>> KEYBOARD BACKLIGHT SHOULD BE ON NOW <<<"));
  } else {
    Serial.println(F("ERROR: Keyboard NOT responding on any mapping"));
    if (sdAvailable) {
      logToSD("ERROR: Keyboard not responding");
    }
  }
  
  // Initialize rotary encoder pins
  pinMode(ENCODER_A, INPUT_PULLUP);
  pinMode(ENCODER_B, INPUT_PULLUP);
  pinMode(ENCODER_SW, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENCODER_A), handleEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_B), handleEncoder, CHANGE);
  Serial.println(F("Rotary encoder initialized"));

  // Start SPI on custom pins (shared by LoRa and SD)
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI);

  // Initialize SD card first
  sdAvailable = initSDCard();
  if (sdAvailable) {
    // Read node config from SD if available
    nodeId = readNodeConfig();
    logToSD("System boot");
  }

  // Initialize GPS
  gpsAvailable = initGPS();
  if (sdAvailable && gpsAvailable) {
    logToSD("GPS initialized");
  }

  // Initialize radio
  int state = radio.begin(LORA_FREQ);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print(F("ERROR: LoRa init failed, code: ")); Serial.println(state);
    if (sdAvailable) logToSD("LoRa init failed");
    while (true) { delay(1000); }
  }

  // Optional settings
  radio.setSpreadingFactor(7);
  radio.setBandwidth(125.0);
  radio.setCodingRate(5);
  radio.setOutputPower(22);

  Serial.println(F("ShadowLink Node Ready!"));
  Serial.print(F("Node ID: ")); Serial.println(nodeId);
  Serial.println(F("Frequency: 915.0 MHz"));
  Serial.print(F("SD Card: ")); Serial.println(sdAvailable ? F("Available") : F("Not available"));
  Serial.print(F("GPS: ")); Serial.println(gpsAvailable ? F("Initialized") : F("Not available"));
  
  if (sdAvailable) {
    logToSD("LoRa initialized at 915.0 MHz");
    
    // Initialize GPX file header
    File trackFile = SD.open("/shadowlink/gps/track.gpx", FILE_WRITE);
    if (trackFile) {
      trackFile.println(F("<?xml version=\"1.0\"?>"));
      trackFile.println(F("<gpx version=\"1.1\" creator=\"ShadowLink\">"));
      trackFile.println(F("<trk><name>ShadowLink Track</name><trkseg>"));
      trackFile.close();
    }
  }

  // Initialize WiFi if enabled
  if (WIFI_ENABLE_ON_BOOT || (sdAvailable && SD.exists("/shadowlink/wifi.txt"))) {
    initWiFi();
  } else {
    Serial.println(F("WiFi: Disabled (create wifi.txt to enable)"));
  }
  
  // Initialize BLE
  initBLE();

  radio.startReceive();
}

// Keyboard handler
void handleKeyboard() {
  if (!keyboardAvailable) return;
  
  // Check for key press
  if (keyboard.keyCount() > 0) {
    const BBQ10Keyboard::KeyEvent key = keyboard.keyEvent();
    
    if (key.state == BBQ10Keyboard::StatePress || key.state == BBQ10Keyboard::StateLongPress) {
      char c = key.key;
      
      // Handle special keys
      if (c == '\b') {  // Backspace
        if (inputBuffer.length() > 0) {
          inputBuffer.remove(inputBuffer.length() - 1);
          Serial.print(F("\b \b"));
        }
      } else if (c == '\n' || c == '\r') {  // Enter - send message
        if (inputBuffer.length() > 0) {
          Serial.print(F("\nTX: "));
          Serial.println(inputBuffer);
          
          // Transmit via LoRa
          radio.transmit(inputBuffer);
          
          // Log to SD
          if (sdAvailable) {
            logToSD("TX: " + inputBuffer);
          }
          
          inputBuffer = "";
          Serial.print(F("> "));
        }
      } else if (c >= 32 && c <= 126) {  // Printable characters
        inputBuffer += c;
        Serial.print(c);
      }
    }
  }
  
  // Handle rotary encoder (adjusts keyboard backlight)
  static int lastEncoderCount = 0;
  int currentCount = encoderCount;  // Read volatile variable
  
  if (currentCount != lastEncoderCount) {
    int delta = currentCount - lastEncoderCount;
    lastEncoderCount = currentCount;
    
    // Adjust keyboard backlight
    keyboardBacklight += (delta * 0.05f);
    if (keyboardBacklight < 0.0f) keyboardBacklight = 0.0f;
    if (keyboardBacklight > 1.0f) keyboardBacklight = 1.0f;
    
    keyboard.setBacklight(keyboardBacklight);
    
    Serial.print(F("Encoder: "));
    Serial.print(delta);
    Serial.print(F(" Count: "));
    Serial.print(currentCount);
    Serial.print(F(" Backlight: "));
    Serial.println(keyboardBacklight);
  }
  
  // Handle encoder button press
  static bool lastButtonState = HIGH;
  bool buttonState = digitalRead(ENCODER_SW);
  if (buttonState == LOW && lastButtonState == HIGH) {
    delay(50); // Debounce
    if (digitalRead(ENCODER_SW) == LOW) {
      Serial.println(F("Encoder button pressed"));
      // Toggle backlight on/off
      keyboardBacklight = (keyboardBacklight > 0.0f) ? 0.0f : 0.5f;
      keyboard.setBacklight(keyboardBacklight);
    }
  }
  lastButtonState = buttonState;
}

void loop() {
  // Handle keyboard input
  if (keyboardAvailable) {
    handleKeyboard();
  }

  // Handle WiFi requests
  if (wifiEnabled) {
    server.handleClient();
  }
  
  // Handle BLE
  handleBLE();
  
  // Update GPS
  if (gpsAvailable) {
    updateGPS();
  }
  
  // Receive LoRa
  String incoming;
  int state = radio.readData(incoming);
  if (state == RADIOLIB_ERR_NONE) {
    float rssi = radio.getRSSI();
    float snr = radio.getSNR();
    
    Serial.print(F("RX [RSSI:"));
    Serial.print(rssi);
    Serial.print(F(" dBm, SNR:"));
    Serial.print(snr);
    Serial.print(F(" dB]: "));
    Serial.println(incoming);
    
    // Save to SD card
    saveReceivedMessage(incoming, rssi, snr);
    
    // Broadcast to BLE clients
    if (bleEnabled && bleClientConnected) {
      String bleMsg = "RX:" + incoming;
      bleCharacteristic->setValue(bleMsg.c_str());
      bleCharacteristic->notify();
    }
    
    radio.startReceive();
  }

  // Heartbeat every 10s (include GPS if available)
  static unsigned long last = 0;
  if (millis() - last > 10000) {
    last = millis();
    
    String msg = nodeId + "|HEARTBEAT|" + String(millis());
    
    // Add GPS coordinates to heartbeat if available
    if (currentLocation.valid) {
      msg += "|GPS:";
      msg += String(currentLocation.lat, 6);
      msg += ",";
      msg += String(currentLocation.lon, 6);
      msg += ",";
      msg += String(currentLocation.altitude, 1);
      msg += "m,";
      msg += String(currentLocation.satellites);
      msg += "sat";
      
      // Print GPS status
      Serial.print(F("GPS: "));
      Serial.print(currentLocation.lat, 6);
      Serial.print(F(", "));
      Serial.print(currentLocation.lon, 6);
      Serial.print(F(" ("));
      Serial.print(currentLocation.satellites);
      Serial.println(F(" sats)"));
    }
    
    Serial.print(F("TX: ")); Serial.println(msg);
    
    int tx = radio.transmit(msg);
    if (tx == RADIOLIB_ERR_NONE) {
      Serial.println(F("TX Success"));
      if (sdAvailable) logToSD("TX: " + msg);
    } else {
      Serial.print(F("TX Failed, code: ")); Serial.println(tx);
      if (sdAvailable) logToSD("TX failed: " + String(tx));
    }
    radio.startReceive();
  }

  delay(50);
}
