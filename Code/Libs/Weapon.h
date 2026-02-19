#pragma once
#include "definitions.h"
#include "Map.h"
#include "Video_PTC.h"
class Weapon
{
	mPosXY pos;
	bool in;
	bool out;
	Map* pMapa;
	mPosXY playerpos;

public:
	Weapon();
	~Weapon();

	void init();
	void update();
	void render(Video_PTC* r);

	void setMapaPointer(Map* originalMap) { pMapa = originalMap; }
	int getX() { return pos.mX; }
	int getY() { return pos.mY; }
	void boolIn();
	void playerPosToWeaponX(int x) { playerpos.mX = x; }
	void playerPosToWeaponY(int y) { playerpos.mY = y; }
	void setObject(obj& tiene);
};

