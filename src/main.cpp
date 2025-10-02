#include <Arduino.h>
#include <SevSeg.h>

SevSeg sevSeg;
constexpr double soundSpeed = 340.29;
int num = 0;

void pulseOut(const int pin, const int us)
{
    digitalWrite(pin, LOW);
    delayMicroseconds(2);
    digitalWrite(pin, HIGH);
    delayMicroseconds(us);
    digitalWrite(pin, LOW);
}

void setup() {
    constexpr bool resistorsOnSegments = false;
    constexpr bool leadingZeros = false;
    constexpr bool disableDecPoint = true;
    constexpr bool updateWithDelays = false;
    // D4, D3, D2, D1
    constexpr byte digitPins[] = {14, 32, 15, 33};
    constexpr byte segmentPins[] = {27, 13, 5, 7, 21, 20, 8, 19};
    constexpr byte numDigits = 4;
    constexpr byte hardwareConfig = COMMON_ANODE;

    sevSeg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments, updateWithDelays, leadingZeros, disableDecPoint);
    sevSeg.setBrightness(100);
    Serial.begin(9600);
}

void loop() {
    // sevSeg.setNumber((num / 100000) % 10000, 0, true);
    // sevSeg.refreshDisplay();
    // num++;

    pulseOut(25, 10);
    const unsigned long length = pulseIn(34, HIGH, 3000);
    const double distance = (length * 1000.0 * soundSpeed) / 2;
    Serial.println(distance);
    delay(100);
}