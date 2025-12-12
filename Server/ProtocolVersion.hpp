#pragma once

#include <vector>

class ProtocolVersion {
public:
	static const size_t DEFAULT;
	static const size_t V100;
	static const std::vector<size_t> SUPPORTED;
};