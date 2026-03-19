#include "Reader.h"

BinaryReader::BinaryReader(uint8_t* data)
	: m_data(data), m_pos(0) {}

BinaryReader::BinaryReader(const std::vector<uint8_t>& data)
{
	m_pos = 0;
	m_size = data.size();
	m_own = true;

	m_data = (uint8_t*)std::malloc(m_size);
	std::memcpy(m_data, data.data(), m_size);
} 

std::string BinaryReader::read_string() {
	uint16_t str_len = *(int16_t*)&this->m_data[this->m_pos];
	std::string val = std::string(reinterpret_cast<char*>(this->m_data + this->m_pos + 2), str_len);
	this->m_pos += sizeof(uint16_t) + str_len;
	return val;
}
std::string BinaryReader::read_string_xor(const std::string& secret, int tileId) {
	int16_t len = read<int16_t>();

	std::string out;
	out.reserve(len);

	for (int i = 0; i < len; i++) {
		char c = read<uint8_t>();
		c ^= secret[(i + tileId) % secret.length()];
		out.push_back(c);
	}

	return out;
}
void BinaryReader::skip(uint32_t len) {
	this->m_pos += len;
}
