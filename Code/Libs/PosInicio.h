#pragma once
#include "Map.h"
#include "definitions.h"
#include "Video_PTC.h"



class PosInicio
{
private:
	mPosXY pos;
	Map* pMapa;

public:

	PosInicio();
	~PosInicio();

	void init();
	void update();
	void render(Video_PTC* r);

	void setMapaPointer(Map* originalMap) { pMapa = originalMap; }
	mPosXY getPosInicio() { return pos; }

};


