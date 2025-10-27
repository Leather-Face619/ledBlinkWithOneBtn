#include <WiFi.h>
#include <WiFi.h>
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"



const char* ssid = "TENDA FACULTY";
const char* password = "msme@chn85";

const int ledPin = 22;
WiFiServer server(80);
bool ledState = false;  // Track LED state

// --- HTML Template (updated for single toggle button) ---
String getWebpage() {
  String buttonColor = ledState ? "#2ecc71" : "#e74c3c"; // Green if ON, Red if OFF
  String buttonText = ledState ? "LED ON" : "LED OFF";

  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
    <head>
      <title>ESP32 LED Control</title>
      <style>
        body {
          font-family: Arial, sans-serif;
          background-color: #f4f7f9;
          text-align: center;
          padding-top: 100px;
        }
        button {
          font-size: 1.8em;
          padding: 20px 50px;
          border: none;
          border-radius: 10px;
          color: white;
          cursor: pointer;
          transition: background-color 0.3s, transform 0.2s;
        }
        button:hover {
          transform: scale(1.05);
        }
      </style>
    </head>
    <body>
      <h2>ESP32 LED Toggle Control</h2>
      <a href="/toggle">
        <button style="background-color: )rawliteral" + buttonColor + R"rawliteral(;">)rawliteral" + buttonText + R"rawliteral(</button>
      </a>
    </body>
  </html>
  )rawliteral";

  return html;
}

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); // Disable brownout for testing
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client connected");
    String request = client.readStringUntil('\r');
    Serial.println(request);
    client.flush();

    // --- Toggle LED ---
    if (request.indexOf("/toggle") != -1) {
      ledState = !ledState;
      digitalWrite(ledPin, ledState ? HIGH : LOW);
    }

    // --- Send HTML Page ---
    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html");
    client.println();
    client.print(getWebpage());
    client.println();

    client.stop();
    delay(50);
    Serial.println("Client disconnected");
  }
}
