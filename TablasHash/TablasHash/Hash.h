#pragma once
#include "Lista8.h"
#include <fstream>
#include <math.h>
#include <vector>
#define TAM 93000
using namespace std;
class Hash
{
private:
	string el;
	Lista<string> arr[TAM];
	float a = 0.61803398875;
public:
	void quitarTildes(string &palabra);
	void leertxt();
	void leertxtMult();
	void insertarPal(string pal);
	void insertarMult(string pal);
	int buscarPal(string pal);
	void Mostrar();
	int funcRes(string pal);
	int Funcfloor(string pal);
	void cmp(string el);
	void colisiones();
};

