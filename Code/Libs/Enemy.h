#pragma once
#include "definitions.h"
#include "Map.h"
#include "Video_PTC.h"
class Enemy
{
	
	mPosXY pos;
	Map* pMapa;
	int dir;

public:
	Enemy();
	~Enemy();

	int getX() { return pos.mX; };
	int getY() { return pos.mY; };

	void setX(int valor) { pos.mX = valor; };
	void setY(int valor) { pos.mY = valor; };

	void setMapaPointer(Map* originalMap) { pMapa = originalMap; };

	void init();
	void update();
	void render(Video_PTC* r);

	bool checkCollision(int x, int y);
};

