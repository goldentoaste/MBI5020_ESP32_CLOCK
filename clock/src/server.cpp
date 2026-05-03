/*
  Example from WiFi > WiFiScan
  Complete details at https://RandomNerdTutorials.com/esp32-useful-wi-fi-functions-arduino/
*/

#include "server.h"
#include "env.h"

WebServer server(80); // default http port

ClockServer::ClockServer()
{
    initServer();
    initEndpoints();
    begin();

    controller.setTime(2, 2, 2); // initialize clock to 00:00:00
}

void ClockServer::healthCheck()
{
    Serial.println("Health check endpoint.");
    // A minimal HTML page
    String html = "<html><body>";
    html += "<h1>ESP32 Clock Connection: OK</h1>";
    html += "<p>The mDNS responder is working!</p>";
    html += "<p>Time since boot: " + String(millis() / 1000) + " seconds</p>";
    html += "</body></html>";

    server.send(200, "text/html", html);
}

void ClockServer::handleTimeUpdate()
{
    if (!server.hasArg("plain"))
    {
        server.send(400, "text/plain", "Bad Request: Missing body");
        return;
    }

    String rawBody = server.arg("plain");
    uint8_t bytes[6]; // only read first 6 bytes and treat them as hours, minutes, seconds, in reverse

    sscanf(rawBody.c_str(), "%hhu,%hhu,%hhu,%hhu,%hhu,%hhu", &bytes[0], &bytes[1], &bytes[2], &bytes[3], &bytes[4], &bytes[5]);

    String res = "";
    for (int i = 0; i < 6; i++)
    {
        res += String(bytes[i], BIN) + ", ";
    }

    controller.writeBytes(bytes, 6);

    server.send(200, "text/plain", "Time updated successfully, received data: " + res);
}
void ClockServer::handleNotFound()
{
    server.send(404, "text/plain", "Not Found");
}
void ClockServer::initEndpoints()
{
    server.enableCORS();

    // Define the Web Server routes
    server.on("/health", [this]()
              { this->healthCheck(); });

    server.on("/update", HTTP_OPTIONS, []()
              {
                  server.send(204); // 204 No Content is standard for preflight responses
              });

    server.on("/update", HTTP_POST, [this]()
              { this->handleTimeUpdate(); });

    server.onNotFound([this]()
                      { this->handleNotFound(); });
}

void ClockServer::begin()
{
    // Start the server
    server.begin();
    Serial.println("HTTP server started");

    // Start the mDNS responder
    if (!MDNS.begin("clock"))
    {
        Serial.println("Error setting up MDNS responder!");
    }
    else
    {
        MDNS.addService("_http", "_tcp", 80);
        Serial.println("mDNS responder started: http://clock.local");
    }
}

void ClockServer::initServer()
{
    Serial.begin(115200);

    // Set WiFi to station mode and disconnect from an AP if it was previously connected
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);

    Serial.println("Setup done");

    // connect to wifi
    WiFi.begin(SSID, PASSWORD);

    // wait for connection finish
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nConnected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
}

void ClockServer::serve()
{
    server.handleClient();
}