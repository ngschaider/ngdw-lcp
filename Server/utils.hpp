#pragma once

#include <string>
#include <iomanip>
#include <vector>
#include <sstream>
#include <iosfwd>
#include <iterator>
#include <ranges>
#include <stdexcept>

/**
* Takes a vector of strings and joins them using the specified delimiter.
* The vector and the delimiter are not modified.
* 
* This function is probably slow as hell but it is understandable and should work.
*/
static std::string join(std::vector<std::string> const& elements, const std::string& delimiter) {
	std::ostringstream os;

	for (size_t i = 0; i < elements.size(); i++) {
		if (i != 0) os << delimiter;
		os << elements[i];
	}

	return os.str();
}

/**
* Takes a string and splits them at the position of the delimiter.
* The delimiter is not part of the result.
* The input string and the delimiter are not modified.
*
* This function is probably slow as hell but it is understandable and should work.
*/
static std::vector<std::string> split(const std::string& str, const std::string& delimiter) {
	std::vector<std::string> result;

	size_t start = 0;
	size_t delimiterPos = str.find(delimiter);

	while (delimiterPos != std::string::npos) {
		result.push_back(str.substr(start, delimiterPos - start));
		start = delimiterPos + delimiter.length();
		delimiterPos = str.find(delimiter, start);
	}

	result.push_back(str.substr(start));
	return result;
}


static std::string numberToString(const size_t num) {
	if (num > 999) throw std::invalid_argument(__FUNCSIG__);

	std::ostringstream os;
	os << num;

	return os.str();
}

static size_t stringToNumber(const std::string& str) {
	if (str.size() == 0) throw std::invalid_argument(__FUNCSIG__);

	size_t num = std::stoul(str);
	return num;
}