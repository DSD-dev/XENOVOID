#pragma once

#include <Arduino.h>

namespace xenovoid {
namespace bruteforce {

void setupAccessPoint();
void registerHttpEndpoints();
void loop();
bool isTestRunning();
void releaseApClientSlot();

}  // namespace bruteforce
}  // namespace xenovoid
