#pragma once


#include <string>
#include <vector>

#include <struct/Surface.h>


#pragma pack(push, 8)

struct FontChar
{
public:
	short bmpPosX, bmpPosY;
	short charSizeX, charSizeY;
	short charBmpOffsetX; //used by Bitmap Font Generator only
	short charBmpOffsetY;
	float charBmpPosU, charBmpPosV; //used by Well Oiled font maker only, ignored by us
	float charBmpPosU2, charBmpPosV2; //used by Well Oiled font maker only, ignored by us
	short xadvance; //used by Bitmap Font Generator only	

};

struct FontState
{
public:
	unsigned int mColor;
	char mTriggerChar;
};

struct RTFont
{
public:
	void** m_vftable;
	struct
	{
		char fileTypeID[6];
		uint8_t version;
		uint8_t reserved0[1];
		short charSpacing;
		short lineHeight;
		short lineSpacing;
		short shadowXOffset;
		short shadowYOffset;
		short firstChar;
		short lastChar;
		short blankCharWidth;
		short fontStateCount;
		short kerningPairCount;
		uint8_t reserved[124];
	} m_header;
	std::vector<FontChar> m_chars;
	bool m_hasSpaceChar;
	Surface m_surface;
	std::vector<FontState> m_fontStates;
	float m_yOffset;
	std::map<unsigned int, signed char> m_kerningMap;
	std::string m_fileName;
};
#pragma pack(pop)

constexpr int check_offset_RTFont = offsetof(RTFont, m_fontStates);