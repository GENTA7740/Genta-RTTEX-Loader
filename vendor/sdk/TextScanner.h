#pragma once

#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>

struct TextScanner
{
public:
	TextScanner(const std::string& str = "")
	{
		std::string line;
		std::stringstream stream(str);
		while (std::getline(stream, line)) {
			parse(line);
		}
	}

	TextScanner(std::ifstream& f)
	{
		std::string line;
		while (f >> line) {
			parse(line);
		}
	}

	inline std::string& operator [](const std::string& key)
	{
		return _map[key];
	}

	inline std::string Serialize(bool all = false)
	{
		std::string result = "";
		if (all) {
			for (auto& [a, b] : _map)
				result += a + "|" + b + "\n";
		}
		else {
			for (auto& key : _keys)
				result += key + "|" + _map[key] + "\n";
		}
		return result;
	}

	inline std::string& Append(const std::string& key)
	{
		if (_map.count(key) == 0) {
			_keys.push_back(key);
			_map.insert(std::make_pair(key, ""));
		}
		return _map[key];
	}

private:
	std::unordered_map<std::string, std::string> _map;
	std::vector<std::string> _keys;

	inline void parse(const std::string& line)
	{
		auto found = line.find("|");
		if (found == std::string::npos)
			return;
		insert(line.substr(0, found), line.substr(found + 1, line.length() - found - 1));
	}

	inline void insert(const std::string& key, const std::string& val)
	{
		if (_map.count(key) == 0)
			_keys.push_back(key);
		_map[key] = val;
	}
};