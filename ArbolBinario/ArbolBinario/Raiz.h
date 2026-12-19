#pragma once
#include <iostream>
#include <string>
#include <sstream>
using namespace std;
template<class T>
class Raiz
{
private:
	Raiz<T>* izq;
	Raiz<T>* der;
	Raiz<T>* padre;
	T dato;
	int Nnodos;
public:
	Raiz(T dato);
	~Raiz();
	T getDato();
	void setDato(T dato);
	Raiz<T>* getIzq();
	Raiz<T>* getDer();
	Raiz<T>* getPadre();
	void setIzq(Raiz<T>* izq);
	void setDer(Raiz<T>* der);
	void setPadre(Raiz<T>* padre);
	int contarNodos();
	int contarNiveles();
	void inOrden(Raiz<T>* raiz);
	void preOrden(Raiz<T>* raiz);
	void postOrden(Raiz<T>* raiz);
};

template<class T>
Raiz<T>::Raiz(T dato)
{
	this->dato = dato;
	izq = NULL;
	der = NULL;
	padre = NULL;
	Nnodos = 0;
}

template<class T>
Raiz<T>::~Raiz()
{
}

template<class T>
 T Raiz<T>::getDato()
{
	return dato;
}

template<class T>
 void Raiz<T>::setDato(T dato)
{
	this->dato = dato;
}

template<class T>
 Raiz<T>* Raiz<T>::getIzq()
{
	return izq;
}

template<class T>
inline Raiz<T>* Raiz<T>::getDer()
{
	return der;
}

template<class T>
 Raiz<T>* Raiz<T>::getPadre()
{
	return padre;
}

template<class T>
 void Raiz<T>::setIzq(Raiz<T>* izq)
{
	this->izq = izq;
}

template<class T>
 void Raiz<T>::setDer(Raiz<T>* der)
{
	this->der = der;
}

template<class T>
 void Raiz<T>::setPadre(Raiz<T>* padre)
{
	this->padre = padre;
}

template<class T>
int Raiz<T>::contarNodos()
{
	if (izq == NULL && der == NULL) {
		return 1;
	}
	int nodosIzq = 0;
	int nodosDer = 0;
	if (izq != NULL) {
		nodosIzq = izq->contarNodos();
	}
	if (der != NULL) {
		nodosDer = der->contarNodos();
	}
	return nodosIzq + nodosDer + 1;
}

template<class T>
int Raiz<T>::contarNiveles()
{
	if (izq == NULL && der == NULL) {
		return 1;
	}
	if (izq==NULL) {
		return der->contarNiveles() + 1;
	}
	if (der == NULL) {
		return izq->contarNiveles() + 1;
	}
	int A1 = izq->contarNiveles();
	int A2 = der->contarNiveles();
	if (A1 > A2) {
		return A1 + 1;
	}
	else {
		return A2 + 1;
	}
}

template<class T>
 void Raiz<T>::inOrden(Raiz<T>* raiz)
{
	 if (raiz != nullptr) {
		 inOrden(raiz->izq);
		 cout << raiz->dato << " ";
		 inOrden(raiz->der);
	 }
}

template<class T>
 void Raiz<T>::preOrden(Raiz<T>* raiz)
{
	 if (raiz != nullptr) {
		 cout << raiz->dato << " ";
		 preOrden(raiz->izq);
		 preOrden(raiz->der);
	 }
}

template<class T>
 void Raiz<T>::postOrden(Raiz<T>* raiz)
{
	 if (raiz != nullptr) {
		 postOrden(raiz->izq);
		 postOrden(raiz->der);
		 cout << raiz->dato << " ";
	 }
}
