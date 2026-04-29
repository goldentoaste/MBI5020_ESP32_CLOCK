/*
  Example from WiFi > WiFiScan
  Complete details at https://RandomNerdTutorials.com/esp32-useful-wi-fi-functions-arduino/
*/

#include "wifidebug.h"
#include "env.h"

WebServer server(80); // default http port

void healthCheck()
{
    // A minimal HTML page
    String html = "<html><body>";
    html += "<h1>ESP32 Clock Connection: OK</h1>";
    html += "<p>The mDNS responder is working!</p>";
    html += "<p>Time since boot: " + String(millis() / 1000) + " seconds</p>";
    html += "</body></html>";

    server.send(200, "text/html", html);
}

void initEndpoints(){
    
}


void initServer()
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

    // Define the Web Server routes
    server.on("/", healthCheck);

    // Start the server
    server.begin();
    Serial.println("HTTP server started");
}

void serve()
{
    server.handleClient();
}