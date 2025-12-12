#pragma once

#include <memory>
#include <string>
#include <thread>
#include <vector>

// forward-declare to prevent cyclic includes
class LightServer;

class LightProgram {
public:
	LightProgram(size_t number);

	void clear();
	size_t getNumberOfLines();
	void addLine(std::string);
	std::string getLine(size_t);
	void start();
	void stop();

	const size_t number;

private:
	std::vector<std::string> lines;
	std::unique_ptr<std::thread> thread;

	void run();

};