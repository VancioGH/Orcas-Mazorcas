#include "Enemy.h"
#include "definitions.h"
#include "TinyPTCUtils.h"
#include <vector>

Enemy::Enemy()
{
	pos.mX = 0;
	pos.mY = 0;
	pMapa = nullptr;
	dir = 0;
}

Enemy::~Enemy()
{
}

void Enemy::init()
{
	//Posicion Random en mapa
	while (pMapa->getInMapa(pos.mY, pos.mX) != EMPTY)
	{
		pos.mX = randomint(1, MAPWIDTH);
		pos.mY = randomint(1, MAPHEIGHT);
	}
}

void Enemy::update()
{
	//Tomar direccion aleatoria de las posibles
	int randomdir = 0;
	std::vector<Direction> dirdisponibles;
	dirdisponibles.clear();
	if (pMapa->getInMapa(pos.mY - 1, pos.mX)==EMPTY) dirdisponibles.push_back(NORTH);
	if (pMapa->getInMapa(pos.mY + 1, pos.mX)==EMPTY) dirdisponibles.push_back(SOUTH);
	if (pMapa->getInMapa(pos.mY, pos.mX + 1)==EMPTY) dirdisponibles.push_back(EAST);
	if (pMapa->getInMapa(pos.mY, pos.mX - 1)==EMPTY) dirdisponibles.push_back(WEST);

	randomdir = randomint(0, dirdisponibles.size());
	randomdir = dirdisponibles[randomdir];
	Direction dir = (Direction)(randomdir);

	switch (dir)
	{
	case EAST:
		if (pMapa->getInMapa(pos.mY, pos.mX + 1) == EMPTY)
		{
			pos.mX++;
		}
		break;
	case SOUTH:
		if (pMapa->getInMapa(pos.mY + 1, pos.mX) == EMPTY)
		{
			pos.mY++;
		}
		break;
	case WEST:
		if (pMapa->getInMapa(pos.mY, pos.mX - 1) == EMPTY)
		{
			pos.mX--;
		}
		break;
	case NORTH:
		if (pMapa->getInMapa(pos.mY - 1, pos.mX) == EMPTY)
		{
			pos.mY--;
		}
		break;
	
	default:
		break;
	}
}



void Enemy::render(Video_PTC* r)
{
	
	r->DrawPixel(pos.mX, pos.mY, 0x6A4900);
}

bool Enemy::checkCollision(int x, int y)
{
	//Comprueba las posiciones del enemigo con el jugador
	if (pos.mX == x && pos.mY == y)
	{
		return true;
	}
	return false;
}
