#pragma once
#include <iostream>
#include <string>
#include <sstream>
using namespace std;
template<class T>
class Nodo
{
private:
    T dato;
    Nodo<T>* izq;
    Nodo<T>* der;
    int fac;
public:
    Nodo(T dato);
    ~Nodo();
	int getFac();
	void setFac(int fac);
    T getDato();
    Nodo<T>*& getIzq();
    Nodo<T>*& getDer();
    void setDer(Nodo<T>* der);
    void setDato(T dato);
    void setIzq(Nodo<T>* izq);
};

template<class T>
Nodo<T>::Nodo(T dato)
{
    this->dato = dato;
    this->izq = NULL;
    this->der = NULL;
}

template<class T>
Nodo<T>::~Nodo()
{
}

template<class T>
inline int Nodo<T>::getFac()
{
    return fac;
}

template<class T>
inline void Nodo<T>::setFac(int fac)
{
    this->fac = fac;
}


template<class T>
T Nodo<T>::getDato() {
    return dato;
}

template<class T>
Nodo<T>*& Nodo<T>::getIzq() {
    return izq;
}

template<class T>
Nodo<T>*& Nodo<T>::getDer() {
    return der;
}



template<class T>
void Nodo<T>::setDer(Nodo<T>* der) {
    this->der = der;
}

template<class T>
void Nodo<T>::setDato(T dato) {
    this->dato = dato;
}

template<class T>
void Nodo<T>::setIzq(Nodo<T>* izq) {
    this->izq = izq;
}

