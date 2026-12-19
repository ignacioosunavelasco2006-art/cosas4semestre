#pragma once
#include <iostream>
#include <string>
#include <sstream>
using namespace std;
template<class T>
class Nodo
{
	T dato;
	Nodo<T>* ant;
	Nodo<T>* sig;
	int cont = 0;
public:
	Nodo(T dato);
	~Nodo();
	T getDato();
	Nodo<T>* getSig();
	Nodo<T>* getAnt();
	void setSig(Nodo<T>* sig);
	void setAnt(Nodo<T>* ant);
	void setDAto(T* dato);
	int incrementar();
	int getCont();
};

template<class T>
Nodo<T>::Nodo(T dato)
{
	this->dato = dato;
	sig = NULL;
	ant = NULL;
}

template<class T>
Nodo<T>::~Nodo()
{
}

template<class T>
T Nodo<T>::getDato()
{
	// TODO: Insertar una instrucción "return" aquí
	return dato;
}

template<class T>
Nodo<T>* Nodo<T>::getSig()
{
	return sig;
}

template<class T>
inline Nodo<T>* Nodo<T>::getAnt()
{
	return ant;
}

template<class T>
void Nodo<T>::setSig(Nodo<T>* sig)
{
	this->sig = sig;
}

template<class T>
inline void Nodo<T>::setAnt(Nodo<T>* ant)
{
	this->ant = ant;
}

template<class T>
void Nodo<T>::setDAto(T* dato)
{
	this->dato = dato;
}

template<class T>
inline int Nodo<T>::incrementar()
{
	return cont++;
}

template<class T>
inline int Nodo<T>::getCont()
{
	return cont;
}
