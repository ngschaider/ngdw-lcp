#pragma once

#include <mutex>
#include <utility>

class Device {
public:
	unsigned int getRedValue();
	unsigned int getGreenValue();
	unsigned int getBlueValue();
	unsigned int getWhiteValue();
	std::tuple<unsigned int, unsigned int, unsigned int, unsigned int> getColor();

	void setRedValue(unsigned int);
	void setGreenValue(unsigned int);
	void setBlueValue(unsigned int);
	void setWhiteValue(unsigned int);

	std::mutex mutex;
private:
	unsigned int deviceNumber;

	unsigned int redValue;
	unsigned int greenValue;
	unsigned int blueValue;
	unsigned int whiteValue;
};