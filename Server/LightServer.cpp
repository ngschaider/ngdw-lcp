#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include "../Network/OS_depend.h"
#include "LightProgram.hpp"
#include "LightServer.hpp"
#include "ServerCallbackHandler.h"

const void LightServer::registerCommand(std::string messageType, CommandHandler command) {
	if (this->commands.count(messageType) > 0) throw std::invalid_argument(__FUNCSIG__);

	this->commands[messageType] = command;
}

const CommandHandler LightServer::getCommandHandler(std::string messageType) {
	CommandHandler handler = this->commands[messageType];

	return handler;
}


std::shared_ptr<LightProgram> LightServer::getProgram(size_t number) {
	auto programIterator = std::find_if(this->programs.begin(), this->programs.end(), [number](std::shared_ptr<LightProgram> program) -> bool {
		return program.get()->number == number;
		});

	if (programIterator != this->programs.end()) {
		return *programIterator;
	}

	std::shared_ptr<LightProgram> program = std::make_shared<LightProgram>(number);
	this->programs.push_back(program);

	return program;
}

LightServer::LightServer() : communication(std::shared_ptr<ServerCallbackHandler>(&this->serverCallbackHandler)) {
	this->serverCallbackHandler.SetCommunicationLayer(&this->communication);
}

LightServer::~LightServer() {
	this->communication.Deactivate();
}

void LightServer::exec(uint16_t serverPort) {
	this->communication.Activate(serverPort);
	std::cout << "Server started at port " << serverPort << std::endl;

	while (true) {
		// wait some time - msecs
		OS_Sleep(100);

		// check for answers
		while (this->communication.IsMessagePending())
			this->communication.ProcessMessage();
	}
}