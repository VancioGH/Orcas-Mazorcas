#include "PosFinal.h"
#include "definitions.h"
#include "TinyPTCUtils.h"

PosFinal::PosFinal()
{
	pos.mX = 0;
	pos.mY = 0;
	pMapa = nullptr;
}

PosFinal::~PosFinal()
{
}

void PosFinal::init()
{
	pos.mX = MAPWIDTH - 1;
	pos.mY = randomint(1, MAPHEIGHT);
	while (pMapa->getInMapa(pos.mY, pos.mX - 1) != EMPTY)
	{
		pos.mY = randomint(1, MAPHEIGHT);
	}
}

void PosFinal::update()
{
}

void PosFinal::render(Video_PTC* r)
{
	r->DrawPixel(pos.mX, pos.mY+1, 0xFF0000);
	r->DrawPixel(pos.mX, pos.mY, 0xFF0000);
	r->DrawPixel(pos.mX, pos.mY-1, 0xFF0000);
}
