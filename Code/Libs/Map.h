#pragma once
#include <vector>
#include "definitions.h"
#include "Video_PTC.h"



class Map
{
private:
	
	entityType mMapa[MAPWIDTH][MAPHEIGHT];
public:
	Map();
	~Map();

	void generate();
	void init();
	void update();
	void render(Video_PTC* r);

	entityType getInMapa(int X, int Y) { return mMapa[X][Y]; }
};

