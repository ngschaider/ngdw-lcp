// Server.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <memory>
#include "../Network/Communication.h"
#include "../Network/OS_depend.h"
#include "CommandHandler.hpp"
#include "LightServer.hpp"
#include "ServerCallbackHandler.h"

int main() {
	LightServer& server = LightServer::getInstance();

	std::shared_ptr<Device> device1 = std::make_shared<Device>(1, 1);
	server.addDevice(device1);

	server.exec(1337);
}