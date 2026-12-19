#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include "Lista2.h"
using namespace std;
template<class T>
class Nodo
{
	T dato;
	Nodo<T>* ant;
	Nodo<T>* sig;
	Lista2* l;
public:
	Nodo(T dato);
	~Nodo();
	T getDato();
	Nodo<T>* getSig();
	Lista2* getL();
	void setL(Lista2* l);
	Nodo<T>* getAnt();
	void setSig(Nodo<T>* sig);
	void setAnt(Nodo<T>* ant);
	void setDAto(T* dato);
};

template<class T>
Nodo<T>::Nodo(T dato)
{
	this->dato = dato;
	sig = NULL;
	ant = NULL;
	l = new Lista2();
}

template<class T>
Nodo<T>::~Nodo()
{
	delete l;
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
inline Lista2* Nodo<T>::getL()
{
	return l;
}

template<class T>
inline void Nodo<T>::setL(Lista2* l)
{
	this->l = l;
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