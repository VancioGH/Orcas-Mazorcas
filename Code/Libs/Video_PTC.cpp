#include "Video_PTC.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "tinyptc.h"

#include <string>
#include <iostream>

#define FONT_WIDTH 4
#define FONT_HEIGHT 5

Video_PTC::Video_PTC(int width, int height)
{
	PTC_WIDTH = width;
	PTC_HEIGHT = height;
	PTC_SIZE = PTC_WIDTH * PTC_HEIGHT;
	PTC_SCREEN = new int[PTC_SIZE];
	//Carga imagen de fichero para la fuente
	FONT = new gfxPTC;
	FONT = loadGFX("FONT_ASCII_TABLE_4X5.png", true);
	//FONT->pixels = stbi_load("aFONT_ASCII_TABLE_4X5.png", &FONT->w, &FONT->h, &FONT->bytesPerPixel, 0);
	//if (FONT->pixels == NULL) {
	//	std::cout << "ERROR: FONT_ASCII_TABLE_4X5.png NOT FOUND\n";
	//}
}

Video_PTC::~Video_PTC()
{
	STBI_FREE(FONT->pixels);
	delete FONT;
}

int Video_PTC::open(char *windowName)
{
	if (!ptc_open(windowName, PTC_WIDTH, PTC_HEIGHT))
		return 1;
	else
		return 0;
}

void Video_PTC::update()
{
	ptc_update(PTC_SCREEN);
}

void Video_PTC::close()
{
	ptc_close();
}

void Video_PTC::zoom(int zoom)
{
	ptc_zoom(zoom);
}

void Video_PTC::ClearScreenFast(unsigned char GreyColor)
{
	memset(PTC_SCREEN, GreyColor, PTC_SIZE * sizeof(int));
}

void Video_PTC::ClearScreenColor(unsigned int ColorRGB)
{
	for (int rows = 0; rows < PTC_HEIGHT; rows++)
	{
		for (int cols = 0; cols < PTC_WIDTH; cols++)
		{
			PTC_SCREEN[rows*PTC_WIDTH + cols] = ColorRGB;
		}
	}
}

void Video_PTC::DrawPixel(int X, int Y, unsigned int ColorRGB)
{
#ifndef __PTC_GDI__
	Y = PTC_HEIGHT - 1 - Y;
#endif
	int position = Y * PTC_WIDTH + X;

	if (position < 0) return;
	if (position >= PTC_SIZE) return;

	PTC_SCREEN[Y*PTC_WIDTH + X] = ColorRGB;
}

unsigned int  Video_PTC::GetPixel(int X, int Y) {
#ifndef __PTC_GDI__
	Y = PTC_HEIGHT - 1 - Y;
#endif
	int position = Y * PTC_WIDTH + X;

	if (position < 0) return 0;
	if (position >= PTC_SIZE) return 0;

	return PTC_SCREEN[Y*PTC_WIDTH + X];
}

void Video_PTC::DrawImageAll(gfxPTC *img, int PosX, int PosY)
{
#ifndef __PTC_GDI__
	int *drawPosition = PTC_SCREEN + PosX + (PTC_HEIGHT - 1 - PosY)* PTC_WIDTH;
#else
	int* drawPosition = PTC_SCREEN + PosX +  PosY * PTC_WIDTH;
#endif
	unsigned char *imageSource = img->pixels;
	for (int rows = 0; rows < img->h; rows++)
	{
		memcpy(drawPosition, imageSource, img->w * sizeof(int));
#ifndef __PTC_GDI__
		drawPosition -= PTC_WIDTH;
#else
		drawPosition += PTC_WIDTH;
#endif
		imageSource += img->w * sizeof(int);
	}
}

void Video_PTC::DrawImagePart(gfxPTC * img, int PosX, int PosY, int PosXtoDraw, int PosYtoDraw, int WidthtoDraw, int HeighttoDraw)
{
#ifndef __PTC_GDI__
	int* drawPosition = PTC_SCREEN + PosX + (PTC_HEIGHT - 1 - PosY) * PTC_WIDTH;
#else
	int* drawPosition = PTC_SCREEN + PosX + PosY * PTC_WIDTH;
#endif
	unsigned char *imageSource = img->pixels + (PosYtoDraw * img->w + PosXtoDraw) * sizeof(int);
	for (int rows = 0; rows < HeighttoDraw; rows++)
	{
		memcpy(drawPosition, imageSource, WidthtoDraw * sizeof(int));
#ifndef __PTC_GDI__
		drawPosition -= PTC_WIDTH;
#else
		drawPosition += PTC_WIDTH;
#endif
		imageSource += img->w * sizeof(int);
	}
}

void Video_PTC::DrawFillRect(int PosX, int PosY, int Width, int Height, unsigned int ColorRGB)
{
	for (int rows = 0; rows < Height; rows++)
	{
		for (int cols = 0; cols < Width; cols++)
		{
			DrawPixel(cols + PosX, rows + PosY, ColorRGB);
		}
	}
}
void Video_PTC::DrawFillRectMul(int PosX, int PosY, int Width, int Height, unsigned int ColorRGB)
{
	unsigned int RMask = (ColorRGB & 0xFF0000) >> 16;
	unsigned int GMask = (ColorRGB & 0x00FF00) >> 8;
	unsigned int BMask = ColorRGB & 0xFF;
	for (int rows = 0; rows < Height; rows++)
	{
		for (int cols = 0; cols < Width; cols++)
		{
			unsigned int Original = GetPixel(cols + PosX, rows + PosY);
			unsigned int R = (Original & 0xFF0000) >> 16;
			unsigned int G = (Original & 0x00FF00) >> 8;
			unsigned int B = Original & 0xFF;
			unsigned int RMul = (R * RMask)/255;
			unsigned int GMul = (G * GMask)/255;
			unsigned int BMul = (B * BMask)/255;
			unsigned int Final = 0xFF000000 | (RMul << 16) | (GMul << 8) | BMul;
			DrawPixel(cols + PosX, rows + PosY, Final);
		}
	}
}

void Video_PTC::DrawFillRectAdd(int PosX, int PosY, int Width, int Height, unsigned int ColorRGB)
{
	unsigned int RMask = (ColorRGB & 0xFF0000) >> 16;
	unsigned int GMask = (ColorRGB & 0x00FF00) >> 8;
	unsigned int BMask = ColorRGB & 0xFF;
	for (int rows = 0; rows < Height; rows++)
	{
		for (int cols = 0; cols < Width; cols++)
		{
			unsigned int Original = GetPixel(cols + PosX, rows + PosY);
			unsigned int R = (Original & 0xFF0000) >> 16;
			unsigned int G = (Original & 0x00FF00) >> 8;
			unsigned int B = Original & 0xFF;
			unsigned int RMul = (R + RMask);
			if (RMul > 255) RMul = 255;
			unsigned int GMul = (G + GMask);
			if (GMul > 255) GMul = 255;
			unsigned int BMul = (B + BMask);
			if (BMul > 255) BMul = 255;
			unsigned int Final = 0xFF000000 | (RMul << 16) | (GMul << 8) | BMul;
			DrawPixel(cols + PosX, rows + PosY, Final);
		}
	}
}

void Video_PTC::DrawLineRect(int PosX, int PosY, int Width, int Height, unsigned int ColorRGB)
{
	for (int i = 0; i < Width; i++)
	{
		DrawPixel(PosX + i, PosY, ColorRGB);
		DrawPixel(PosX + i, PosY + Height, ColorRGB);
	}
	for (int i = 0; i < Height; i++)
	{
		DrawPixel(PosX, PosY + i, ColorRGB);
		DrawPixel(PosX + Width, PosY + i, ColorRGB);
	}
}

void Video_PTC::DrawFrase(std::string &frase, int frasePosX, int frasePosY)
{
	for (size_t letterPos = 0; letterPos < frase.size(); letterPos++)
	{
		unsigned char letter = frase[letterPos];
		// Conversion de ASCII a MSX
		switch (letter)
		{
		case 199: // C trencada
			letter = 0x80;
			break;
		case 196: // A amb dieresis
			letter = 0x8e;
			break;
		case 193: // A amb accent
			letter = 0x8F;
			break;
		case 201: // E amb accent tancat
			letter = 0x90;
			break;
		case 210: // O amb accent obert
			letter = 0x95;
			break;
		case 214: // O amb dieresis
			letter = 0x99;
			break;
		case 220: // U amb dieresis
			letter = 0x9A;
			break;
		case 205: // I amb accent
			letter = 0xA1;
			break;
		case 211: // O amb accent tancat
			letter = 0xA2;
			break;
		case 218: // U amb accent
			letter = 0xA3;
			break;
		case 209: // enye
			letter = 0xA5;
			break;
		case 191: // Interrogant obert
			letter = 0xA8;
			break;
		default:
			break;
		}

		// Ancho de 4, Alto de 5
		letter -= 32;

		int letterPosY = FONT_HEIGHT * (letter / 16);
		int letterPosX = FONT_WIDTH * (letter % 16);

		DrawImagePart(FONT, frasePosX, frasePosY, letterPosX, letterPosY, FONT_WIDTH, FONT_HEIGHT);

		frasePosX += FONT_WIDTH + 1;
	}
}

void Video_PTC::DrawFrase(std::string& frase, int frasePosX, int frasePosY, gfxPTC* font, int fontCols, int fontRows)
{
	int letterW = font->w / fontCols;
	int letterH = font->h / fontRows;
	for (size_t letterPos = 0; letterPos < frase.size(); letterPos++)
	{
		unsigned char letter = frase[letterPos];
		// Conversion de ASCII a MSX
		switch (letter)
		{
		case 161: // Admiració invertida
			letter = 0xAD;
			break;
		case 199: // C trencada
			letter = 0x80;
			break;
		case 196: // A amb dieresis
			letter = 0x8e;
			break;
		case 193: // A amb accent
			letter = 0x8F;
			break;
		case 201: // E amb accent tancat
			letter = 0x90;
			break;
		case 210: // O amb accent obert
			letter = 0x95;
			break;
		case 214: // O amb dieresis
			letter = 0x99;
			break;
		case 220: // U amb dieresis
			letter = 0x9A;
			break;
		case 205: // I amb accent
			letter = 0xA1;
			break;
		case 211: // O amb accent tancat
			letter = 0xA2;
			break;
		case 218: // U amb accent
			letter = 0xA3;
			break;
		case 209: // enye
			letter = 0xA5;
			break;
		case 191: // Interrogant obert
			letter = 0xA8;
			break;
		default:
			break;
		}

		letter -= 32;

		int letterPosY = letterH * (letter / fontCols);
		int letterPosX = letterW * (letter % fontCols);

		DrawImagePart(font, frasePosX, frasePosY, letterPosX, letterPosY, letterW, letterH);

		frasePosX += letterW + 1;
	}
}

int Video_PTC::getKey()
{
	return ptc_keyPress;
}

gfxPTC * Video_PTC::stbi__convert_formatTinyPTC(gfxPTC* img)
{
	int i, j;
	unsigned char *good;
	good = (unsigned char *)stbi__malloc_mad3(4, img->w, img->h, 0);
	if (good != NULL) {
		for (j = 0; j < (int)img->h; ++j) {
			unsigned char *src = img->pixels + j * img->w * 3;
			unsigned char *dest = good + j * img->w * 4;
			for (i = img->w - 1; i >= 0; --i, src += 3, dest += 4)
			{
				dest[0] = src[2], dest[1] = src[1], dest[2] = src[0], dest[3] = 255;
			}
		}
		STBI_FREE(img->pixels);
		img->pixels = good;
		return img;
	}
	else {
		return NULL;
	}
}

gfxPTC* Video_PTC::loadGFX(const char * file, bool convert)
{
	gfxPTC* temp = new gfxPTC;
	temp->pixels = stbi_load(file, &temp->w, &temp->h, &temp->bytesPerPixel, 0);
	if (temp->pixels == NULL) {
		std::cout << "ERROR: " << file <<" NOT FOUND\n";
	}
	if (convert)
	{
		gfxPTC* newGFX = stbi__convert_formatTinyPTC(temp);
		if (newGFX->pixels == NULL) {
			std::cout << "ERROR: Not enought RAM for convert "<< file <<" to TinyPTC\n";
		}
		newGFX->bytesPerPixel = 4;
		return newGFX;
	}
	return temp;
}

unsigned int Video_PTC::getPixelFromGFX(gfxPTC* img, int X, int Y)
{
#ifndef __PTC_GDI__
	Y = PTC_HEIGHT - 1 - Y;
#endif
	int position = Y * img->w + X;

	if (position < 0) return 0;
	int size = img->w * img->h;
	if (position >= size) return 0;

	return img->pixels[(Y * img->w + X)*img->bytesPerPixel];
}
