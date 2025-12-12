#include <WiFi.h>
#include <WiFiUdp.h> // 【新增】引入UDP库

// WiFi Setup
const char* ssid = "iPhone";
const char* password = "01340134";

// setting of the receiveing end
const char* udpAddress = "172.20.10.2"; // 
const int udpPort = 12345;

// Build UDP 
WiFiUDP udp; 

// EMG setup
const int EMG_INPUT_PIN = 35;
const int DIGITAL_OUTPUT_PIN = 27;
const int THRESHOLD = 1720; 

unsigned long startTime;
bool isFinished = false;

void setup() {
  Serial.begin(115200);
  pinMode(DIGITAL_OUTPUT_PIN, OUTPUT);
  
  // connect to wifi
  WiFi.mode(WIFI_STA);
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  // UDP begins
  udp.begin(udpPort); 
  startTime = millis();
  Serial.println("Start recording for 20 seconds...ky");
}

void loop() {
  static unsigned long startTime = millis();
  static bool isFinished = false;

  // 检查：如果当前时间距离开始时间小于 20秒 (20000毫秒)，则正常运行
  if (millis() - startTime < 20000) {

    // read the signal
    int sensorValue = analogRead(EMG_INPUT_PIN);
   // Serial.println(sensorValue);

    // send the signal to Computer
    udp.beginPacket(udpAddress, udpPort);
    udp.print(sensorValue);
    udp.endPacket();

    // LED 
    if (sensorValue > THRESHOLD) {
      digitalWrite(DIGITAL_OUTPUT_PIN, HIGH);
    } else {
      digitalWrite(DIGITAL_OUTPUT_PIN, LOW);
    }

    // we have to delay to avoid packet loss
    delay(30);

  } else {
    // --- after 20 seconds ---
    
    if (!isFinished) {
      Serial.println("Recording finished (20s). Stopped.");
      digitalWrite(DIGITAL_OUTPUT_PIN, LOW); // 强制熄灭 LED
      isFinished = true;
    }

    delay(30);
  }
}