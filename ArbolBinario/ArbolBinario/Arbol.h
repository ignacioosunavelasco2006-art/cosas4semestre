#pragma once
#include "Raiz.h"
#include <math.h>
#include <queue>
template <class T>
class Arbol
{
private:
	Raiz<T>* raiz;
public:
	Arbol();
	~Arbol();
	void insertar(T dato);
	int eliminar(T dato);
	int contarNodos();
	int contarNiveles();
	void mostrarInOrder();
	void mostrarPreOrder();
	void mostrarPostOrder();
	void recorrerNiveles();
};

template<class T>
 Arbol<T>::Arbol()
{
	 this->raiz = NULL;
 }

template<class T>
Arbol<T>::~Arbol()
{
}

template<class T>
 void Arbol<T>::insertar(T dato)
{
	 Raiz<T>* nuevo = new Raiz<T>(dato);
	 if(raiz == NULL) {
		 raiz = nuevo;
	 } 
	 else {
		 queue<Raiz<T>*> tras;
		 tras.push(raiz);
		 while(!tras.empty()){
			 Raiz<T>* actual = tras.front();
			 tras.pop();
			 if (actual->getIzq() == NULL) {
				 actual->setIzq(nuevo);
				 nuevo->setPadre(actual);
				 return;
			 }
			 else {
				 tras.push(actual->getIzq());
			 }if(actual->getDer()==NULL){
				 actual->setDer(nuevo);
				 nuevo->setPadre(actual);
				 return;
			 }
			 else {
				 tras.push(actual->getDer());
			 }
		 }
	 }
}

template<class T>
int Arbol<T>::eliminar(T dato)
{
	if (raiz == NULL){
		return -1;
}
	 queue<Raiz<T>*> cola;
	 cola.push(raiz);
	 while (!cola.empty()) {
		 Raiz<T>* actual = cola.front();
		 cola.pop();
		 if (actual->getDato() == dato) {
			 if (actual->getIzq() != NULL || actual->getDer() != NULL) {
				 return 0;                      
			 }
			 Raiz<T>* padre = actual->getPadre();
			 if (padre == NULL) {
				 raiz = NULL;
			 }
			 else if (padre->getIzq() == actual) {
				 padre->setIzq(NULL);
			 }
			 else {
				 padre->setDer(NULL);
			 }
			 delete actual;
			 return 1;
		 }
		 if (actual->getIzq() != NULL){
			 cola.push(actual->getIzq());
	 }
		 if (actual->getDer() != NULL){
			 cola.push(actual->getDer());
	 }
	 }
	 return -1;
}

template<class T>
 int Arbol<T>::contarNodos()
{
	 return raiz->contarNodos();
}

template<class T>
 int Arbol<T>::contarNiveles()
{
	return raiz->contarNiveles();
}

template<class T>
 void Arbol<T>::mostrarInOrder()
{
	 raiz->inOrden(raiz);
	 cout << endl;
}

template<class T>
 void Arbol<T>::mostrarPreOrder()
{
	 raiz->preOrden(raiz);
	 cout << endl;
}

template<class T>
 void Arbol<T>::mostrarPostOrder()
{
	 raiz->postOrden(raiz);
	 cout << endl;
}

 template<class T>
 void Arbol<T>::recorrerNiveles()
 {
	 if (raiz == NULL) {
		 return;
	 }
	 queue<Raiz<T>*> cola;
	 cola.push(raiz);
	 while (!cola.empty()) {
		 int nivelArbol = cola.size(); 
		 for (int k = 0; k < nivelArbol; k++) {
			 Raiz<T>* actual = cola.front();
			 cola.pop();
			 cout << actual->getDato() << " ";
			 if (actual->getIzq() != NULL)
				 cola.push(actual->getIzq());
			 if (actual->getDer() != NULL)
				 cola.push(actual->getDer());
		 }
		 cout << endl; 
	 }
 }
