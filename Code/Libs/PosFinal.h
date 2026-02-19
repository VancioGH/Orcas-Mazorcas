#pragma once
#include "Map.h"
#include "definitions.h"
#include "Video_PTC.h"



class PosFinal
{
private:
	mPosXY pos;
	Map* pMapa;

public:

	PosFinal();
	~PosFinal();

	void init();
	void update();
	void render(Video_PTC* r);

	void setMapaPointer(Map* originalMap) { pMapa = originalMap; }
	int getX() { return pos.mX; }
	int getY() { return pos.mY; }
};

