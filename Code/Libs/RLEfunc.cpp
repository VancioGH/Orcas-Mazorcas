#include "RLEfunc.h"
#include <iostream>

void RLEdata(std::vector<int> *RLE, int unidad, int byteKey, int NvecesRLE) {
	// Caso el byte a guardar coincide con el byteKey
	if (unidad == byteKey) {
		switch (NvecesRLE) {
		case 1:
		case 2:
			RLE->push_back(byteKey);
			RLE->push_back(NvecesRLE);
			break;
		default:
			RLE->push_back(byteKey);
			RLE->push_back(NvecesRLE);
			RLE->push_back(unidad);
			break;
		}
	}
	else {
		// Caso Dato solo
		switch (NvecesRLE) {
		case 1:
			RLE->push_back(unidad);
			break;
		case 2:
			RLE->push_back(unidad);
			RLE->push_back(unidad);
			break;
		case 3:
			RLE->push_back(unidad);
			RLE->push_back(unidad);
			RLE->push_back(unidad);
			break;
		default:
			// Caso compresion de Dato  > 3 veces hasta N veces
			RLE->push_back(byteKey);
			RLE->push_back(NvecesRLE);
			RLE->push_back(unidad);
			break;
		}
	}
}

void ComprimirBytesRLE2(std::vector<int> *data, std::vector<int> *RLE) {
	std::cout << "Generant pixels en compresió RLE...\n";
	// Buscar byte clave - byteKey
	std::vector<int> vecesByte;
	vecesByte.resize(256, 0);
	int totalData = (int)data->size();
	int totalByte = (int)vecesByte.size();
	for (int i = 0; i < totalData; i++) {
		vecesByte[data->at(i)] ++;
	}
	int byteKey = 0;
	int byteValue = 65535;
	for (int i = 0; i < totalByte; i++) {
		if (vecesByte[i] < byteValue) {
			byteKey = i;
			byteValue = vecesByte[i];
		}
	}
	RLE->push_back(byteKey);
	// Recorrido y busqueda de repeitciones
	int unidad = data->at(0);
	int NvecesRLE = 0;
	for (int i = 0; i < totalData; i++) {
		if (data->at(i) == unidad) {
			NvecesRLE++;
		}
		else {
			// Compresion RLE
			RLEdata(RLE, unidad, byteKey, NvecesRLE);
			NvecesRLE = 1;
			unidad = data->at(i);
		}
		if (NvecesRLE == 256) {
			// Caso compresion de Dato ya lleva 255 repeticiones
			RLE->push_back(byteKey);
			RLE->push_back(255);
			RLE->push_back(unidad);
			NvecesRLE = 1;
		}
	}
	// Tratamiento del ultimo bloque tras el recorrido
	RLEdata(RLE, unidad, byteKey, NvecesRLE);
	// Codigo de fin
	RLE->push_back(byteKey);
	RLE->push_back(0);
	float ratio = (100.0f * RLE->size()) / totalData;
	std::cout << "   Compresio: " << totalData << " -> " << RLE->size() << " (" << (100 - ratio) << "% Compres)\n";
	std::cout << "OK!\n";
}
