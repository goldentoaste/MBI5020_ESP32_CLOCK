#pragma once
#include "Arduino.h"
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include "clockController.h"

class ClockServer
{

public:
    ClockController &controller = ClockController::getInstance();
    ClockServer();

    void serve();

protected:
    void begin();
    void initEndpoints();
    void initServer();
    void healthCheck();
    void handleTimeUpdate();
    void handleNotFound();
};
