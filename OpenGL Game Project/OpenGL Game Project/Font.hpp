#pragma once

#include <map>
#include <string>

typedef struct FT_LibraryRec_* FT_Library;
typedef struct FT_FaceRec_* FT_Face;
typedef unsigned int GLuint;

struct Character {
	float uOrigin, vOrigin;
	float uSize, vSize;
	unsigned int xSize, ySize;
	int xBearing, yBearing;
	unsigned int advance;
};

class FontAtlas {
public:
	std::map<char, Character> characters;
	GLuint textureID;
	int atlasWidth = 0, atlasHeight = 0;
	int BaseLine;

	FontAtlas(const std::string& path, int pixelHeight);

	~FontAtlas();
};

#pragma pack(push, 1)
struct GlyphInstance {
	float xPos, yPos;
	float xScale, yScale;
	float uOrigin, vOrigin;
	float uSize, vSize;
	float rForegroundColor, gForegroundColor, bForegroudColor, aForegroundColor;
};
#pragma pack(pop)