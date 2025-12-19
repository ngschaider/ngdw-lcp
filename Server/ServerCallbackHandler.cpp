#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include "Client.hpp"
#include "LightServer.hpp"
#include "ServerCallbackHandler.h"
#include "utils.hpp"
#include <memory>
#include "ProtocolVersion.hpp"
#include "CommandHandler.hpp"

using namespace std;

ServerCallbackHandler::ServerCallbackHandler() : myComm(nullptr) {
	myDll.Init();
}

ServerCallbackHandler::~ServerCallbackHandler() {
	myDll.ShutDown();
}


void ServerCallbackHandler::NewConnectionCB(const char* hostname) {
	// The client has not selected a protocol version to use.
	Client::version = 0;

	std::cout << "Client connected: " << hostname << std::endl;
}

void ServerCallbackHandler::ConnectionLost() {
	std::cout << "connection lost" << std::endl;
}

void ServerCallbackHandler::DataReceived(const char* data, unsigned len) {
	cout << "Data received: " << string(data, len) << std::endl;

	std::vector<std::string> parts = split(data, " ");

	std::vector<std::string> args;
	if (parts.size() > 1) {
		args = std::vector<std::string>(parts.begin() + 1, parts.end());
	}

	try {
		if (parts[0] == "PING") {
			CommandHandler::ping(*this->myComm, args);
		}
		else if (parts[0] == "GET_VERSIONS") {
			CommandHandler::getVersions(*this->myComm, args);
		}
		else if (parts[0] == "USE_VERSION") {
			CommandHandler::useVersion(*this->myComm, args);
		}
		else if (parts[0] == "GET_DEVICES") {
			CommandHandler::getDevices(*this->myComm, args);
		}
		else if (parts[0] == "SET_RED") {
			CommandHandler::setRed(*this->myComm, args);
		}
		else if (parts[0] == "SET_GREEN") {
			CommandHandler::setGreen(*this->myComm, args);
		}
		else if (parts[0] == "SET_BLUE") {
			CommandHandler::setBlue(*this->myComm, args);
		}
		else if (parts[0] == "SET_WHITE") {
			CommandHandler::setWhite(*this->myComm, args);
		}
		else if (parts[0] == "SET_COLOR") {
			CommandHandler::setColor(*this->myComm, args);
		}
		else if (parts[0] == "GET_COLOR") {
			CommandHandler::getColor(*this->myComm, args);
		}
		else if (parts[0] == "START_TRANSITION") {
			CommandHandler::startTransition(*this->myComm, args);
		}
		else if (parts[0] == "GET_TRANSITION_INFO") {
			CommandHandler::getTransitionInfo(*this->myComm, args);
		}
		else if (parts[0] == "PROG_CLEAR") {
			CommandHandler::progClear(*this->myComm, args);
		}
		else if (parts[0] == "PROG_ADD_LINE") {
			CommandHandler::progAddLine(*this->myComm, args);
		}
		else if (parts[0] == "GET_PROG_NUM_LINES") {
			CommandHandler::getProgNumLines(*this->myComm, args);
		}
		else if (parts[0] == "GET_PROG_LINE") {
			CommandHandler::getProgLine(*this->myComm, args);
		}
		else {
			sendStatus(*this->myComm, 500);
		}

	}
	catch (std::exception e) {
		sendStatus(*this->myComm, 500);
	}

}
