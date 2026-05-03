#pragma once
#include "Arduino.h"

/*
even digits
.--6--.
|     |
5     7
|     |
.--4--.
|     |
3     2
|     |
.--2--.
1 : lower light

odd digits
.--3--.
|     |
2     4
|     |
.--1--.
|     |
8     6
|     |
.--7--.
5: higher light
*/

constexpr int CLK = 18;
constexpr int SDI = 19;
constexpr int LE = 21;
constexpr int OE = 22;

constexpr uint8_t numbers[9] = {
    0b00000000,
    0b00000001,
    0b00000010,
    0b00000100,
    0b00001000,
    0b00010000,
    0b00100000,
    0b01000000,
    0b10000000,
};

constexpr int REFRESH_FREQ = 2;
constexpr int CYCLE_TIME = 1000 / REFRESH_FREQ; // in ms

class ClockController
{
protected:
    // clock shift reg buffer
    uint8_t buffer[6] = {};
    // constructor
    ClockController()
    {
        pinSetup();
    };

public:
    ClockController(const ClockController &) = delete;
    ClockController &operator=(const ClockController &) = delete;

    static ClockController &getInstance()
    {
        static ClockController instance;
        return instance;
    }

    void setTime(int hours, int minutes, int seconds);

    void writeBytes(const uint8_t *bytesData, int n);
    void pinSetup();
};

void cycleSegment(ClockController &controller);