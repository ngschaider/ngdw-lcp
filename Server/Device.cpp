#include <tuple>
#include "Device.hpp"
#include "LightServer.hpp"
#include "DmxDllAccess.h"

Device::Device(unsigned int deviceNumber, unsigned int channel) : 
	deviceNumber(deviceNumber), 
	channel(channel) {
}

unsigned int Device::getDeviceNumber() {
	return this->deviceNumber;
}

void Device::setRedValue(unsigned int value) {
	int kvps[] = { this->channel, static_cast<int>(value) };
	LightServer::getInstance().getDmx().SetChannelValue(kvps, 1);
	this->redValue = value;
}

void Device::setGreenValue(unsigned int value) {
	int kvps[] = { this->channel + 1, static_cast<int>(value) };
	LightServer::getInstance().getDmx().SetChannelValue(kvps, 1);
	this->greenValue = value;
}

void Device::setBlueValue(unsigned int value) {
	int kvps[] = { this->channel + 2, static_cast<int>(value) };
	LightServer::getInstance().getDmx().SetChannelValue(kvps, 1);
	this->blueValue = value;
}

void Device::setWhiteValue(unsigned int value) {
	int kvps[] = { this->channel + 3, static_cast<int>(value) };
	LightServer::getInstance().getDmx().SetChannelValue(kvps, 1);
	this->whiteValue = value;
}

unsigned int Device::getRedValue() const {
	return this->redValue;
}

unsigned int Device::getGreenValue() const {
	return this->greenValue;
}

unsigned int Device::getBlueValue() const {
	return this->blueValue;
}

unsigned int Device::getWhiteValue() {
	return this->whiteValue;
}

std::tuple<unsigned int, unsigned int, unsigned int, unsigned int> Device::getColor() {
	return {
		this->getRedValue(),
		this->getGreenValue(),
		this->getBlueValue(),
		this->getWhiteValue(),
	};
}