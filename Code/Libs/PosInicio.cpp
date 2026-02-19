#include "PosInicio.h"
#include "definitions.h"
#include "TinyPTCUtils.h"

PosInicio::PosInicio()
{
	pos.mX = 0;
	pos.mY = 0;
	pMapa = nullptr;
}

PosInicio::~PosInicio()
{
}

void PosInicio::init()
{
	//Siempre sera a la izquierda, asi que comprobara que a su derecha haya pasillo
	while (pMapa->getInMapa(pos.mY, pos.mX+1) != EMPTY)
	{
		pos.mY = randomint(1, MAPHEIGHT);
	}
}

void PosInicio::update()
{
}

void PosInicio::render(Video_PTC* r)
{
	r->DrawPixel(pos.mX, pos.mY + 1, 0xFF0000);
	r->DrawPixel(pos.mX, pos.mY, 0xFF0000);
	r->DrawPixel(pos.mX, pos.mY - 1, 0xFF0000);
}
