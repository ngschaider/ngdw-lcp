#include "CommandHandler.hpp"
#include "ProtocolVersion.hpp"
#include "Client.hpp"
#include "LightServer.hpp"

void CommandHandler::ping(Communication& comm, std::vector<std::string> args) {
	sendMessage(comm, "PONG", std::vector<std::string>());
}

void CommandHandler::getVersions(Communication& comm, std::vector<std::string> args) {
	std::vector<std::string> versionsAsString(SUPPORTED_PROTOCOL_VERSIONS.size());
	std::transform(SUPPORTED_PROTOCOL_VERSIONS.begin(), SUPPORTED_PROTOCOL_VERSIONS.end(), versionsAsString.begin(), numberToString);
	sendMessage(comm, std::string("VERSIONS"), versionsAsString);
}

void CommandHandler::useVersion(Communication& comm, std::vector<std::string> args) {
	if (args.size() != 1) throw std::invalid_argument(__FUNCSIG__);

	unsigned int version = stringToNumber(args[0]);

	if (version == 0) {
		// This is an eastergg. It is documented in the RFC.
		sendStatus(comm, 418);
		return;
	}

	if (std::find(SUPPORTED_PROTOCOL_VERSIONS.begin(), SUPPORTED_PROTOCOL_VERSIONS.end(), version) == SUPPORTED_PROTOCOL_VERSIONS.end()) {
		// specified version not supported
		sendStatus(comm, 404);
		return;
	}

	Client::version = version;
	sendStatus(comm, 200);
}

void CommandHandler::getDevices(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 0) throw std::invalid_argument(__FUNCSIG__);

	std::vector<std::string> deviceNumbers;
	for (std::shared_ptr<Device> device : LightServer::getInstance().getDevices()) {
		deviceNumbers.push_back(numberToString(device->getDeviceNumber()));
	}

	sendMessage(comm, "DEVICES", deviceNumbers);
}

void CommandHandler::setRed(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 2) throw std::invalid_argument(__FUNCSIG__);

	size_t value = stringToNumber(args[args.size() - 1]);
	if (value > 255) throw std::invalid_argument(__FUNCSIG__);

	std::vector<size_t> deviceNumbers(args.size() - 1);
	std::transform(args.begin(), args.end() - 1, deviceNumbers.begin(), stringToNumber);

	for (size_t deviceNumber : deviceNumbers) {
		std::shared_ptr<Device> device = LightServer::getInstance().getDeviceByNumber(deviceNumber);
		if (device == nullptr) {
			sendStatus(comm, 404);
			return;
		}
		device->setRedValue(value);
		OS_Sleep(10);
	}

	sendStatus(comm, 200);
}

void CommandHandler::setGreen(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 2) throw std::invalid_argument(__FUNCSIG__);

	size_t value = stringToNumber(args[args.size() - 1]);
	if (value > 255) throw std::invalid_argument(__FUNCSIG__);

	std::vector<size_t> deviceNumbers(args.size() - 1);
	std::transform(args.begin(), args.end() - 1, deviceNumbers.begin(), stringToNumber);

	for (size_t deviceNumber : deviceNumbers) {
		std::shared_ptr<Device> device = LightServer::getInstance().getDeviceByNumber(deviceNumber);
		if (device == nullptr) {
			sendStatus(comm, 404);
			return;
		}
		device->setGreenValue(value);
		OS_Sleep(10);
	}

	sendStatus(comm, 200);
}

void CommandHandler::setBlue(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 2) throw std::invalid_argument(__FUNCSIG__);

	size_t value = stringToNumber(args[args.size() - 1]);
	if (value > 255) throw std::invalid_argument(__FUNCSIG__);

	std::vector<unsigned int> deviceNumbers(args.size() - 1);
	std::transform(args.begin(), args.end() - 1, deviceNumbers.begin(), stringToNumber);

	for (unsigned int deviceNumber : deviceNumbers) {
		std::shared_ptr<Device> device = LightServer::getInstance().getDeviceByNumber(deviceNumber);
		if (device == nullptr) {
			sendStatus(comm, 404);
			return;
		}
		device->setBlueValue(value);
		OS_Sleep(10);
	}

	sendStatus(comm, 200);
}

void CommandHandler::setWhite(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() < 2) throw std::invalid_argument(__FUNCSIG__);

	size_t value = stringToNumber(args[args.size() - 1]);
	if (value > 255) throw std::invalid_argument(__FUNCSIG__);

	std::vector<size_t> deviceNumbers(args.size() - 1);
	std::transform(args.begin(), args.end() - 1, deviceNumbers.begin(), stringToNumber);

	for (size_t deviceNumber : deviceNumbers) {
		std::shared_ptr<Device> device = LightServer::getInstance().getDeviceByNumber(deviceNumber);
		if (device == nullptr) {
			sendStatus(comm, 404);
			return;
		}
		device->setWhiteValue(value);
		OS_Sleep(10);
	}

	sendStatus(comm, 200);
}

void CommandHandler::setColor(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() < 5) {
		sendStatus(comm, 400);
		return;
	};

	size_t r = stringToNumber(args[args.size() - 4]);
	if (r > 255) {
		sendStatus(comm, 400);
		return;
	}

	size_t g = stringToNumber(args[args.size() - 3]);
	if (g > 255) {
		sendStatus(comm, 400);
		return;
	}

	size_t b = stringToNumber(args[args.size() - 2]);
	if (b > 255) {
		sendStatus(comm, 400);
		return;
	}

	size_t w = stringToNumber(args[args.size() - 1]);
	if (w > 255) {
		sendStatus(comm, 400);
		return;
	}

	std::vector<size_t> deviceNumbers(args.size() - 4);
	std::transform(args.begin(), args.end() - 4, deviceNumbers.begin(), stringToNumber);

	for (size_t deviceNumber : deviceNumbers) {
		std::shared_ptr<Device> device = LightServer::getInstance().getDeviceByNumber(deviceNumber);
		if (device == nullptr) {
			sendStatus(comm, 404);
			return;
		}
		device->setRedValue(r);
		OS_Sleep(10);
		device->setGreenValue(g);
		OS_Sleep(10);
		device->setBlueValue(b);
		OS_Sleep(10);
		device->setWhiteValue(w);
		OS_Sleep(10);
	}

	sendStatus(comm, 200);
}

void CommandHandler::getColor(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 1) {
		sendStatus(comm, 400);
		return;
	}

	size_t deviceNumber = stringToNumber(args[0]);
	std::shared_ptr<Device> device = LightServer::getInstance().getDeviceByNumber(deviceNumber);

	if (device == nullptr) {
		sendStatus(comm, 404);
		return;
	}

	sendMessage(comm, "COLOR", {
			numberToString(device->getRedValue()),
			numberToString(device->getGreenValue()),
			numberToString(device->getBlueValue()),
			numberToString(device->getWhiteValue()),
		});
}

void CommandHandler::startTransition(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() < 6) {
		sendStatus(comm, 400);
	}

	size_t time = stringToNumber(args[args.size() - 5]);
	size_t r = stringToNumber(args[args.size() - 4]);
	size_t g = stringToNumber(args[args.size() - 3]);
	size_t b = stringToNumber(args[args.size() - 2]);
	size_t w = stringToNumber(args[args.size() - 1]);

	std::vector<size_t> deviceNumbers(args.size() - 5);
	std::transform(args.begin(), args.end() - 5, deviceNumbers.begin(), stringToNumber);

	for (size_t deviceNumber : deviceNumbers) {
		// TODO: implement
	}

	sendStatus(comm, 200);
}

void CommandHandler::getTransitionInfo(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 1) {
		sendStatus(comm, 400);
		return;
	}

	size_t device = stringToNumber(args[0]);

	// TODO: implement
	size_t percentage = 50;
	size_t currentR = 123;
	size_t currentG = 123;
	size_t currentB = 123;
	size_t currentW = 123;
	size_t targetR = 123;
	size_t targetG = 123;
	size_t targetB = 123;
	size_t targetW = 123;

	sendMessage(comm, "TRANSITION_INFO", {
		numberToString(percentage),
		numberToString(currentR),
		numberToString(currentG),
		numberToString(currentB),
		numberToString(currentW),
		numberToString(targetR),
		numberToString(targetG),
		numberToString(targetB),
		numberToString(targetW)
		});
}

void CommandHandler::progClear(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 1) {
		sendStatus(comm, 400);
		return;
	}

	size_t programNumber = stringToNumber(args[args.size() - 1]);

	std::shared_ptr<LightProgram> program = LightServer::getInstance().getProgram(programNumber);

	// TODO: implement

	sendStatus(comm, 200);
}

void CommandHandler::progAddLine(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() < 3) {
		sendStatus(comm, 400);
		return;
	}

	size_t programNumber = stringToNumber(args[0]);

	std::vector<std::string> lineParts(args.size() - 1);
	std::copy(args.begin() + 1, args.end(), std::back_inserter(lineParts));

	std::string line = join(lineParts, " ");

	std::shared_ptr<LightProgram> program = LightServer::getInstance().getProgram(programNumber);
	program->addLine(line);

	sendStatus(comm, 200);
}

void CommandHandler::getProgNumLines(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 1) {
		sendStatus(comm, 400);
		return;
	}

	size_t programNumber = stringToNumber(args[0]);

	std::shared_ptr<LightProgram> program = LightServer::getInstance().getProgram(programNumber);
	size_t numLines = program->getNumberOfLines();

	sendMessage(comm, "NUM_LINES", { numberToString(numLines) });
}

void CommandHandler::getProgLine(Communication& comm, std::vector<std::string> args) {
	if (Client::version == 0) {
		// client has not selected a protocol version.
		sendStatus(comm, 428);
		return;
	}

	if (args.size() != 2) {
		sendStatus(comm, 400);
		return;
	}

	size_t programNumber = stringToNumber(args[0]);
	size_t lineNumber = stringToNumber(args[1]);

	std::shared_ptr<LightProgram> program = LightServer::getInstance().getProgram(programNumber);
	std::string line = program->getLine(lineNumber);

	sendMessage(comm, "PROG_LINE", { line });
}



void CommandHandler::getRed(Communication& comm, std::vector<std::string> args) {
}
void CommandHandler::getGreen(Communication& comm, std::vector<std::string> args) {
}
void CommandHandler::getBlue(Communication& comm, std::vector<std::string> args) {
}
