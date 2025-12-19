#pragma once

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "../Network/Communication.h"
#include "Client.hpp"
#include "LightProgram.hpp"
#include "ServerCallbackHandler.h"
#include "Device.hpp"
#include <cstdint>

class LightServer {
public:
	// Singleton-pattern for easy access to the instance across the application.
	static LightServer& getInstance() {
		static LightServer instance;
		return instance;
	}
	virtual ~LightServer();

	// Delete these so we can not accidentally create copies of our singleton
	LightServer(LightServer const&) = delete;
	void operator=(LightServer const&) = delete;

	std::shared_ptr<LightProgram> getProgram(size_t number);

	/**
	* Listens to the specified port and starts an event loop processing incoming messages.
	* Incoming messages are handled by ServerCallbackHandler.
	**/
	void exec(uint16_t);

	DmxDllAccess& getDmx();

	void addDevice(std::shared_ptr<Device>);
	std::shared_ptr<Device> getDeviceByNumber(unsigned int);

	const std::vector<std::shared_ptr<Device>> getDevices();
protected:
	ServerCallbackHandler serverCallbackHandler;
	std::shared_ptr<ServerCallbackHandler> serverCbHandler;
	Communication communication;

	std::vector<std::shared_ptr<LightProgram>> programs;
	std::vector<std::shared_ptr<Device>> devices;
private:
	// Make the constructor private so we can not create instances from outside
	LightServer();

	DmxDllAccess dmx;
};