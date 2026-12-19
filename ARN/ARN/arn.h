#pragma once
#include <fstream>
#include <algorithm>
#include <cctype>
#include "Nodo.h"
template <class T>
class arn
{
private:
		Nodo<T>* raiz;
		void eliminarTodo(Nodo<T>*& nodo);
public:
	arn();
	~arn();
	Nodo<T>*& getRaiz();
	void insertarD(T dato);
	void insertar(T dato, Nodo<T>*& nodo, bool& cont, string& paridad, string& lado);
	void rotarIzquierda(Nodo<T>*& nodo);
	void rotarDerecha(Nodo<T>*& nodo);
	int contarNodos();
	int calcularAltura();
	void mostrarInOrder();
	Nodo<T>* buscar(T dato);
	void eliminarTodo();
	bool verificarRojos(Nodo<T>* nodo);
	void leerTexto();
};

template<class T>
 void arn<T>::eliminarTodo(Nodo<T>*& nodo)
{
	if (nodo != NULL) {
		eliminarTodo(nodo->getIzq());
		eliminarTodo(nodo->getDer());
		delete nodo;
		nodo = NULL;
	}
}
template<class T>
void arn<T>::insertarD(T dato)
{
	bool b = false;
	string p, l;
	insertar(dato, raiz, b, p, l);
	raiz->setColor('N');
}
template<class T>
 arn<T>::arn()
{
	 raiz = NULL;
}

template<class T>
 arn<T>::~arn()
{
}

 template<class T>
 inline Nodo<T>*& arn<T>::getRaiz()
 {
	 return raiz;
 }

 template<class T>
 void arn<T>::insertar(T dato, Nodo<T>*& nodo, bool& cont, string& paridad, string& lado)
 {
	 if (nodo == NULL) {
		 nodo = new Nodo<T>(dato);
		 nodo->setColor('R');
		 cont = true;
		 paridad = "Par";
	 }
	 else if (dato < nodo->getDato()) {
		 insertar(dato, nodo->getIzq(), cont, paridad, lado);
		 if (cont) {
			 if (paridad == "Par") {
				 if (nodo->getColor() == 'N') cont = false;
				 else { paridad = "Impar"; lado = "Izquierdo"; }
			 }
			 else {
				 if (nodo->getDer() != NULL && nodo->getDer()->getColor() == 'R') {
					 nodo->getIzq()->setColor('N');
					 nodo->getDer()->setColor('N');
					 nodo->setColor('R');
					 paridad = "Par";
				 }
				 else {
					 cont = false;
					 if (lado == "Derecho")
						 rotarIzquierda(nodo->getIzq());
					 nodo->getIzq()->setColor('N');
					 nodo->setColor('R');
					 rotarDerecha(nodo);
				 }
			 }
		 }
	 }
	 else if (dato > nodo->getDato()) {
		 insertar(dato, nodo->getDer(), cont, paridad, lado);
		 if (cont) {
			 if (paridad == "Par") {
				 if (nodo->getColor() == 'N') cont = false;
				 else { paridad = "Impar"; lado = "Derecho"; }
			 }
			 else {
				 if (nodo->getIzq() != NULL && nodo->getIzq()->getColor() == 'R') {
					 nodo->getIzq()->setColor('N');
					 nodo->getDer()->setColor('N');
					 nodo->setColor('R');
					 paridad = "Par";
				 }
				 else {
					 cont = false;
					 if (lado == "Izquierdo")
						 rotarDerecha(nodo->getDer());
					 nodo->getDer()->setColor('N');
					 nodo->setColor('R');
					 rotarIzquierda(nodo);
				 }
			 }
		 }
	 }
	 else cont = false;
 }

template<class T>
 void arn<T>::rotarIzquierda(Nodo<T>*& nodo)
{
	 Nodo<T>* aux = nodo;
	 Nodo<T>* flotante = nodo->getDer()->getIzq();
	 nodo = nodo->getDer();
	 nodo->setIzq(aux);
	 aux->setDer(flotante);
}

template<class T>
void arn<T>::rotarDerecha(Nodo<T>*& nodo)
{
	Nodo<T>* aux = nodo;
	Nodo<T>* flotante = nodo->getIzq()->getDer();
	nodo = nodo->getIzq();
	nodo->setDer(aux);
	aux->setIzq(flotante);
}

template<class T>
 int arn<T>::contarNodos()
{
	int cont = 0;
	if (raiz != NULL)
	{
		cont++;
		if (raiz->getIzq() != NULL)
		{
			arn<T> aux;
			aux.raiz = raiz->getIzq();
			cont += aux.contarNodos();
			aux.raiz = NULL;
		}
		if (raiz->getDer() != NULL)
		{
			arn<T> aux;
			aux.raiz = raiz->getDer();
			cont += aux.contarNodos();
			aux.raiz = NULL;
		}
	}
	return cont;
}

 template<class T>
 int arn<T>::calcularAltura()
 {
	 int altIzq = 0, altDer = 0;
	 if (raiz != NULL)
	 {
		 if (raiz->getIzq() != NULL)
		 {
			 arn<T> aux;
			 aux.raiz = raiz->getIzq();
			 altIzq = aux.calcularAltura();
			 aux.raiz = NULL;
		 }
		 if (raiz->getDer() != NULL)
		 {
			 arn<T> aux;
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
 void arn<T>::mostrarInOrder()
 {
	 if (raiz != NULL)
	 {
		 if (raiz->getIzq() != NULL)
		 {
			 arn<T> aux;
			 aux.raiz = raiz->getIzq();
			 aux.mostrarInOrder();
			 aux.raiz = NULL;
		 }
		 cout << raiz->getDato() << "(" << raiz->getColor() << ") " << endl;
		 if (raiz->getDer() != NULL)
		 {
			 arn<T> aux;
			 aux.raiz = raiz->getDer();
			 aux.mostrarInOrder();
			 aux.raiz = NULL;
		 }
	 }
 }

 template<class T>
 Nodo<T>* arn<T>::buscar(T dato)
 {
	 Nodo<T>* resultado = nullptr;
	 if (raiz != NULL)
	 {
		 if (dato == raiz->getDato())
		 {
			 resultado = raiz;
		 }
		 else if (dato < raiz->getDato())
		 {
			 if (raiz->getIzq() != NULL)
			 {
				 arn<T> aux;
				 aux.raiz = raiz->getIzq();
				 resultado = aux.buscar(dato);
				 aux.raiz = NULL;
			 }
		 }
		 else
		 {
			 if (raiz->getDer() != NULL)
			 {
				 arn<T> aux;
				 aux.raiz = raiz->getDer();
				 resultado = aux.buscar(dato);
				 aux.raiz = NULL;
			 }
		 }
	 }
	 return resultado;
 }

 template<class T>
 void arn<T>::eliminarTodo()
 {
	 eliminarTodo(raiz);
 }

 template<class T>
 bool arn<T>::verificarRojos(Nodo<T>* nodo)
 {
	 if (nodo == NULL)
		 return true;
	 if (nodo->getColor() == 'R') {
		 if (nodo->getIzq() != NULL && nodo->getIzq()->getColor() == 'R')
			 return false;
		 if (nodo->getDer() != NULL && nodo->getDer()->getColor() == 'R') 
			 return false;
	 }
	 return verificarRojos(nodo->getIzq()) && verificarRojos(nodo->getDer());
 }

  template<class T>
  void arn<T>::leerTexto()
  {
	  fstream arch("cien_anios_de_soledad.txt", ios::in);
	  if (!arch) {
		  cout << "No se pudo abrir el archivo" << endl;
		  return;
	  }
	  string palabra;
	  while (arch >> palabra) {
		  string limpia;
		  for (unsigned char c : palabra)
			  if (!ispunct(c))
				  limpia += tolower(c);
		  if (!limpia.empty())
			  insertarD(limpia);
	  }
  }