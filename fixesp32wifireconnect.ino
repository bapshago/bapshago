#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

const char* ssid = "ESP32-AP";       // change to your AP name
const char* password = "12345678";   // change to your AP password

WebServer server(80);
DNSServer dnsServer;
const byte DNS_PORT = 53;

void setup() {
  Serial.begin(115200);

  // Start AP
  WiFi.softAP(ssid, password);
  IPAddress apIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(apIP);

  // Redirect all DNS requests to the ESP32 (captive portal style)
  dnsServer.start(DNS_PORT, "*", apIP);

  // --- Connectivity check handlers (prevents "no internet" flag) ---
  server.on("/generate_204", HTTP_GET, []() {
    server.send(204, "", "");
  });
  server.on("/gen_204", HTTP_GET, []() {
    server.send(204, "", "");
  });
  server.on("/connecttest.txt", HTTP_GET, []() {
    server.send(200, "text/plain", "Microsoft Connect Test");
  });
  server.on("/ncsi.txt", HTTP_GET, []() {
    server.send(200, "text/plain", "Microsoft NCSI");
  });
  server.on("/hotspot-detect.html", HTTP_GET, []() {
    server.send(200, "text/html", "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>");
  });

  // --- Your actual routes go here ---
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", "<h1>ESP32 Web Server</h1>");
  });

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}
