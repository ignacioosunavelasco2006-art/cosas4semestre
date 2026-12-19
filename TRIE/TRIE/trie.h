#pragma once
#include "Nodo.h"

class trie
{
private:
	Nodo* raiz;
	bool eliminarRec(const char* pal, Nodo* R, int i);
	void mostrarDesde(Nodo* R, string actual);
public:
	trie() { raiz = new Nodo(); }
	~trie() { delete raiz; }
	Nodo* getRaiz() { return raiz; }
	void insertar(const char* pal, Nodo* R, int i);   
	bool buscar(const char* pal, Nodo* R, int i);     
	void eliminar(const char* pal);                 
	void mostrarPrefijo(const char* pre); 
	void ContarPalabras(Nodo* r);
};