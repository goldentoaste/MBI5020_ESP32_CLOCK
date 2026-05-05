
#include "clockController.h"
#include "server.h"
#include <optional>

ClockServer *clockServer;
ClockController *controller;
void setup()
{
    clockServer = new ClockServer();
    // controller = &ClockController::getInstance();
}

void loop()
{
    clockServer->serve();
    // cycleSegment(*controller);
}