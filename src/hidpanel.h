#pragma once

#include <WebServer.h>

namespace xenovoid {
namespace hidpanel {

// Регистрирует HTTP-маршруты /hid, /hid/create, /hid/action
void setup(WebServer &server);

// Для отладки/мониторинга
bool isRunning();
bool isClientConnected();

}  // namespace hidpanel
}  // namespace xenovoid

