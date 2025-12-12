#include "ProtocolVersion.hpp"

const size_t ProtocolVersion::DEFAULT = 0;
const size_t ProtocolVersion::V100 = 100;
const std::vector<size_t> ProtocolVersion::SUPPORTED = {
	ProtocolVersion::V100,
};