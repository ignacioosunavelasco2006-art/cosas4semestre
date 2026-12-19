#pragma once
#include <set>
#include <array>
#include <random>
#define MAX 201
using namespace std;
class Grafo
{
private:
	multiset<int> ar[MAX];   
	bool activo[MAX] = {};     
	vector<int> miembros[MAX]; 
	int n = 0;                 
	int vivos = 0;             
	int cont=0;
public:
	void leerArchivo();                
	void Mostrar();                      
	void insertarArista(int a, int b);
	void contraccion(int a, int b);      
	void contraccionAleatoria();         
	void minimo();                       
	int  verticesVivos() const { return vivos; }
	int  corte() const;
	void elegirArista(int& a, int& b, mt19937& gen);
};

