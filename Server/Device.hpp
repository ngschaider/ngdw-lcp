#pragma once

#include <mutex>
#include <utility>

class LightServer;

class Device {
public:
	Device(unsigned int, unsigned int);

	// Delete these so we can not accidentally create copies
	Device(Device const&) = delete;
	void operator=(Device const&) = delete;

	unsigned int getRedValue() const;
	unsigned int getGreenValue() const;
	unsigned int getBlueValue() const;
	unsigned int getWhiteValue();
	std::tuple<unsigned int, unsigned int, unsigned int, unsigned int> getColor();

	unsigned int getDeviceNumber();

	void setRedValue(unsigned int);
	void setGreenValue(unsigned int);
	void setBlueValue(unsigned int);
	void setWhiteValue(unsigned int);

	std::mutex mutex;
private:

	unsigned int deviceNumber;
	unsigned int channel;

	unsigned int redValue = 0;
	unsigned int greenValue = 0;
	unsigned int blueValue = 0;
	unsigned int whiteValue = 0;
};