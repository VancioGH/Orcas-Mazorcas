#include "Map.h"
#include "TinyPTCUtils.h"
#include <vector>
#include "definitions.h"

Map::Map()
{
	//Volver todo el mapa un muro
	for (int y = 0; y < MAPWIDTH; y++)
	{
		for (int x = 0; x < MAPHEIGHT; x++)
		{
			mMapa[y][x] = WALL;
		}
	}
}

Map::~Map()
{
}

//comprueba si todo es true
bool nsew(bool nor, bool sur, bool est, bool oes)
{
	if (nor == true && sur == true && est == true && oes == true)
	{
		return true;
	}
	return false;
}

//Vuelve false todas las direcciones
void falsear(bool& n, bool& s, bool& e, bool& w)
{
	n = false;
	s = false;
	e = false;
	w = false;
}

//Vuelveo a la casilla anterior
mPosXY retorn(std::vector<mPosXY>& casillaretorno)
{
	return casillaretorno[casillaretorno.size() - 1];
}

void Map::generate()
{
	//Variables 
		//Medidas mapa logico const
		const int LOGICHEIGHT = MAPHEIGHT / 3;
		const int LOGICWIDTH = MAPWIDTH / 3;
		const int LOGICSIZE = LOGICHEIGHT * LOGICWIDTH;

		//Mapa Logico
		int mapLogic[LOGICHEIGHT][LOGICWIDTH] = { 0 };
		//Comprobar que sume los que no lo haya hecho
		bool suma[LOGICHEIGHT][LOGICWIDTH] = { false };
		//Guardar casillas
		std::vector <mPosXY> casillasRecorridas;
		casillasRecorridas.clear();
		//Posicion actual
		mPosXY pos = { 0, 0 };

		int contadorCasillas = 1;
		int randomdir = 0;
		//4 direcciones
		bool n = false;
		bool s = false;
		bool e = false;
		bool w = false;
		//All directions
		bool alldir = false;
	//Generador

	pos.mX = randomint(0, LOGICWIDTH);
	pos.mY = randomint(0, LOGICHEIGHT);
	suma[pos.mY][pos.mX] = true;
	std::vector<Direction> dirdisponibles;

	while (contadorCasillas < LOGICSIZE)
	{
		
		//Limpiar y tomar direcciones no usadas
		dirdisponibles.clear();
		if (!n) dirdisponibles.push_back(NORTH);
		if (!s) dirdisponibles.push_back(SOUTH);
		if (!e) dirdisponibles.push_back(EAST);
		if (!w) dirdisponibles.push_back(WEST);

		//Tomar direccion aleatoria de las posibles
		randomdir = (int)(randomint(0, dirdisponibles.size()));
		randomdir = dirdisponibles[randomdir];
		Direction dir = (Direction)(randomdir);

		switch (dir)
		{
		case SOUTH:
			//Si se sale del mapa
			if (pos.mY + 1 >= LOGICHEIGHT)
			{
				s = true;
			}
			else
			{
				//Si la casilla a la que debe ir esta manipulada
				if (mapLogic[pos.mY+1][pos.mX] != 0)
				{
					s = true;
				}
				else
				{
					//Ojo: explicacion densa
					//Pico de mi bloque a la direccion que voy
					mapLogic[pos.mY][pos.mX] |= SOUTH;
					//Pico el bloque al que quiero ir
					mapLogic[pos.mY + 1][pos.mX] |= NORTH;
					//Sumo el contador
					contadorCasillas++;
					//Booleano para contar todas las casillas
					suma[pos.mY + 1][pos.mX] = true;
					//Guardo posicion
					casillasRecorridas.push_back({ pos.mX, pos.mY });
					//Avanzo
					pos.mY++;
					//Vuelvo todas las direcciones a false
					falsear(n, s, e, w);
				}
			}
			//Booleano que comprueba si he intentado todas las direcciones
			alldir = nsew(n, s, e, w);
			//En caso de que pase
			if (alldir)
			{
				//Si ya he sumado el contador en mi posicion actual
				if (!suma[pos.mY][pos.mX])
				{
					//Sumo
					contadorCasillas++;
					//Vuelvo true
					suma[pos.mY][pos.mX] = true;
				}
				//Vuelvo a la posicion anterior
				pos = retorn(casillasRecorridas);
				//Tiro la posicion anterior
				casillasRecorridas.pop_back();
				//Vuelvo todo false
				falsear(n, s, e, w);
			}
			break;
		case NORTH:
			if (pos.mY - 1 < 0)
			{
				n = true;
			}
			else
			{
				if (mapLogic[pos.mY - 1][pos.mX] != 0)
				{
					n = true;
				}
				else
				{
					mapLogic[pos.mY][pos.mX] |= NORTH;
					mapLogic[pos.mY - 1][pos.mX] |= SOUTH;
					contadorCasillas++;
					suma[pos.mY - 1][pos.mX] = true;
					casillasRecorridas.push_back({ pos.mX, pos.mY });
					pos.mY--;
					falsear(n, s, e, w);

				}
			}
			alldir = nsew(n, s, e, w);
			if (alldir)
			{
				if (!suma[pos.mY][pos.mX])
				{
					contadorCasillas++;
					suma[pos.mY][pos.mX] = true;
				}
				pos = retorn(casillasRecorridas);
				casillasRecorridas.pop_back();
				falsear(n, s, e, w);
			}
			break;
		case EAST:
			if (pos.mX + 1 >= LOGICWIDTH)
			{
				e = true;
			}
			else
			{
				if (mapLogic[pos.mY][pos.mX + 1] != 0)
				{
					e = true;
				}
				else
				{
					mapLogic[pos.mY][pos.mX] |= EAST;
					mapLogic[pos.mY][pos.mX + 1] |= WEST;
					contadorCasillas++;
					suma[pos.mY][pos.mX + 1] = true;
					casillasRecorridas.push_back({ pos.mX, pos.mY });
					pos.mX++;
					falsear(n, s, e, w);
				}
			}
			alldir = nsew(n, s, e, w);
			if (alldir)
			{
				if (!suma[pos.mY][pos.mX])
				{
					contadorCasillas++;
					suma[pos.mY][pos.mX] = true;
				}
				pos = retorn(casillasRecorridas);
				casillasRecorridas.pop_back();
				falsear(n, s, e, w);
			}
			break;
		case WEST:
			if (pos.mX - 1 < 0)
			{
				w = true;
			}
			else
			{
				if (mapLogic[pos.mY][pos.mX - 1] != 0)
				{
					w = true;
				}
				else
				{
					mapLogic[pos.mY][pos.mX] |= WEST;
					mapLogic[pos.mY][pos.mX - 1] |= EAST;
					contadorCasillas++;
					suma[pos.mY][pos.mX - 1] = true;
					casillasRecorridas.push_back({ pos.mX, pos.mY });
					pos.mX--;
					falsear(n, s, e, w);
				}
			}
			alldir = nsew(n, s, e, w);
			if (alldir)
			{
				if (!suma[pos.mY][pos.mX])
				{
					contadorCasillas++;
					suma[pos.mY][pos.mX] = true;
				}
				pos = retorn(casillasRecorridas);
				casillasRecorridas.pop_back();
				falsear(n, s, e, w);
			}
			break;
		default:
			break;
		}

	}
		
	for (int y = 0; y < (int)LOGICHEIGHT; y++)
	{
		for (int x = 0; x < (int)LOGICWIDTH; x++)
		{
			int posMap = mapLogic[y][x];
			if (posMap & NORTH)
			{
				mMapa[y * 3][x * 3 + 1] = EMPTY;
			}
			if (posMap & SOUTH)
			{
				mMapa[y * 3 + 2][x * 3 + 1] = EMPTY;
			}
			if (posMap & EAST)
			{
				mMapa[y * 3 + 1][x * 3 + 2] = EMPTY;
			}
			if (posMap & WEST)
			{
				mMapa[y * 3 + 1][x * 3] = EMPTY;
			}
			if (posMap!=0)
			{
				mMapa[y * 3 + 1][x * 3 + 1] = EMPTY;
			}
		}
	}



}

void Map::init()
{
	//Volver todo wall
	for (int y = 0; y < (int)MAPWIDTH; y++)
	{
		for (int x = 0; x < (int)MAPHEIGHT; x++)
		{
			mMapa[y][x] = WALL;
		}
	}
}

void Map::update()
{
}

void Map::render(Video_PTC* r)
{
	for (int y = 0; y < (int)MAPHEIGHT; y++)
	{
		for (int x = 0; x < (int)MAPWIDTH; x++)
		{
			//Pintar segun corresponda cada pixel

			switch (mMapa[y][x])
			{
			case WALL:
				r->DrawPixel(x, y, 0x000000);
				break;
			case EMPTY:
				r->DrawPixel(x, y, 0x404040);
				break;
			default:
				break;
			}
		}
	}

}


