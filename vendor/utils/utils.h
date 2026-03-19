#pragma once
#include <Windows.h>
#include <CMath/Vector2.h>
#include <vector>
#include <cstdint>
namespace Utils {
	HWND GetProcessWindow();
	BOOL CALLBACK EnumWindowsCallback(HWND handle, LPARAM lParam);
	inline Vector2<float> getPixelOffsetAtlas(int tileX, int tileY, float tileWidth = 32.f, float tileHeight = 32.f) {
		return { tileX * tileWidth, tileY * tileHeight };
	}
	std::vector<uint8_t> InflateBuffer(const std::vector<uint8_t>& input);
}