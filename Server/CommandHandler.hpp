#pragma once

#include "Communication.h"
#include <vector>
#include <string>
#include "utils.hpp"

class CommandHandler {

public:
	static void ping(Communication&, std::vector<std::string>);
	static void getVersions(Communication&, std::vector<std::string>);
	static void getDevices(Communication&, std::vector<std::string>);
	static void useVersion(Communication&, std::vector<std::string>);
	static void setRed(Communication&, std::vector<std::string>);
	static void setGreen(Communication&, std::vector<std::string>);
	static void setBlue(Communication&, std::vector<std::string>);
	static void setWhite(Communication&, std::vector<std::string>);
	static void setColor(Communication&, std::vector<std::string>);
	static void getTransitionInfo(Communication&, std::vector<std::string>);
	static void getRed(Communication&, std::vector<std::string>);
	static void getBlue(Communication&, std::vector<std::string>);
	static void getGreen(Communication&, std::vector<std::string>);
	static void getColor(Communication&, std::vector<std::string>);
	static void getProgLine(Communication&, std::vector<std::string>);
	static void startTransition(Communication&, std::vector<std::string>);
	static void progClear(Communication&, std::vector<std::string>);
	static void getProgNumLines(Communication&, std::vector<std::string>);
	static void progAddLine(Communication&, std::vector<std::string>);


};


static void sendMessage(Communication& comm, std::string messageType, std::vector<std::string> args) {
	std::ostringstream os;
	os << messageType << " " << join(args, " ") << "\r\n";

	std::string res = os.str();
	comm.WriteToPartner(res.c_str(), (unsigned long)res.size());
}

static void sendMessage(Communication& comm, std::string messageType) {
	sendMessage(comm, messageType, std::vector<std::string>());
}

static void sendStatus(Communication& comm, size_t status) {
	sendMessage(comm, "RESPONSE", { numberToString(status) });
}