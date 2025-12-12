#include <iostream>
#include <string>
#include <vector>
#include "Client.hpp"
#include "LightServer.hpp"
#include "ServerCallbackHandler.h"
#include "utils.hpp"
#include <memory>
#include "ProtocolVersion.hpp"

using namespace std;

ServerCallbackHandler::ServerCallbackHandler() : myComm(nullptr) {
	myDll.Init();
}

ServerCallbackHandler::~ServerCallbackHandler() {
	myDll.ShutDown();
}


void ServerCallbackHandler::NewConnectionCB(const char* hostname) {
	// The client has not selected a protocol version to use.
	Client::version = ProtocolVersion::DEFAULT;

	std::cout << "Client connected: " << hostname << std::endl;
}

void ServerCallbackHandler::ConnectionLost() {
	std::cout << "connection lost" << std::endl;
}

void ServerCallbackHandler::DataReceived(const char* data, unsigned len) {
	std::vector<std::string> parts = split(data, " ");
	if(parts.size() != 1)

	CommandHandler handler = LightServer::getInstance().getCommandHandler(parts[0]);
	

	// TODO: Send response 500 if any of the commands fail.
}
