#include "LightProgram.hpp"
#include <string>
#include <stdexcept>
#include <thread>
#include <memory>

LightProgram::LightProgram(size_t number) : number(number) {

}

std::string LightProgram::getLine(size_t lineNumber) {
	if (lineNumber >= this->lines.size()) throw std::invalid_argument(__FUNCSIG__);

	return this->lines[lineNumber];
}

void LightProgram::start() {
	// TODO: lock all mutexes
	this->thread = std::make_unique<std::thread>(&LightProgram::run, this);
}

void LightProgram::stop() {
	// TODO: implement
}

void LightProgram::run() {
	// this runs inside a thread
	// TODO: implement
}

void LightProgram::clear() {
	this->lines.clear();
}

size_t LightProgram::getNumberOfLines() {
	return this->lines.size();
}

void LightProgram::addLine(std::string line) {
	this->lines.push_back(line);
}
