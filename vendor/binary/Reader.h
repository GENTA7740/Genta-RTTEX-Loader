#pragma once
#include <string>
#include <vector>

class BinaryReader
{
public:
	BinaryReader(uint8_t* data);
	BinaryReader(const std::vector<uint8_t>& data);
	~BinaryReader() {
		if (m_own && m_data)
			std::free(m_data);
	}
	BinaryReader(const uint8_t* data, size_t size)
		: m_size(size), m_pos(0) {
		m_data = (uint8_t*)std::malloc(size);
		std::memcpy(m_data, data, size);
		m_own = true;
	}
	template<typename T, typename std::enable_if_t<std::is_trivially_copyable_v<T>, bool> = true>
	T read_struct() {
		T val{};
		std::memcpy(&val, this->m_data + this->m_pos, sizeof(T));
		this->m_pos += sizeof(T);
		return val;
	}
	template<typename T, typename std::enable_if_t<std::is_integral_v<T>, bool> = true>
	T read() {
		T val;
		std::memcpy(&val, this->m_data + this->m_pos, sizeof(T));
		this->m_pos += sizeof(T);
		return val;
	}
	std::string read_string();
	std::string read_string_xor(const std::string& secret, int tileId);
	void skip(uint32_t len);
	const bool isValid() const {
		return (m_data);
	}
	const uint8_t* get_raw() const
	{
		if (!m_data || m_pos >= m_size)
			return nullptr;

		return m_data + m_pos;
	}
	const uint8_t* get_raw(size_t size)
	{
		if (!m_data || (m_pos + size > m_size))
			return nullptr;

		const uint8_t* ptr = m_data + m_pos;
		m_pos += (uint32_t)size;
		return ptr;
	}
	template<typename T>
	T get()
	{
		if (!m_data || (m_pos + sizeof(T) > m_size))
			return T{};

		T val;
		std::memcpy(&val, m_data + m_pos, sizeof(T));

		m_pos += sizeof(T);
		return val;
	}
	size_t remaining() const
	{
		return m_size - m_pos;
	}

	void seek(size_t pos)
	{
		if (pos <= m_size)
			m_pos = (uint32_t)pos;
	}

	size_t tell() const
	{
		return m_pos;
	}
private:
	uint8_t* m_data;
	uint32_t m_pos;
	size_t m_size = 0;
	bool m_own = false;
};