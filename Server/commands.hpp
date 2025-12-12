#pragma once

#include <iosfwd>
#include <stdexcept>
#include "../Network/Communication.h"
#include "LightServer.hpp"
#include "ProtocolVersion.hpp"
#include "utils.hpp"
#include <string>
#include "Client.hpp"
#include <algorithm>
#include "LightServer.hpp"
#include <iterator>

static void sendMessage(Communication& comm, std::string messageType, std::vector<std::string> args) {
	std::ostringstream os;
	os << messageType << " " << join(args, " ") << "\r\n";

	std::string res = os.str();
	comm.WriteToPartner(res.c_str(), (unsigned long) res.size());
}

static void sendMessage(Communication& comm, std::string messageType) {
	sendMessage(comm, messageType, std::vector<std::string>());
}

static void sendStatus(Communication& comm, size_t status) {
	sendMessage(comm, "RESPONSE", { numberToString(status) });
}


static void registerCommands() {
	LightServer& app = LightServer::getInstance();

	app.registerCommand("PING", [](Communication& comm, std::vector<std::string> args) -> void {
		sendMessage(comm, "PONG", std::vector<std::string>());
		});

	app.registerCommand("GET_VERSIONS", [](Communication& comm, std::vector<std::string> args) -> void {
		std::vector<std::string> versionsAsString(ProtocolVersion::SUPPORTED.size());
		std::transform(ProtocolVersion::SUPPORTED.begin(), ProtocolVersion::SUPPORTED.end(), versionsAsString.begin(), numberToString);
		sendMessage(comm, std::string("VERSION"), versionsAsString);
		});

	app.registerCommand("USE_VERSION", [](Communication& comm, std::vector<std::string> args) -> void {
		if (args.size() != 1) throw std::invalid_argument(__FUNCSIG__);

		size_t version = stringToNumber(args[1]);

		if (version == 0) {
			// This is an eastergg. It is documented in the RFC.
			sendStatus(comm, 418);
			return;
		}

		if (std::find(ProtocolVersion::SUPPORTED.begin(), ProtocolVersion::SUPPORTED.end(), version) == ProtocolVersion::SUPPORTED.end()) {
			// specified version not supported
			sendStatus(comm, 404);
			return;
		}

		Client::version = version;
		sendStatus(comm, 200);
		});
	app.registerCommand("GET_DEVICES", [](Communication& comm, std::vector<std::string> args) -> void {
		if (Client::version == 0) {
			// client has not selected a protocol version.
			sendStatus(comm, 428);
			return;
		}

		if (args.size() != 0) throw std::invalid_argument(__FUNCSIG__);

		// TODO: respond with devices		
		});

	app.registerCommand("SET_RED", [](Communication& comm, std::vector<std::string> args) -> void {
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
			// TODO: implement
		}

		sendStatus(comm, 200);
		});
	app.registerCommand("SET_GREEN", [](Communication& comm, std::vector<std::string> args) -> void {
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
			// TODO: implement
		}

		sendStatus(comm, 200);
		});

	app.registerCommand("SET_BLUE", [](Communication& comm, std::vector<std::string> args) -> void {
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

		for (size_t device : deviceNumbers) {
			// TODO: implement
		}

		sendStatus(comm, 200);
		});

	app.registerCommand("SET_WHITE", [](Communication& comm, std::vector<std::string> args) -> void {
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
			// TODO: implement
		}

		sendStatus(comm, 200);
		});

	app.registerCommand("SET_COLOR", [](Communication& comm, std::vector<std::string> args) -> void {
		if (Client::version == 0) {
			// client has not selected a protocol version.
			sendStatus(comm, 428);
			return;
		}

		if (args.size() < 4) throw std::invalid_argument(__FUNCSIG__);

		size_t r = stringToNumber(args[args.size() - 4]);
		if (r > 255) throw std::invalid_argument(__FUNCSIG__);

		size_t g = stringToNumber(args[args.size() - 3]);
		if (g > 255) throw std::invalid_argument(__FUNCSIG__);

		size_t b = stringToNumber(args[args.size() - 2]);
		if (b > 255) throw std::invalid_argument(__FUNCSIG__);

		size_t w = stringToNumber(args[args.size() - 1]);
		if (w > 255) throw std::invalid_argument(__FUNCSIG__);

		std::vector<size_t> deviceNumbers(args.size() - 4);
		std::transform(args.begin(), args.end() - 4, deviceNumbers.begin(), stringToNumber);

		for (size_t deviceNumber : deviceNumbers) {
			// TODO: implement
		}

		sendStatus(comm, 200);
		});

	app.registerCommand("SET_COLOR", [](Communication& comm, std::vector<std::string> args) -> void {
		if (Client::version == 0) {
			// client has not selected a protocol version.
			sendStatus(comm, 428);
			return;
		}

		if (args.size() < 4) {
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
			// TODO: implement
		}

		sendStatus(comm, 200);
		});

	app.registerCommand("GET_COLOR", [](Communication& comm, std::vector<std::string> args) -> void {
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

		// TODO: implement
		size_t r = 123;
		size_t g = 123;
		size_t b = 123;
		size_t w = 123;

		sendMessage(comm, "COLOR", { numberToString(r), numberToString(g), numberToString(b), numberToString(w) });
		});

	app.registerCommand("START_TRANSITION", [](Communication& comm, std::vector<std::string> args) -> void {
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
		});

	app.registerCommand("GET_TRANSITION_INFO", [](Communication& comm, std::vector<std::string> args) -> void {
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
		});

	app.registerCommand("PROG_CLEAR", [](Communication& comm, std::vector<std::string> args) -> void {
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
		});

	app.registerCommand("PROG_ADD_LINE", [](Communication& comm, std::vector<std::string> args) -> void {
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
		});

	app.registerCommand("GET_PROG_NUM_LINES", [](Communication& comm, std::vector<std::string> args) -> void {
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
		});

	app.registerCommand("GET_PROG_LINE", [](Communication& comm, std::vector<std::string> args) -> void {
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
		});
}



