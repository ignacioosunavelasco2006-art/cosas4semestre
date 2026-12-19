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
    int cont=1;
public:
    Nodo(T dato);
    ~Nodo();
    int getCont();
    void setCont(int cont);
    T getDato();
    Nodo<T>* getIzq();
    Nodo<T>* getDer();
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
 int Nodo<T>::getCont()
{
    return cont;
}

template<class T>
 void Nodo<T>::setCont(int cont)
{
    this->cont = cont;
}

template<class T>
T Nodo<T>::getDato() { 
    return dato; 
}

template<class T>
Nodo<T>* Nodo<T>::getIzq() { 
    return izq;
}

template<class T>
Nodo<T>* Nodo<T>::getDer() { 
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

