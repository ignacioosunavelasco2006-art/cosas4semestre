#include "Nodo.h"

Nodo::Nodo()
{
	cont = 0;
	finpalabra = false;
	for (int k = 0; k < 26; k++)
		arr[k] = nullptr;
}

Nodo::~Nodo()
{
	for (int k = 0; k < 26; k++)
		delete arr[k];   
}

bool Nodo::getFinPalabra()
{
	return finpalabra;
}

void Nodo::setFinPalabra(bool finpalabra)
{
	this->finpalabra = finpalabra;
}

Nodo** Nodo::getArr()
{
	return arr;
}

int Nodo::getCont()
{
	return cont;
}

void Nodo::setCont(int cont)
{
	this->cont = cont;
}

Nodo* Nodo::getHijo(int pos)
{
	return arr[pos];
}

void Nodo::setHijo(int pos, Nodo* nodo)
{
	arr[pos] = nodo;
}

bool Nodo::tieneHijos()
{
	for (int k = 0; k < 26; k++)
		if (arr[k] != nullptr)
			return true;
	return false;
}