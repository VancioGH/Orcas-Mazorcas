#include "Weapon.h"
#include "TinyPTCUtils.h"

Weapon::Weapon()
{
	pMapa = nullptr;
	pos.mX = 0;
	pos.mY = 0;
	playerpos.mX = 0;
	playerpos.mY = 0;
	in = false;
	out = false;
}

Weapon::~Weapon()
{
}

void Weapon::init()
{
	pos.mX = randomint(1, MAPWIDTH);
	pos.mY = randomint(1, MAPHEIGHT);

	while (pMapa->getInMapa(pos.mY, pos.mX) != WALL &&
		((pMapa->getInMapa(pos.mY, pos.mX + 1) != EMPTY) || (pMapa->getInMapa(pos.mY, pos.mX - 1) != EMPTY) ||
			(pMapa->getInMapa(pos.mY + 1, pos.mX) != EMPTY) || (pMapa->getInMapa(pos.mY - 1, pos.mX) != EMPTY)))
	{
		pos.mX = randomint(1, MAPWIDTH);
		pos.mY = randomint(1, MAPHEIGHT);
	}
}

void Weapon::update()
{
	if (in)
	{
		pos.mX = playerpos.mX;
		pos.mY = playerpos.mY;

	}
	if (out)
	{

		if (pMapa->getInMapa(pos.mY - 1, pos.mX) == WALL) pos.mY--;
		else if (pMapa->getInMapa(pos.mY + 1, pos.mX) == WALL) pos.mY++;
		else if (pMapa->getInMapa(pos.mY, pos.mX + 1) == WALL) pos.mX++;
		else if (pMapa->getInMapa(pos.mY, pos.mX - 1) == WALL) pos.mX--;
		out = false;

	}
}

void Weapon::render(Video_PTC* r)
{
	if (!in)
	{
		r->DrawPixel(pos.mX, pos.mY, 0x33FF33);

	}
}

void Weapon::boolIn()
{
	if (in == false)
	{
		in = true;
		out = false;
	}
	else if (in == true)
	{
		in = false;
		out = true;
	}
}

void Weapon::setObject(obj& tiene)
{
	if (in == true)
	{
		tiene = WEAPON;
	}
	else
	{
		tiene = NONE;
	}
}
