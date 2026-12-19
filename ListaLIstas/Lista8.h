#pragma once
#include "Nodo.h"
template<class T>
class Lista
{
private:
	Nodo<T>* primerNodo;
	Nodo<T>* ultNodo;
public:
	Lista();
	~Lista();
	Nodo<T>* buscarLL(int res);
	int insetarFin(int res,string nombre);
	void Mostrar_LL();
	string BuscarPer(string nombre);
	void MostrarPer(int res);
	bool elimiarPersona(int res,string nombre);
};

template<class T>
 Lista<T>::Lista()
{
	 primerNodo = NULL;
	 ultNodo = NULL;
}

template<class T>
 Lista<T>::~Lista()
{
}

template<class T>
 Nodo<T>* Lista<T>::buscarLL(int res)
{
	Nodo<T>* extra=primerNodo;
	while (extra != NULL) {
		if (extra->getDato() == res) {
			return extra;
		}
		else {
			extra = extra->getSig();
		}
	}
	return nullptr;
}

template<class T>
 int Lista<T>::insetarFin(int res, string nombre)
{
	if (primerNodo == NULL) {
		primerNodo = new Nodo<T>(res);
		ultNodo = primerNodo;
		primerNodo->getL()->Insertarfin(nombre);
	}
	else {
		Nodo<T>* punt = buscarLL(res);
		if (punt == NULL) {
			punt = new Nodo<T>(res);
			ultNodo->setSig(punt);
			punt->setAnt(ultNodo);
			ultNodo = punt;
			ultNodo->getL()->Insertarfin(nombre);
		}
		else {
			punt->getL()->Insertarfin(nombre);
		}
	}
	return 0;
}

 template<class T>
 void Lista<T>::Mostrar_LL()
 {
	 if (primerNodo == NULL) {
		 cout << "Lista vacia" << endl;
	 }
	 else {
		 Nodo<T>* aux = primerNodo;
		 while (aux != NULL) {
			 cout <<"Numero de casa: " << aux->getDato() << " "<< "Residentes: ";
			 aux->getL()->mostrar();
			 cout << endl;
			 aux = aux->getSig();
		 }
		 cout << endl;
	 }
 }

 template<class T>
 string Lista<T>::BuscarPer(string nombre)
 {
	 Nodo<T>* aux = primerNodo;
	 while (aux != NULL) {
		 if (aux->getL()->buscar(nombre) != -1) {
			 return nombre;  
		 }
		 aux = aux->getSig();
	 }
	 return "";   
 }

 template<class T>
void Lista<T>::MostrarPer(int res)
 {
	 if (primerNodo == NULL) {
		 cout << "Lista vacia" << endl;
	 }
	 else {
		 Nodo<T>* aux = primerNodo;
		 bool encontrado = false;
		 while (aux != NULL) {
			 if (aux->getDato() == res) {
				 aux->getL()->mostrar();
				 cout << endl;
				 encontrado = true;
			 }
			 aux = aux->getSig();
		 }
		 if (!encontrado) {
			 cout << "No hay la residencia" << endl;
		 }
	 }
 }

template<class T>
 bool Lista<T>::elimiarPersona(int res, string nombre)
{
	Nodo<T>* aux = primerNodo;
	bool sol = true;
	while (aux != NULL && aux->getDato() != res) {
		aux = aux->getSig();
	}
	if (aux->getDato()==res) {
		sol = aux->getL()->eliminarRes(nombre);
	}
	else {
		sol = false;
	}
	return sol;
}
