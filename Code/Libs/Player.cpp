#include "Player.h"
#include "TinyPTCUtils.h"
#include "tinyptc.h"
#include "definitions.h"
#include "PosFinal.h"
#include "PosInicio.h"
#include <iostream>
#include <string>
#include "Treasure.h"


Player::Player()
{
	pos.mX = 0;
	pos.mY = 0;
	pMapa = nullptr;
	inicial = nullptr;
	final = nullptr;
	pTreasure = nullptr;
	pWeapons = nullptr;
	objeto = NONE;
	color = 0;
	weaponum = NULL;
	enemynum = 0;
	pEnemys = nullptr;
	collision = false;
	endgame = 0;
	score = 0;
}

Player::~Player()
{
}

void Player::init()
{
	//Siempre empezara en la posicion inicial
	pos = inicial->getPosInicio();
	endgame = 0;
}

void Player::update()
{
	std::string text="";
	color = 127;
	//posTreasure.mX=treasure.
	//Comprobar tecla

	Keys key = (Keys)(ptc_keyPress);
	switch (key)
	{
	case KEYRIGHT:
		//Comprobar si a donde voy hay paso
		//Right es especial porque es la unica que me puede llevar a la meta
		if ((pMapa->getInMapa(pos.mY, pos.mX+1) == EMPTY) || (pos.mX + 1 == final->getX() && pos.mY == final->getY()))
		{
			pos.mX++;
			score++;
		}
		break;
	case KEYDOWN:
		if (pMapa->getInMapa(pos.mY+1, pos.mX) == EMPTY)
		{
			pos.mY++;
			score++;
		}
		break;
	case KEYLEFT:
		if (pMapa->getInMapa( pos.mY, pos.mX-1) == EMPTY)
		{
			pos.mX--;
			score++;
		}
		break;
	case KEYUP:
		if (pMapa->getInMapa(pos.mY-1, pos.mX) == EMPTY)
		{
			pos.mY--;
			score++;
		}
		break;
	case SPACE:
		//Coger tesoro
		if (((pTreasure->getX() - pos.mX <= 1 && pTreasure->getX() - pos.mX >= -1) &&
				(pTreasure->getY() - pos.mY <= 1 && pTreasure->getY() - pos.mY >= -1)))
		{

			if (objeto!=NONE) //Si no tengo nada
			{
				
				color = 0;
			}
			
				pTreasure->boolIn();
				pTreasure->playerPosToTreasureX(pos.mX);
				pTreasure->playerPosToTreasureY(pos.mY);
				pTreasure->setObject(objeto);
			
		}
		for (int i = 0; i < (int)pWeapons->size(); i++)//Si tengo un arma
		{

			if 
				(((pWeapons->at(i).getX() - pos.mX <= 1 && pWeapons->at(i).getX() - pos.mX >= -1) && 
					(pWeapons->at(i).getY() - pos.mY <= 1 && pWeapons->at(i).getY() - pos.mY >= -1)))
			{
				if (objeto != NONE)
				{
					color = 0;
				}

					pWeapons->at(i).boolIn();
					pWeapons->at(i).playerPosToWeaponX(pos.mX);
					pWeapons->at(i).playerPosToWeaponY(pos.mY);
					pWeapons->at(i).setObject(objeto);
					weaponum = i;
			}
		}

		break;
	default:
		break;
	}
	for (int i = 0; i < (int)pEnemys->size(); i++)//Comprobar colisiones con el enemigo
	{
		if (pEnemys->at(i).checkCollision(pos.mX, pos.mY))
		{
			if (objeto==WEAPON || (randomint(0, 2) == 1))//Si tengo un arma o Si la suerte esta de mi lado
			{
				pEnemys->erase(pEnemys->begin() + i);//Eliminar al enemigo
				if (objeto == WEAPON) //Si tenia arma
				{
					//La quito
					objeto = NONE;
					pWeapons->at(weaponum).boolIn();
					pWeapons->erase(pWeapons->begin() + weaponum);
					score += 10;

				}
				//Como ya lo he eliminado se que no habran mas
				break;
			}
			else
			{
				//Si pierdo
				std::cout << "Has perdido" << std::endl;
				endgame = 2;
			}
		}
	}
	//Que no se pase del mapa, en teoria con el laberinto no deberia salir, pero por si acaso
	if (pos.mX>MAPWIDTH)
	{
		pos.mX = MAPWIDTH;
	}
	if (pos.mX<0)
	{
		pos.mX = 0;
	}
	if (pos.mY>MAPHEIGHT)
	{
		pos.mY = MAPHEIGHT;
	}
	if (pos.mY<0)
	{
		pos.mY = 0;
	}
	//Si llego a la meta
	if (pos.mX == final->getX() && pos.mY == final->getY())
	{
		if (objeto==TREASURE)//Si tengo el tesoro
		{
			endgame = 1;

		} 
	}
	pTreasure->playerPosToTreasureX(pos.mX);//Actualizar la posicion del tesoro
	pTreasure->playerPosToTreasureY(pos.mY);
	for (int i = 0; i < (int)pWeapons->size(); i++)//Actualizar todas las armas
	{
		if (i == weaponum)
		{
			pWeapons->at(i).playerPosToWeaponX(pos.mX);
			pWeapons->at(i).playerPosToWeaponY(pos.mY);
		}
		/*pWeapon->playerPosToWeaponX(pos.mX);
		pWeapon->playerPosToWeaponY(pos.mY);*/
	}
}

void Player::render(Video_PTC *r)
{
	std::string texto;
	texto = "OBJETO:";
	//r->DrawFillRect(50, 20,35, 20, 0xFF00FF);
	//r->DrawFillRect(50, 10, 35, 20, 0xFF00FF);
	r->DrawFrase(texto, 52, 22);
	r->DrawPixel(pos.mX, pos.mY, 0x2659FF);
	texto = std::to_string(score);
	r->DrawFrase(texto, 52, 12);
	if (objeto==TREASURE)
	{
		texto = "TESORO";
		
	}
	else if (objeto==WEAPON)
	{
		texto = "ARMA";
	}
	else
	{
		texto = "NADA";
	}
	r->DrawFrase(texto, 53, 30);
}
