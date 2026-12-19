#pragma once
#include "Nodo.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;
template <class T>
class avl
{
private:
	Nodo<T>* raiz;
public:
	avl();
	~avl();
	Nodo<T>*& getRaiz();
	bool insertar(T dato, Nodo<T>*& nodo);
	int contarNodos();
	int calcularAltura();
	void mostrarInOrder();
	void rotarDerComp(Nodo<T>*& nodo);
	void rotarIzqComp(Nodo<T>*& nodo);
	void rotarIzqSimp(Nodo<T>*& nodo);
	void rotarDerSimp(Nodo<T>*& nodo);
	void eliminarTodo(Nodo<T>*& nodo);
	void leertxt();
	void rotarIzquierda(Nodo<T>*& nodo);
	void rotarDerecha(Nodo<T>*& nodo);
};

template<class T>
 avl<T>::avl()
{
	 raiz = NULL;
}

 template<class T>
  avl<T>::~avl()
 {
	  eliminarTodo(raiz);
 }

  template<class T>
  inline Nodo<T>*& avl<T>::getRaiz()
  {
	  // TODO: Insertar una instrucción "return" aquí
	  return raiz;
  }

  template<class T>
  void avl<T>::rotarIzquierda(Nodo<T>*& nodo)
  {
	  Nodo<T>* aux = nodo;
	  Nodo<T>* flotante = nodo->getDer()->getIzq();
	  nodo = nodo->getDer();
	  nodo->setIzq(aux);
	  aux->setDer(flotante);
  }

  template<class T>
  void avl<T>::rotarDerecha(Nodo<T>*& nodo)
  {
	  Nodo<T>* aux = nodo;
	  Nodo<T>* flotante = nodo->getIzq()->getDer();
	  nodo = nodo->getIzq();
	  nodo->setDer(aux);
	  aux->setIzq(flotante);
  }

  template<class T>
  bool avl<T>::insertar(T dato, Nodo<T>*& nodo)
  {
	  bool cont = false;
	  if (nodo == NULL) {
		  nodo = new Nodo<T>(dato);
		  nodo->setFac(0);
		  nodo->getIzq() = NULL;
		  nodo->getDer() = NULL;
		  cont = true;
	  }
	  else if (dato == nodo->getDato()) {
		  cont = false;                       
	  }
	  else if (dato < nodo->getDato()) {
		  cont = insertar(dato, nodo->getIzq());
		  if (cont == true) {
			  nodo->setFac(nodo->getFac() + 1);
			  if (nodo->getFac() == 0) {
				  cont = false;
			  }
			  else if (nodo->getFac() == 2) {
				  cont = false;
				  if (nodo->getIzq()->getFac() == 1)
					  rotarDerSimp(nodo);
				  else
					  rotarDerComp(nodo);
			  }
		  }
	  }
	  else {
		  cont = insertar(dato, nodo->getDer());
		  if (cont == true) {
			  nodo->setFac(nodo->getFac() - 1);
			  if (nodo->getFac() == 0) {
				  cont = false;
			  }
			  else if (nodo->getFac() == -2) {
				  cont = false;
				  if (nodo->getDer()->getFac() == -1)
					  rotarIzqSimp(nodo);
				  else
					  rotarIzqComp(nodo);
			  }
		  }
	  }
	  return cont;
  }

  template<class T>
   int avl<T>::contarNodos()
  {
	  int cont = 0;
	  if (raiz != NULL)
	  {
		  cont++;
		  if (raiz->getIzq() != NULL)
		  {
			  avl<T> aux;
			  aux.raiz = raiz->getIzq();
			  cont += aux.contarNodos();
			  aux.raiz = NULL;
		  }
		  if (raiz->getDer() != NULL)
		  {
			  avl<T> aux;
			  aux.raiz = raiz->getDer();
			  cont += aux.contarNodos();
			  aux.raiz = NULL;
		  }
	  }
	  return cont;
  }

  template<class T>
   int avl<T>::calcularAltura()
  {
	  int altIzq = 0, altDer = 0;
	  if (raiz != NULL)
	  {
		  if (raiz->getIzq() != NULL)
		  {
			  avl<T> aux;
			  aux.raiz = raiz->getIzq();
			  altIzq = aux.calcularAltura();
			  aux.raiz = NULL;
		  }
		  if (raiz->getDer() != NULL)
		  {
			  avl<T> aux;
			  aux.raiz = raiz->getDer();
			  altDer = aux.calcularAltura();
			  aux.raiz = NULL;
		  }
		  int mayor;
		  if (altIzq > altDer) {
			  mayor = altIzq;
		  }
		  else {
			  mayor = altDer;
		  }
		  return 1 + mayor;
	  }
	  return 0;
  }

  template<class T>
   void avl<T>::mostrarInOrder()
  {
	  if (raiz != NULL)
	  {
		  if (raiz->getIzq() != NULL)
		  {
			  avl<T> aux;
			  aux.raiz = raiz->getIzq();
			  aux.mostrarInOrder();
			  aux.raiz = NULL;
		  }
		  cout << raiz->getDato() <<  endl;
		  if (raiz->getDer() != NULL)
		  {
			  avl<T> aux;
			  aux.raiz = raiz->getDer();
			  aux.mostrarInOrder();
			  aux.raiz = NULL;
		  }
	  }
  }

   template<class T>
    void avl<T>::rotarDerComp(Nodo<T>*& nodo)
   {
		int f = nodo->getIzq()->getDer()->getFac();
		rotarIzquierda(nodo->getIzq());
		rotarDerecha(nodo);

		if (f == -1) {
			nodo->getIzq()->setFac(1);
		}
		else {
			nodo->getIzq()->setFac(0);
		}

		if (f == 1) {
			nodo->getDer()->setFac(-1);
		}
		else {
			nodo->getDer()->setFac(0);
		}

		nodo->setFac(0);
   }

   template<class T>
    void avl<T>::rotarIzqComp(Nodo<T>*& nodo)
   {
		int f = nodo->getDer()->getIzq()->getFac();
		rotarDerecha(nodo->getDer());
		rotarIzquierda(nodo);

		if (f == -1) {
			nodo->getIzq()->setFac(1);
		}
		else {
			nodo->getIzq()->setFac(0);
		}

		if (f == 1) {
			nodo->getDer()->setFac(-1);
		}
		else {
			nodo->getDer()->setFac(0);
		}

		nodo->setFac(0);
   }

   template<class T>
    void avl<T>::rotarIzqSimp(Nodo<T>*& nodo)
   {
		Nodo<T>* viejo = nodo;
		rotarIzquierda(nodo);
		viejo->setFac(0);
		nodo->setFac(0);
   }

   template<class T>
    void avl<T>::rotarDerSimp(Nodo<T>*& nodo)
   {
		Nodo<T>* viejo = nodo;
		rotarDerecha(nodo);
		viejo->setFac(0);
		nodo->setFac(0);
   }

  template<class T>
   void avl<T>::eliminarTodo(Nodo<T>*& nodo)
  {
	   if (nodo != NULL) {
		   eliminarTodo(nodo->getIzq());
		   eliminarTodo(nodo->getDer());
		   delete nodo;
		   nodo = NULL;
	   }
  }

 template<class T>
  void avl<T>::leertxt()
 {
	 fstream arch("cien_anios_de_soledad.txt", ios::in);
	 if (!arch) {
		 cout << "No se pudo abrir el archivo" << endl;
	 }
	 string palabra;
	 while (arch >> palabra) {
		 string limpia;
		 for (char c : palabra) {
			 if (isalpha((unsigned char)c))
				 limpia += tolower((unsigned char)c);
		 }

		 if (!limpia.empty()) {
			 insertar(limpia, raiz);
		 }
	 }
 }
