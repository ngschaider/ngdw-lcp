#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include "../Network/OS_depend.h"
#include "LightProgram.hpp"
#include "LightServer.hpp"
#include "ServerCallbackHandler.h"
#include "Device.hpp"

DmxDllAccess& LightServer::getDmx() {
	return this->dmx;
}

const std::vector<std::shared_ptr<Device>> LightServer::getDevices() {
	return this->devices;
}

std::shared_ptr<Device> LightServer::getDeviceByNumber(unsigned int deviceNumber) {
	auto it = std::find_if(this->devices.begin(), this->devices.end(), [deviceNumber](std::shared_ptr<Device> device) -> bool {
		return device->getDeviceNumber() == deviceNumber;
		});

	if (it == this->devices.end()) return nullptr;
	return *it;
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

void LightServer::addDevice(std::shared_ptr<Device> device) {
	this->devices.push_back(device);
}

LightServer::LightServer() : communication(std::shared_ptr<ServerCallbackHandler>(&this->serverCallbackHandler)) {
	this->serverCallbackHandler.SetCommunicationLayer(&this->communication);

	this->dmx.Init();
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