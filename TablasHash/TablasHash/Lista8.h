#pragma once
#include "Nodo.h"
template<class T>
class Lista
{
private:
	Nodo<T>* primerNodo;
	Nodo<T>* ultNodo;
	int tam;
public:
	Lista();
	~Lista();
	Nodo<T>* getPrimer();
	int insertar_principio(T dato);
	Nodo<T>* buscarRec(T dato, Nodo<T>* extra);
	int buscarPal(T dato);
	void MostrarLista();
	int insertarCont(string el);
	int contarNodos();
	void mostrarRep();
};

template<class T>
Lista<T>::Lista()
{
	primerNodo = NULL;
	ultNodo = NULL;
	tam = 0;
}

template<class T>
Lista<T>::~Lista()
{
}
template<class T>
 Nodo<T>* Lista<T>::getPrimer()
{
	return primerNodo;
}
template<class T>
void Lista<T>::MostrarLista()
{
	if (primerNodo == NULL) {
		cout << "Lista vacia" << endl;
	}
	else {
		Nodo<T>* aux = primerNodo;
		while (aux != NULL) {
			cout << aux->getDato() << "  ";
			aux = aux->getSig();
		}
		cout << endl;
	}
}
template<class T>
int Lista<T>::insertar_principio(T dato)
{
	if (primerNodo == NULL && ultNodo == NULL) {
		primerNodo = new Nodo<T>(dato);
		ultNodo = primerNodo;
	}
	else {
		primerNodo->setAnt(new Nodo<T>(dato));
		primerNodo->getAnt()->setSig(primerNodo);
		primerNodo = primerNodo->getAnt();
	}
	tam++;
	return 0;
}

template<class T>
inline Nodo<T>* Lista<T>::buscarRec(T dato, Nodo<T>* extra)
{
	Nodo<T>* res;
	if (extra == NULL) {
		res = NULL;
	}
	else if (extra->getDato() == dato) {
		res = extra;
	}
	else {
		res = buscarRec(dato, extra->getSig());
	}
	return res;
}

template<class T>
 int Lista<T>::buscarPal(T dato)
{
	Nodo<T>* enc = buscarRec(dato,primerNodo);
	if (enc != NULL) {
		return enc->getCont();
	}
	else{
		return 0;
	}
}

template<class T>
 int Lista<T>::insertarCont(string el)
{
	 Nodo<T>* enc = buscarRec(el, primerNodo);

	 if (enc != NULL) {
		 enc->incrementar();
		 return enc->getCont();
	 }
	 insertar_principio(el);
	 primerNodo->incrementar();
	 return primerNodo->getCont();
	return 0;
}

 template<class T>
  int Lista<T>::contarNodos()
 {
	 int contador = 0;
	 Nodo<T>* actual = primerNodo;
	 while (actual != NULL) {
		 contador++;
		 actual = actual->getSig();
	 }
	 return contador;
 }

 template<class T>
  void Lista<T>::mostrarRep()
 {
	 Nodo<T>* aux = primerNodo;
	 while (aux != NULL) {
		 cout << aux->getDato() << ": " << aux->getCont() << endl;
		 aux = aux->getSig();
	 }
 }
