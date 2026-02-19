#pragma once
#include "definitions.h"
#include "Map.h"
#include "Video_PTC.h"
class Treasure
{
private:
	mPosXY pos;
	bool in;
	bool out;
	Map* pMapa;
	mPosXY playerpos;

public:
	Treasure();
	~Treasure();

	void init();
	void update();
	void render(Video_PTC* r);

	void setMapaPointer(Map* originalMap) { pMapa = originalMap; }
	int getX() { return pos.mX; }
	int getY() { return pos.mY; }
	void boolIn();
	void playerPosToTreasureX(int x) { playerpos.mX = x; }
	void playerPosToTreasureY(int y) { playerpos.mY = y; }
	void setObject(obj &tiene);
};

