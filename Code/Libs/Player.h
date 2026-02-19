#pragma once
#include <vector>
#include "Map.h"
#include "definitions.h"
#include "PosInicio.h"
#include "PosFinal.h"
#include "Treasure.h"
#include "Weapon.h"
#include <vector>
#include "Enemy.h"
#include "Video_PTC.h"
class Player
{
	mPosXY pos;
	Map* pMapa;
	PosInicio* inicial;
	PosFinal* final;
	Treasure* pTreasure;
	std::vector<Weapon>* pWeapons;
	std::vector<Enemy>* pEnemys;
	obj objeto;
	int color;
	int weaponum;
	int enemynum;
	bool collision;
	int endgame;
	
	
public:
	int score;

	Player();
	~Player();

	void init();
	void update();
	void render(Video_PTC* r);

	int getX() { return pos.mX; }
	int getY() { return pos.mY; }
	void setX(int valor) { pos.mX = valor; }
	void setY(int valor) { pos.mY = valor; }
	
	
	//void setEmpty(std::vector<entityType> mapa[MAPWIDTH][MAPHEIGHT]) { mpEmpty = puntero; };
	void setMapaPointer(Map* originalMap) { pMapa = originalMap; }
	void setPosInicial(PosInicio* inicio) { inicial = inicio; }
	void setFinal(PosFinal* f) { final = f; }
	void setTreasure(Treasure* tesoro) { pTreasure = tesoro; }
	void setWeapon(std::vector<Weapon>* armas) { pWeapons = armas; }
	void setEnemy(std::vector<Enemy>* enemigos) { pEnemys = enemigos; }
	int getStatus() { return endgame; }
	void setStatus(int valor) { endgame = valor; }

};

