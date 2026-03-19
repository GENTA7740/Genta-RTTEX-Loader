#include "utils.h"
#include <thread>
#include <zlib.h> // Thou can get zlib from vcpkg. (Recommends for newbie)
#include <stuff/Console.h>
HWND Utils::GetProcessWindow() {
	HWND hwnd = nullptr;
	EnumWindows(EnumWindowsCallback, reinterpret_cast<LPARAM>(&hwnd));

	while (!hwnd) {
		EnumWindows(EnumWindowsCallback, reinterpret_cast<LPARAM>(&hwnd));
		std::this_thread::sleep_for(std::chrono::milliseconds(200));
	}

	char name[128];
	GetWindowTextA(hwnd, name, RTL_NUMBER_OF(name));

	return hwnd;
}

BOOL Utils::EnumWindowsCallback(HWND handle, LPARAM lParam) {
	const auto isMainWindow = [handle]() {
		return GetWindow(handle, GW_OWNER) == nullptr && IsWindowVisible(handle);
		};

	DWORD pID = 0;
	GetWindowThreadProcessId(handle, &pID);

	if (GetCurrentProcessId() != pID || !isMainWindow() || handle == GetConsoleWindow())
		return TRUE;

	*reinterpret_cast<HWND*>(lParam) = handle;

	return FALSE;
}

std::vector<uint8_t> Utils::InflateBuffer(const std::vector<uint8_t>& input)
{
    
    if (input.empty())
        return {};

    z_stream strm{};
    strm.next_in = (Bytef*)input.data();
    strm.avail_in = (uInt)input.size();

    if (inflateInit(&strm) != Z_OK)
        return {};

    std::vector<uint8_t> out;
    uint8_t buffer[32768]{};

    int ret;

    do
    {
        strm.next_out = buffer;
        strm.avail_out = sizeof(buffer);

        ret = inflate(&strm, Z_NO_FLUSH);

        if (ret < 0 && ret != Z_BUF_ERROR)
        {
            inflateEnd(&strm);
            return {};
        }

        size_t produced = sizeof(buffer) - strm.avail_out;

        if (produced > 0)
            out.insert(out.end(), buffer, buffer + produced);

    } while (ret != Z_STREAM_END);

    inflateEnd(&strm);
    return out;
}