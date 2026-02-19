//Documentos mios
//Utilidades
#include "Libs/tinyptc.h"
#include "Libs/ConsoleControl.h"
#include "Libs/definitions.h"
#include "Libs/TinyPTCUtils.h"
//Clases
#include "Libs/Map.h"
#include "Libs/Player.h"
#include "Libs/PosInicio.h"
#include "Libs/PosFinal.h"
#include "Libs/Enemy.h"
#include "Libs/Treasure.h"
#include "Libs/Weapon.h"

#include "Libs/Video_PTC.h"
//Librerias comunes
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <string>
#include <fstream>

int pixels[SCREENSIZE];

void initEnemy(std::vector<Enemy>* puntero, Map& map)
{
	//Asignar tamaño enemigos
	puntero->resize(8);
	//Bucle enemigos
	for (int i = 0; i < (int)puntero->size(); i++)
	{
		//Setear mapa
		puntero->at(i).setMapaPointer(&map);
		//Init
		puntero->at(i).init();
	}
}
void updateEnemy(std::vector<Enemy>* puntero)
{
	for (int i = 0; i < (int)puntero->size(); i++)
	{
		puntero->at(i).update();
	}
}
void renderEnemy(std::vector<Enemy>* puntero, Video_PTC* v)
{
	for (int i = 0; i < (int)puntero->size(); i++)
	{
		puntero->at(i).render(v);
	}
}

void initWeapon(std::vector<Weapon>* puntero, Map& map)
{
	puntero->resize(5);
	for (int i = 0; i < (int)puntero->size(); i++)
	{
		puntero->at(i).setMapaPointer(&map);

		puntero->at(i).init();
	}
}

void updateWeapon(std::vector<Weapon>* puntero)
{
	for (int i = 0; i < (int)puntero->size(); i++)
	{
		puntero->at(i).update();
	}
}

void renderWeapon(std::vector<Weapon>* puntero, Video_PTC* v)
{
	for (int i = 0; i < (int)puntero->size(); i++)
	{
		puntero->at(i).render(v);
	}
}



int main()
{
	//Semilla rand
	srand((unsigned int)time(0));
	//Tomar nombre por consola
	std::string name;
	std::cout << "Dame el nombre" << std::endl;
	std::cin >> name;
	//TinyPTC
	//if (!ptc_open("test", SCREENWIDTH, SCREENHEIGHT)) return 1;
	Video_PTC video(SCREENWIDTH, SCREENHEIGHT);
	char title[] = "TestVideo";
	video.open(title);
	video.zoom(5);
	video.ClearScreenColor(0);
	bool goexit = false;

	//gfxPTC* bubble;
	//bubble = text.loadGFX("./bubble.png");

	//Creacion de clases
	Map map;
	Player player;
	PosInicio posinicio;
	PosFinal posfinal;
	std::vector<Enemy> enemys;
	Treasure treasure;
	std::vector<Weapon> weapons;

	int color = 0xFFFF0E;
	int key = 0;
	int lastKey = 0;
	int keyMaxVelocity = 5;
	int keyVelocity = keyMaxVelocity;
	std::string frase;
	//Variables
	mPosXY menu = { 0 };
	menu.mX = 30;
	menu.mY = 30;
	int opcion = 1;
	bool end = false;
	bool endtotal = false;
	int repeat = 0;
	std::fstream fichero;
	bool mapgen = false;



	//Sets de mapa
	posinicio.setMapaPointer(&map);
	posfinal.setMapaPointer(&map);
	player.setMapaPointer(&map);

	//Sets Player
	player.setPosInicial(&posinicio);
	player.setFinal(&posfinal);
	player.setTreasure(&treasure);


	player.setWeapon(&weapons);
	player.setEnemy(&enemys);
	//Sets objetos

	treasure.setMapaPointer(&map);

	//Struct para datos del jugador
	int nom = 0;
	struct scores
	{
		std::string nombre;
		int puntos = 0;
	};
	//Vector que almacena los 10 primeros
	std::vector<scores>tabladatos;
	//Tomar datos del fichero
	scores datosf;
	int ptemp;
	std::string ntemp;
	//Variable para rotar datos y ordenarlos
	int t;
	//Abre fichero
	fichero.open("puntuacion.txt", std::ios::in);
	std::cout << fichero.eof();
	//Leer todo el fichero y guardarlo en el vector
	if (!fichero.is_open())
	{
		fichero.open("puntuacion.txt", std::ios::out);
	}
	else
	{


		while (!fichero.eof())
		{
			fichero >> ntemp >> ptemp;
			datosf.nombre = ntemp;
			datosf.puntos = ptemp;
			tabladatos.push_back(datosf);
		}
	}
	//Importante!! Cerrar el fichero
	fichero.close();
	//Pasar todos los nombres a mayusculas
		for (int j = 0; j < (int)tabladatos.size(); j++)
		{
			for (int i = 0; i < (int)tabladatos[j].nombre.length(); i++)
			{
				if ((tabladatos[j].nombre[i] >= 97) && (tabladatos[j].nombre[i] <= 122))
				{
					tabladatos[j].nombre[i] -= 32;
				}
				if (tabladatos[j].nombre[i] == -92 || tabladatos[j].nombre[i] == -91)
				{
					tabladatos[j].nombre[i] = 78;
				}

			}
		}
		//Ordenar de menor a mayor
		for (int i = 0; i < (int)tabladatos.size(); i++)
		{
			for (int j = 0; j < (int)tabladatos.size() - 1; j++)
			{
				if (tabladatos[j].puntos > tabladatos[j + 1].puntos)
				{
					t = tabladatos[j].puntos;
					tabladatos[j].puntos = tabladatos[j + 1].puntos;
					tabladatos[j + 1].puntos = t;
				}
			}
		}
		//Rotar vector para tener de mayor a menor
		std::reverse(tabladatos.begin(), tabladatos.end());
		//Eliminar duplicados
		for (int i = 0; i < (int)tabladatos.size(); i++)
		{
			for (int j = 0; j < (int)tabladatos.size(); j++)
			{
				if (tabladatos[i].nombre == tabladatos[j].nombre)
				{
					if (tabladatos[i].puntos > tabladatos[j].puntos)
					{
						tabladatos.erase(tabladatos.begin() + j);
						j--;
					}
				}
			}
		}
		//Guardar solo los 10 primeros
		tabladatos.resize(10);
	//Comienza bucle del juego
	while (!endtotal)
	{
		end = false;

		//Init
		map.init();
		//Generacion de mapa
		if (!mapgen)
		{

			map.generate();
		}

		if (mapgen)
		{
			//Generacion de mapa
			map.generate();
			//Sets de mapa
			posinicio.setMapaPointer(&map);
			posfinal.setMapaPointer(&map);
			player.setMapaPointer(&map);
			treasure.setMapaPointer(&map);
		}
		posinicio.init();
		posfinal.init();
		player.init();
		treasure.init();
		initWeapon(&weapons, map);
		repeat = 0;
		mapgen = true;

		//weapon.init();
		initEnemy(&enemys, map); //Init de todos los enemigos, lleva mapa para setearlo
		while (!end)
		{
			//Menu de opciones
			if (ptc_keyPress == 50)
			{
				opcion = 2;
			}
			else if (ptc_keyPress == 51)
			{
				opcion = 3;
			}
			else if (ptc_keyPress == 49)
			{
				opcion = 4;
			}
			switch (opcion)
			{
			case 1: //Menu principal
				video.ClearScreenColor(0);
				//video.DrawFillRect(2, 2, 90, 50, 0xFF00FF);
				frase = ".";
				for (int i = 0; i < 20; i++)
				{
				bool suma = false;
					video.DrawFillRect(randomint(1, 100), randomint(1, 60), randomint(1, 3), randomint(1, 3), color);
					if (suma)
					{
						color += 0x110011;
							//randomint(0x000000, 0xFFFFFF);
					}
					else if (!suma)
					{
						color -= 0x110011;
							randomint(0x000000, 0xFFFFFF);
					}
					if (color<0)
					{
						suma = true;
					}
					else if (suma>0xFFFFFF)
					{
						suma = false;
					}

				}

				frase = "ORCAS MAZORCAS";
				video.DrawFrase(frase, 8, 8);
				frase = "1: JUGAR";
				video.DrawFrase(frase, 11, 20);
				frase = "2: PUNTUACIONES";
				video.DrawFrase(frase, 14, 30);
				frase = "3: NO LO SE";
				video.DrawFrase(frase, 17, 40);
				if (ptc_keyPress == 27)
				{
					endtotal = true;
					end = true;
				}
				break;
			case 2: //Puntuaciones
				video.ClearScreenColor(0);
				//video.DrawFillRect(2, 2, 90, 50, 0xFF00FF);
				frase = "1: ";
				video.DrawFrase(frase, 11 - 7, 10 - 5);
				video.DrawFrase(tabladatos[0].nombre, 13, 10 - 5);
				frase = "2: ";
				video.DrawFrase(frase, 11 - 7, 20 - 5);
				video.DrawFrase(tabladatos[1].nombre, 13, 20 - 5);
				frase = "3: ";
				video.DrawFrase(frase, 11 - 7, 30 - 5);
				video.DrawFrase(tabladatos[2].nombre, 13, 30 - 5);
				frase = "4: ";
				video.DrawFrase(frase, 11 - 7, 40 - 5);
				video.DrawFrase(tabladatos[3].nombre, 13, 40 - 5);
				frase = "5: ";
				video.DrawFrase(frase, 11 - 7, 50 - 5);
				video.DrawFrase(tabladatos[4].nombre, 13, 50 - 5);
				frase = "6: ";
				video.DrawFrase(frase, 53 - 7, 10 - 5);
				video.DrawFrase(tabladatos[5].nombre, 55, 10 - 5);
				frase = "7: ";
				video.DrawFrase(frase, 53 - 7, 20 - 5);
				video.DrawFrase(tabladatos[6].nombre, 55, 20 - 5);
				frase = "8: ";
				video.DrawFrase(frase, 53 - 7, 30 - 5);
				video.DrawFrase(tabladatos[7].nombre, 55, 30 - 5);
				frase = "9: ";
				video.DrawFrase(frase, 53 - 7, 40 - 5);
				video.DrawFrase(tabladatos[8].nombre, 55, 40 - 5);
				frase = "10: ";
				video.DrawFrase(frase, 53 - 7, 50 - 5);
				video.DrawFrase(tabladatos[9].nombre, 55+5, 50 - 5);


				if (ptc_keyPress == 27)
				{
					opcion = 1;
					ptc_keyPress = 0;
				}
				break;
			case 3: //Sin funcion.
				video.ClearScreenColor(0);
				frase = "TACO";
				//video.DrawFillRect(2, 2, 90, 50, 0xFF00FF);
				video.DrawFrase(frase, 5, 10);
				if (ptc_keyPress == 27)
				{
					opcion = 1;
					ptc_keyPress = 0;
				}
				break;
			case 4: //Salida al juego
				video.ClearScreenColor(0);
				end = true;
				break;
			default:
				break;
			}
			video.update();
		}
		opcion = 1;
		end = false;
		while (ptc_keyPress != 27 && player.getStatus() == 0) // Mientras no presione ESC o el personaje pierda
		{

			//Updates
			updateEnemy(&enemys);
			player.update();
			treasure.update();
			updateWeapon(&weapons);
			video.ClearScreenColor(0);
			//RENDERS
			map.render(&video);
			posinicio.render(&video);
			posfinal.render(&video);
			player.render(&video);
			treasure.render(&video);
			renderWeapon(&weapons, &video);
			renderEnemy(&enemys, &video);
			video.update();
			ConsoleWait(70);

		}
		switch (player.getStatus())
		{
		case 1:
			//Victoria
			while (repeat == 0) //Presionar ESC para volver al menu
			{
				player.setStatus(0);
				video.ClearScreenColor(0);
				video.DrawPixel(player.getX(), player.getY(), 0x00CC00);
				frase = "HAS GANADO";
				//video.DrawFillRect(2, 2, 90, 50, 0xFF00FF);
				frase = "PUNTUACION: ";
				video.DrawFrase(frase, 15, 20);
				frase = std::to_string(player.score);
				video.DrawFrase(frase, 15, 30);
				video.DrawFrase(frase, 5, 10);
				frase = ":)";
				video.DrawFrase(frase, 5, 20);
				frase = "ESC PARA VOLVER";
				video.DrawFrase(frase, 5, 40);
				video.update();
				if (ptc_keyPress == 27)
				{
					repeat = 2;
					fichero.open("puntuacion.txt", std::ios::app);
					fichero << "\n" << name << "\n" << player.score;
					fichero.close();
					ptc_keyPress = 0;
				}
			}
			break;
		case 2:
			//Derrota
			while (repeat == 0)
			{
				player.setStatus(0);
				video.ClearScreenColor(0);
				frase = "HAS PERDIDO";
				//video.DrawFillRect(2, 2, 90, 50, 0xFF00FF);
				video.DrawFrase(frase, 5, 10);
				frase = ":(";
				video.DrawFrase(frase, 5, 20);
				frase = "PUNTUACION: ";
				video.DrawFrase(frase, 15, 20);
				frase = std::to_string(player.score);
				video.DrawFrase(frase, 15, 30);
				frase = "ESC PARA VOLVER";
				video.DrawFrase(frase, 5, 40);
				video.DrawPixel(player.getX(), player.getY(), 0x990000);
				video.update();
				if (ptc_keyPress == 27)
				{
					repeat = 2;
					ptc_keyPress = 0;
					fichero.open("puntuacion.txt", std::ios::app);
					fichero << "\n" << name << "\n" << player.score;
					fichero.close();
					
				}
			}
			break;
		default:
			break;
		}


	}
	std::cout << "Hola" << std::endl;
	ptc_close();
	return 0;
}
