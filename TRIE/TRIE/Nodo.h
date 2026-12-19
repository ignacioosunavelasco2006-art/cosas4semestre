#pragma once
#include <iostream>
#include <string>
#include <sstream>
using namespace std;
class Nodo
{
private:
	bool finpalabra;
	Nodo* arr[26];
	int cont;
public:
	Nodo();
	~Nodo();
	bool tieneHijos();
	bool getFinPalabra();
	void setFinPalabra(bool finpalabra);
	void setHijo(int pos, Nodo* nodo);
	Nodo* getHijo(int pos);
	Nodo** getArr();
	int getCont();
	void setCont(int cont);
};

