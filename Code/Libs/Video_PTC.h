#pragma once
#include <string>

struct gfxPTC {
	int w, h, bytesPerPixel;
	unsigned char *pixels;
};

class Video_PTC
{
	// TinyPTC Constants
	int PTC_WIDTH;
	int PTC_HEIGHT;
	int PTC_SIZE;

	// TinyPTC Varbs
	int *PTC_SCREEN;

	// FONT GFX
	gfxPTC *FONT;

public:
	Video_PTC(int width = 256, int height = 212);
	~Video_PTC();

	int open(char *windowName);
	void update();
	void close();
	void zoom(int zoom = 1);

	// Draw
	void ClearScreenFast(unsigned char GreyColor = 0);
	void ClearScreenColor(unsigned int ColorRGB = 0);
	void DrawPixel(int X, int Y, unsigned int ColorRGB);
	unsigned int GetPixel(int X, int Y);
	void DrawImageAll(gfxPTC *img, int PosX, int PosY);
	void DrawImagePart(gfxPTC *img, int PosX, int PosY, int PosXtoDraw, int PosYtoDraw, int WidthtoDraw, int HeighttoDraw);
	/****/
	void DrawFillRect(int PosX, int PosY, int Width, int Height, unsigned int ColorRGB);
	void DrawFillRectMul(int PosX, int PosY, int Width, int Height, unsigned int ColorRGB);
	void DrawFillRectAdd(int PosX, int PosY, int Width, int Height, unsigned int ColorRGB);
	/****/
	void DrawLineRect(int PosX, int PosY, int Width, int Height, unsigned int ColorRGB);
	/****/
	void DrawFrase(std::string &frase, int frasePosX, int frasePosY);
	void DrawFrase(std::string& frase, int frasePosX, int frasePosY, gfxPTC* font, int fontCols, int fontRows);
	/****/
	int *getPTC_SCREEN() { return PTC_SCREEN; };

	// Keyboard
	int getKey();

	// Conversion
	static gfxPTC *stbi__convert_formatTinyPTC(gfxPTC* img);

	// Load GFX
	gfxPTC* loadGFX(const char* file, bool convert = true);
	unsigned int getPixelFromGFX(gfxPTC* img, int X, int Y);

};

