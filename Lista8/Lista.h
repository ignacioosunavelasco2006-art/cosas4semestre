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
	int insertar_principio(T dato);
	int insertar_fin(T dato);
	bool eliminar_prin();
	bool eliminar_fin();
	Nodo<T>* buscarRec(T dato, Nodo<T>* extra);
	void MostrarLista();
	void MostrarRec(Nodo<T>* aux);
	void MostrarRecList();
	Nodo<T>* getPRi();
	Nodo<T>* BuscarPos(int pos);
	T*& operator[](int pos);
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
 int Lista<T>::insertar_fin(T dato)
{
	if (primerNodo == NULL && ultNodo == NULL) {
		ultNodo = new Nodo<T>(dato);
		primerNodo = ultNodo;
	}
	else {
		ultNodo->setAnt(new Nodo<T>(dato));
		ultNodo->getAnt()->setSig(ultNodo);
		ultNodo = ultNodo->getAnt();
	}
	tam++;
	return 0;
}

template<class T>
 bool Lista<T>::eliminar_prin()
{
	bool res = true;
	if (primerNodo == NULL) {
		res = false;
	}
	else if (primerNodo == ultNodo) {
		delete primerNodo;
		primerNodo = NULL;
		ultNodo = NULL;
	}
	else {
		Nodo<T>* aux = primerNodo->getSig();
		delete primerNodo;
		primerNodo = aux;
		primerNodo->setAnt(NULL);
	}
	tam--;
	return res;
}

 template<class T>
  bool Lista<T>::eliminar_fin()
 {
	 bool res = true;
	 if (ultNodo == NULL) {
		 res = false;
	 }
	 else if (ultNodo == primerNodo) {
		 delete ultNodo;
		 primerNodo = NULL;
		 ultNodo = NULL;
	 }
	 else {
		 Nodo<T>* aux = ultNodo->getSig();
		 delete ultNodo;
		 ultNodo = aux;
		 ultNodo->setAnt(NULL);
	 }
	 tam--;
	 return res;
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
   void Lista<T>::MostrarRec(Nodo<T>* aux)
  {
	   if (aux == NULL) {
		   cout << endl;
	   }
	   else {
		   cout << aux->getDato() << " ";
		   MostrarRec(aux->getSig());
	   }
  }

   template<class T>
    void Lista<T>::MostrarRecList()
   {
	   if (primerNodo == NULL) {
		   cout << "Lista vacia" << endl;
	   }
	   else {
		   MostrarRec(primerNodo);
	   }
   }

	template<class T>
	inline Nodo<T>* Lista<T>::getPRi()
	{
		return primerNodo;
	}

	template<class T>
	 Nodo<T>* Lista<T>::BuscarPos(int pos)
	{
		 Nodo<T>* res = primerNodo;
		 for (int i = 0;i < pos; i++) {
			 if (res == NULL) {
				 i = pos;
			 }
			 else {
				 res = res->getSig();
			 }
		 }
		return res;
	}

template<class T>
 T*& Lista<T>::operator[](int pos)
	 {
		 Nodo<T>* tmp = primerNodo;
		 for (int i = 0; i < pos; i++) {
			 tmp = tmp->getSig();
		 }
		 return tmp->getDato();
	 }