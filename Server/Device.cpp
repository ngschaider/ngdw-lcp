#include <tuple>
#include "Device.hpp"

void Device::setRedValue(unsigned int) {
	// TODO: implement
}

void Device::setGreenValue(unsigned int) {
	// TODO: implement
}

void Device::setBlueValue(unsigned int) {
	// TODO: implement
}

void Device::setWhiteValue(unsigned int) {
	// TODO: implement
}

unsigned int Device::getRedValue() {
	return this->redValue;
}

unsigned int Device::getGreenValue() {
	return this->greenValue;
}

unsigned int Device::getBlueValue() {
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