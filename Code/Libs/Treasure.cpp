#include "Treasure.h"
#include "definitions.h"
#include "TinyPTCUtils.h"
#include <vector>

Treasure::Treasure()
{
	pos.mX = 0;
	pos.mY = 0;
	in = false;
	out = false;
	pMapa = nullptr;
	playerpos.mX = 0;
	playerpos.mY = 0;
}

Treasure::~Treasure()
{
}

void Treasure::init()
{
	pos.mX = randomint(1, MAPWIDTH);
	pos.mY = randomint(1, MAPHEIGHT);
	//Si esta cerca del mapa
	while (pMapa->getInMapa(pos.mY, pos.mX) != WALL && 
		((pMapa->getInMapa(pos.mY, pos.mX + 1) !=EMPTY) || (pMapa->getInMapa(pos.mY, pos.mX - 1) != EMPTY) ||
			(pMapa->getInMapa(pos.mY + 1, pos.mX) != EMPTY) || (pMapa->getInMapa(pos.mY - 1, pos.mX) != EMPTY)))
	{
		pos.mX = randomint(1, MAPWIDTH);
		pos.mY = randomint(1, MAPHEIGHT);
	}
}

void Treasure::update()
{
	//Si lo tengo sigue al jugador
	if (in)
	{
		pos.mX = playerpos.mX;
		pos.mY = playerpos.mY;

	}
	if (out)//Si lo suelto buscara un muro en el que ponerse
	{
	
		if (pMapa->getInMapa(pos.mY - 1, pos.mX) == WALL) pos.mY--;
		else if (pMapa->getInMapa(pos.mY + 1, pos.mX) == WALL) pos.mY++;
		else if (pMapa->getInMapa(pos.mY, pos.mX + 1) == WALL) pos.mX++;
		else if (pMapa->getInMapa(pos.mY, pos.mX - 1) == WALL) pos.mX--;
		out = false;

	}
}

void Treasure::render(Video_PTC* r)
{
	if (!in)
	{
		r->DrawPixel(pos.mX, pos.mY, 0xFFF700);
	}
}

void Treasure::boolIn()
{
	if (in==false) //Invertir estado de si lo tengo o no
	{
		in = true;
		out = false;
	}
	else if (in==true)
	{
		in = false;
		out = true;
	}
}

void Treasure::setObject(obj &tiene) //Si tiene el tecoro lo escribira
{
	if (in==true)
	{
		tiene = TREASURE;
	}
	else
	{
		tiene = NONE;
	}
}



