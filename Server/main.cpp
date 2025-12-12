// Server.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <memory>
#include "../Network/Communication.h"
#include "../Network/OS_depend.h"
#include "commands.hpp"
#include "LightServer.hpp"
#include "ServerCallbackHandler.h"

int main() {
	LightServer& server = LightServer::getInstance();
	registerCommands();
	server.exec(1337);
}