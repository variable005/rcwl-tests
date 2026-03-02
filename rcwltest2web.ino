#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#define SENSOR_PIN 14
const char* ssid = "ssid";
const char* password = "pswd";

ESP8266WebServer server(80);

bool motionState = false;
unsigned long lastMotionTime = 0;
int detectionCount = 0;

String getHTML() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>Motion Intelligence Node</title>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body {
  font-family: Arial;
  text-align: center;
  background: #0f172a;
  color: white;
}
.card {
  background: #1e293b;
  padding: 20px;
  margin: 20px;
  border-radius: 10px;
}
.status {
  font-size: 2em;
}
.active { color: #22c55e; }
.inactive { color: #ef4444; }
</style>
</head>
<body>

<h1>ESP8266 Motion Intelligence</h1>

<div class="card">
<div>Status:</div>
<div class="status" id="status">Loading...</div>
</div>

<div class="card">
<div>Total Detections:</div>
<div id="count">0</div>
</div>

<div class="card">
<div>Last Motion:</div>
<div id="last">0</div>
</div>

<script>
setInterval(() => {
 fetch("/data")
 .then(res => res.json())
 .then(data => {
   document.getElementById("status").innerHTML =
     data.motion ? "<span class='active'>ACTIVE</span>" :
                   "<span class='inactive'>IDLE</span>";

   document.getElementById("count").innerText = data.count;
   document.getElementById("last").innerText = data.last + " sec ago";
 });
}, 500);
</script>

</body>
</html>
)rawliteral";

  return html;
}

void handleRoot() {
  server.send(200, "text/html", getHTML());
}

void handleData() {
  unsigned long secondsAgo = (millis() - lastMotionTime) / 1000;

  String json = "{";
  json += "\"motion\":" + String(motionState ? "true" : "false") + ",";
  json += "\"count\":" + String(detectionCount) + ",";
  json += "\"last\":" + String(secondsAgo);
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {

  Serial.begin(115200);
  pinMode(SENSOR_PIN, INPUT);

  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();
}

void loop() {

  bool currentState = digitalRead(SENSOR_PIN);

  if(currentState == HIGH && motionState == false) {
    motionState = true;
    detectionCount++;
    lastMotionTime = millis();
  }

  if(currentState == LOW) {
    motionState = false;
  }

  server.handleClient();
}
