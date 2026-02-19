#include "TinyPTCUtils.h"
#include <string>

void clearcolor(unsigned char R, unsigned char G, unsigned char B) {
	for (int i = 0; i < SCREENSIZE; i++) {
		pixels[i] = (R << 16) | (G << 8) | B;
	}

}

void setColor(mPosXY pos, unsigned char R, unsigned char G, unsigned char B)
{
	pixels[convertPos(pos)] = (R << 16) | (G << 8) | B;
}


void setIndexColor(int index, unsigned char R, unsigned char G, unsigned char B)
{
	pixels[index] = (R << 16) | (G << 8) | B;

}
