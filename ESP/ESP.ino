#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#define BLYNK_TEMPLATE_ID           "TMPL6dhCBgogw"
#define BLYNK_TEMPLATE_NAME         "Quickstart Template"
#define BLYNK_AUTH_TOKEN            "6WJwzFcVRynRq3liaLJfh8tbf3XfiQLl"
#define BLYNK_PRINT Serial
#include <BlynkSimpleEsp8266.h>

const char* ssid = "REFEAL";          
const char* password = "min856898";   
BlynkTimer timer;

ESP8266WebServer server(80);
String latestData = "{}"; // ข้อมูลล่าสุดที่ได้จาก ATmega328P

void setup() {
  Serial.begin(115200); 
  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected! IP Address: ");
  Serial.println(WiFi.localIP());

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  timer.setInterval(2000L, sendSensorToBlynk);

  server.on("/", []() {
    server.send(200, "text/html; charset=utf-8", createHTML(latestData));
  });

  server.begin();
}

void loop() {
  server.handleClient();
  Blynk.run();         
  timer.run();         

  // รอรับข้อมูลจาก ATmega ผ่าน Serial
  if (Serial.available()) {
    latestData = Serial.readStringUntil('\n'); // อ่านข้อมุล JSON 1 บรรทัด
  }
}

String createHTML(String json) {
  float temp = getValue(json, "temp").toFloat();
  float humi = getValue(json, "humi").toFloat();
  int gas = getValue(json, "gas").toInt();

  bool isDangerous = (gas >= 300) || (temp >= 33.0);
  String status = isDangerous ? "อันตราย" : "ปลอดภัย";
  String statusColor = isDangerous ? "#ff4757" : "#2ed573";
  String statusBg = isDangerous ? "#ffe5e5" : "#e8f5e8";

  String html = "<!DOCTYPE html>";
  html += "<html><head>";
  html += "<meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<meta http-equiv='refresh' content='2'>";
  html += "<title>🌡️ AirWarn</title>";
  
  html += "<style>";
  html += "* { margin: 0; padding: 0; box-sizing: border-box; }";
  html += "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); min-height: 100vh; padding: 20px; }";
  html += ".container { max-width: 800px; margin: 0 auto; background: rgba(255, 255, 255, 0.95); border-radius: 20px; padding: 30px; box-shadow: 0 20px 40px rgba(0,0,0,0.1); backdrop-filter: blur(10px); }";
  html += ".header { text-align: center; margin-bottom: 30px; color: #2c3e50; }";
  html += ".header h1 { font-size: 2.5em; margin-bottom: 10px; background: linear-gradient(45deg, #667eea, #764ba2); -webkit-background-clip: text; -webkit-text-fill-color: transparent; }";
  html += ".timestamp { color: #7f8c8d; font-size: 0.9em; }";
  html += ".sensors-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(250px, 1fr)); gap: 20px; margin-bottom: 30px; }";
  html += ".sensor-card { background: white; border-radius: 15px; padding: 25px; box-shadow: 0 5px 15px rgba(0,0,0,0.08); transition: transform 0.3s ease, box-shadow 0.3s ease; border-left: 5px solid; }";
  html += ".sensor-card:hover { transform: translateY(-5px); box-shadow: 0 10px 30px rgba(0,0,0,0.15); }";
  html += ".temp-card { border-left-color: #e74c3c; }";
  html += ".humidity-card { border-left-color: #3498db; }";
  html += ".gas-card { border-left-color: #f39c12; }";
  html += ".relay-card { border-left-color: #9b59b6; }";
  html += ".sensor-icon { font-size: 2.5em; margin-bottom: 10px; }";
  html += ".sensor-title { font-size: 1.1em; color: #34495e; margin-bottom: 10px; font-weight: 600; }";
  html += ".sensor-value { font-size: 2em; font-weight: bold; color: #2c3e50; margin-bottom: 10px; }";
  html += ".sensor-status { padding: 8px 16px; border-radius: 20px; font-size: 0.9em; font-weight: 600; text-align: center; }";
  html += ".status-normal { background: #d5f4e6; color: #27ae60; }";
  html += ".status-danger { background: #fdeaea; color: #e74c3c; }";
  html += ".status-summary { background: " + statusBg + "; border: 2px solid " + statusColor + "; border-radius: 15px; padding: 25px; text-align: center; margin-top: 20px; }";
  html += ".status-summary h2 { color: " + statusColor + "; font-size: 2em; margin-bottom: 10px; }";
  html += ".status-summary .status-icon { font-size: 3em; margin-bottom: 15px; }";
  html += ".progress-bar { background: #ecf0f1; border-radius: 10px; height: 8px; margin-top: 10px; overflow: hidden; }";
  html += ".progress-fill { height: 100%; border-radius: 10px; transition: width 0.3s ease; }";
  html += ".temp-progress { background: linear-gradient(90deg, #27ae60, #f39c12, #e74c3c); }";
  html += ".gas-progress { background: linear-gradient(90deg, #27ae60, #e74c3c); }";
  html += "@media (max-width: 768px) { .container { padding: 20px; margin: 10px; } .header h1 { font-size: 2em; } .sensors-grid { grid-template-columns: 1fr; } }";
  html += "</style>";
  html += "</head><body>";

  html += "<div class='container'>";
  
  html += "<div class='header'>";
  html += "<h1>🌡️ AirWarn</h1>";
  html += "<div class='timestamp'>อัปเดตอัตโนมัติทุก 2 วินาที</div>";
  html += "</div>";

  html += "<div class='sensors-grid'>";
  
  html += "<div class='sensor-card temp-card'>";
  html += "<div class='sensor-icon'>🌡️</div>";
  html += "<div class='sensor-title'>อุณหภูมิ</div>";
  html += "<div class='sensor-value'>" + String(temp, 1) + " °C</div>";
  html += "<div class='sensor-status " + String(temp >= 33.0 ? "status-danger" : "status-normal") + "'>";
  html += (temp >= 33.0 ? "🔥 อันตราย" : "✅ ปกติ");
  html += "</div>";
  html += "<div class='progress-bar'>";
  float tempPercent = (temp / 50.0) * 100; 
  if (tempPercent > 100) tempPercent = 100;
  html += "<div class='progress-fill temp-progress' style='width: " + String(tempPercent, 0) + "%'></div>";
  html += "</div>";
  html += "</div>";

  html += "<div class='sensor-card humidity-card'>";
  html += "<div class='sensor-icon'>💧</div>";
  html += "<div class='sensor-title'>ความชื้น</div>";
  html += "<div class='sensor-value'>" + String(humi, 1) + " %</div>";
  html += "<div class='sensor-status status-normal'>✅ ปกติ</div>";
  html += "<div class='progress-bar'>";
  html += "<div class='progress-fill' style='background: #3498db; width: " + String(humi, 0) + "%'></div>";
  html += "</div>";
  html += "</div>";

  html += "<div class='sensor-card gas-card'>";
  html += "<div class='sensor-icon'>💨</div>";
  html += "<div class='sensor-title'>ค่าก๊าซ</div>";
  html += "<div class='sensor-value'>" + String(gas) + "</div>";
  html += "<div class='sensor-status " + String(gas >= 300 ? "status-danger" : "status-normal") + "'>";
  html += (gas >= 300 ? "⚠️ อันตราย" : "✅ ปกติ");
  html += "</div>";
  html += "<div class='progress-bar'>";
  float gasPercent = (gas / 1000.0) * 100;
  if (gasPercent > 100) gasPercent = 100;
  html += "<div class='progress-fill gas-progress' style='width: " + String(gasPercent, 0) + "%'></div>";
  html += "</div>";
  html += "</div>";

  html += "<div class='sensor-card relay-card'>";
  html += "<div class='sensor-icon'>🌀</div>";
  html += "<div class='sensor-title'>พัดลม (รีเลย์)</div>";
  html += "<div class='sensor-value'>" + String(isDangerous ? "ON" : "OFF") + "</div>";
  html += "<div class='sensor-status " + String(isDangerous ? "status-danger" : "status-normal") + "'>";
  html += (isDangerous ? "🔄 ทำงาน" : "⏸️ ปิดอยู่");
  html += "</div>";
  html += "</div>";

  html += "</div>"; 

  html += "<div class='status-summary'>";
  html += "<div class='status-icon'>" + String(isDangerous ? "🚨" : "✅") + "</div>";
  html += "<h2>สถานะรวม: " + status + "</h2>";
  if (isDangerous) {
    html += "<p>⚠️ ตรวจพบค่าผิดปกติ กรุณาตรวจสอบทันที!</p>";
  } else {
    html += "<p>🎉 ทุกอย่างทำงานปกติดี</p>";
  }
  html += "</div>";

  html += "</div>";
  html += "</body></html>";

  return html;
}

// ฟังก์ชันช่วยแยกค่าจาก JSON อย่างง่าย
String getValue(String data, String key) {
  int startIndex = data.indexOf("\"" + key + "\":");
  if (startIndex == -1) return "";
  startIndex += key.length() + 3;
  int endIndex = data.indexOf(",", startIndex);
  if (endIndex == -1) endIndex = data.indexOf("}", startIndex);
  return data.substring(startIndex, endIndex);
}

void sendSensorToBlynk() {
  float temp = getValue(latestData, "temp").toFloat();
  float humi = getValue(latestData, "humi").toFloat();
  int gas = getValue(latestData, "gas").toInt();

  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, humi);
  Blynk.virtualWrite(V2, gas);

  bool isDangerous = (gas >= 300) || (temp >= 33.0);
  String status = isDangerous ? "อันตราย" : "ปลอดภัย";
  Blynk.virtualWrite(V3, status);

  String relayStatus = isDangerous ? "เปิด (ทำงาน)" : "ปิดอยู่";
  Blynk.virtualWrite(V4, relayStatus);
}