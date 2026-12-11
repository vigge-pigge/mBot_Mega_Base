#include "StatusLEDs.hpp"

namespace {
const unsigned long RAINBOW_PERIOD_MS = 6000UL;
const unsigned long RAINBOW_UPDATE_INTERVAL_MS = 30UL;
const uint16_t RAINBOW_HUE_STEPS = 1536;
const unsigned long IDLE_BREATH_PERIOD_MS = 5000UL;
const unsigned long IDLE_UPDATE_INTERVAL_MS = 30UL;

void hueToRgb(uint16_t hue, uint8_t& r, uint8_t& g, uint8_t& b) {
    const uint8_t offset = hue % 256;

    switch (hue / 256) {
        case 0:
            r = 255; g = offset; b = 0;
            break;
        case 1:
            r = 255 - offset; g = 255; b = 0;
            break;
        case 2:
            r = 0; g = 255; b = offset;
            break;
        case 3:
            r = 0; g = 255 - offset; b = 255;
            break;
        case 4:
            r = offset; g = 0; b = 255;
            break;
        default:
            r = 255; g = 0; b = 255 - offset;
            break;
    }
}
}

StatusLEDs::StatusLEDs(uint8_t pinLeft, uint8_t pinRight, uint8_t ledsPerModule)
    : ledLeft(0, ledsPerModule), ledRight(0, ledsPerModule),
      pinLeft(pinLeft), pinRight(pinRight),
      drivingAnimationActive(false), drivingAnimationNeedsUpdate(false),
      drivingAnimationStartedAt(0), lastDrivingAnimationUpdate(0),
      idleAnimationActive(false), idleAnimationNeedsUpdate(false),
      idleAnimationStartedAt(0), lastIdleAnimationUpdate(0) {}

void StatusLEDs::begin() {
    ledLeft.setpin(pinLeft);
    ledRight.setpin(pinRight);
    clear();
}

void StatusLEDs::setLeftColor(uint8_t r, uint8_t g, uint8_t b) {
    ledLeft.setColor(0, r, g, b);
    ledLeft.show();
}

void StatusLEDs::setRightColor(uint8_t r, uint8_t g, uint8_t b) {
    ledRight.setColor(0, r, g, b);
    ledRight.show();
}

void StatusLEDs::setColor(uint8_t r, uint8_t g, uint8_t b) {
    setLeftColor(r, g, b);
    setRightColor(r, g, b);
}

void StatusLEDs::clear() {
    stopDrivingAnimation();
    stopIdleAnimation();
    setColor(0, 0, 0);
}

void StatusLEDs::stopDrivingAnimation() {
    drivingAnimationActive = false;
    drivingAnimationNeedsUpdate = false;
}

void StatusLEDs::stopIdleAnimation() {
    idleAnimationActive = false;
    idleAnimationNeedsUpdate = false;
}

void StatusLEDs::showCrash() {
    stopDrivingAnimation();
    stopIdleAnimation();
    setColor(255, 0, 0); // Röd
}

void StatusLEDs::showCrashLeft() {
    stopDrivingAnimation();
    stopIdleAnimation();
    setLeftColor(255, 0, 0);  // Röd
    setRightColor(0, 0, 0);   // Avstängd
}

void StatusLEDs::showCrashRight() {
    stopDrivingAnimation();
    stopIdleAnimation();
    setLeftColor(0, 0, 0);    // Avstängd
    setRightColor(255, 0, 0); // Röd
}

void StatusLEDs::showDriving() {
    stopIdleAnimation();
    if (!drivingAnimationActive) {
        drivingAnimationActive = true;
        drivingAnimationNeedsUpdate = true;
        drivingAnimationStartedAt = millis();
    }
}

void StatusLEDs::updateDrivingAnimation() {
    if (!drivingAnimationActive) return;

    const unsigned long now = millis();
    if (!drivingAnimationNeedsUpdate
        && now - lastDrivingAnimationUpdate < RAINBOW_UPDATE_INTERVAL_MS) {
        return;
    }

    drivingAnimationNeedsUpdate = false;
    lastDrivingAnimationUpdate = now;

    const unsigned long elapsed = (now - drivingAnimationStartedAt) % RAINBOW_PERIOD_MS;
    const uint16_t hue = (elapsed * RAINBOW_HUE_STEPS) / RAINBOW_PERIOD_MS;

    uint8_t r;
    uint8_t g;
    uint8_t b;
    hueToRgb(hue, r, g, b);
    setColor(r, g, b);
}

void StatusLEDs::showIdle() {
    stopDrivingAnimation();
    if (!idleAnimationActive) {
        idleAnimationActive = true;
        idleAnimationNeedsUpdate = true;
        idleAnimationStartedAt = millis();
    }
}

void StatusLEDs::updateIdleAnimation() {
    if (!idleAnimationActive) return;

    const unsigned long now = millis();
    if (!idleAnimationNeedsUpdate
        && now - lastIdleAnimationUpdate < IDLE_UPDATE_INTERVAL_MS) {
        return;
    }

    idleAnimationNeedsUpdate = false;
    lastIdleAnimationUpdate = now;

    const unsigned long elapsed = (now - idleAnimationStartedAt) % IDLE_BREATH_PERIOD_MS;
    const unsigned long halfPeriod = IDLE_BREATH_PERIOD_MS / 2;
    const uint8_t phase = elapsed < halfPeriod
        ? (elapsed * 255UL) / halfPeriod
        : ((IDLE_BREATH_PERIOD_MS - elapsed) * 255UL) / halfPeriod;
    const uint32_t phaseSquared = static_cast<uint32_t>(phase) * phase;
    const uint32_t easedPhase = phaseSquared * (765UL - 2UL * phase) / 65025UL;
    const uint8_t green = 5 + (easedPhase * 55UL) / 255UL;
    const uint8_t blue = 8 + (easedPhase * 72UL) / 255UL;

    setColor(0, green, blue);
}

void StatusLEDs::showProximityAlert() {
    stopDrivingAnimation();
    stopIdleAnimation();
    setColor(255, 255, 0); // Gul
}

void StatusLEDs::showProximityAlertLeft() {
    stopDrivingAnimation();
    stopIdleAnimation();
    setLeftColor(255, 255, 0); // Gul
    setRightColor(0, 0, 0);    // Avstängd
}

void StatusLEDs::showProximityAlertRight() {
    stopDrivingAnimation();
    stopIdleAnimation();
    setLeftColor(0, 0, 0);     // Avstängd
    setRightColor(255, 255, 0); // Gul
}
