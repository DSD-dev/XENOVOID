#pragma once

#include <WebServer.h>

namespace xenovoid {
namespace web {

extern WebServer server;

void setupWebServer();
void loop();

}  // namespace web
}  // namespace xenovoid
