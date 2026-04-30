#include "clockController.h"

void ClockController::pinSetup()
{
    pinMode(CLK, OUTPUT);
    pinMode(SDI, OUTPUT);
    pinMode(LE, OUTPUT);
    pinMode(OE, OUTPUT);

    digitalWrite(CLK, LOW);
    digitalWrite(LE, LOW);
    digitalWrite(OE, LOW);
}

void ClockController::setTime(int hours, int minutes, int seconds)
{
    uint8_t buffer[6] = {1, 1, 1, 1, 1, 1};

    // buffer[0] = numbers[seconds % 10];
    // buffer[1] = numbers[seconds / 10];
    // buffer[2] = numbers[minutes % 10];
    // buffer[3] = numbers[minutes / 10];
    // buffer[4] = numbers[hours % 10];
    // buffer[5] = numbers[hours / 10];

    this->writeBytes(buffer, 6);
}

void ClockController::writeBytes(const uint8_t *bytesData, int n)
{
    // data[n - 1] is the most significant digit
    // we write start with the most significant byte

    for (int i = n - 1; i > -1; i--)
    {
        const uint8_t byte = bytesData[i];
        for (int b = 7; b > -1; b--)
        {
            digitalWrite(SDI, (byte >> b) & 1);

            digitalWrite(CLK, HIGH);
            delayMicroseconds(1);
            digitalWrite(CLK, LOW);
            delayMicroseconds(1);
        }
    }

    // done!
    digitalWrite(LE, HIGH);
    delayMicroseconds(1);
    digitalWrite(LE, LOW);
}

void cycleSegment(ClockController &controller)
{

    static int digitIdx = 0;
    static int segIdx = 0;

    if (segIdx == 9)
    {
        segIdx = 0;
        digitIdx += 1;
    }

    if (digitIdx == 6)
    {
        digitIdx = 0;
        segIdx = 0;
    }

    uint8_t buffer[6] = {};

    buffer[digitIdx] = numbers[segIdx];
    segIdx += 1;

    controller.writeBytes(buffer, 6);

    delay(CYCLE_TIME);
}

/**
** DA PLAN **
+ LE, OE, CLK wire in parallel, all 3 controller is syncronizd.


+ Batch all 6 digits into a single func call, taking in the time as a param, somehow.
+ set OE to LOW to display, set OE to HIGH to hide. (Use this to flicker)
+ set LE to LOW
+ every 2 digits requires 1 call of the following.
  - find the 2 digits, treat them as binary, 01100011 10110111
  - for every bit (starting from most significant)
    * write bit to serial
    * sleep (50 ns)
    * set CLK to HIGH
    * sleep
    * set CLK to LOW
  - repeat until all 6 digits are consumed
* Flip LE to HIGH (move from shift reg to display OUTPUT pins)
* Flip LE to low.
*/
