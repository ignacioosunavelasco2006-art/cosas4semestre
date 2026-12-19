#include "Grafo.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

static mt19937 rng(random_device{}());  
void Grafo::insertarArista(int a, int b)
{
	if (a < 0 || b < 0 || a >= MAX || b >= MAX) {
		cout << "Vertice fuera de rango (0 a " << MAX - 1 << ")." << endl;
		return;
	}
	if (a == b) return; 
	n = max(n, max(a, b) + 1);
	for (int v : { a, b })
		if (!activo[v]) { activo[v] = true; miembros[v] = { v }; vivos++; }
	ar[a].insert(b);
	ar[b].insert(a);
}

void Grafo::leerArchivo()
{
	ifstream f("MinCut.txt");
	if (!f) {
		cout << "No se encontro el archivo" << endl;
		return;
	}
	*this = Grafo();
	string linea;
	int aristas = 0;
	while (getline(f, linea)) {
		istringstream ss(linea);
		int v, w;
		if (!(ss >> v)) continue;
		while (ss >> w) {
			if (v < w) { 
				insertarArista(v, w); aristas++;
			}  
		}
	}
	cout << "Aristas leidas: " << aristas << "  (vertices: " << vivos << ")" << endl;
}
void Grafo::Mostrar()
{
	if (vivos == 0) {
		cout << "Grafo vacio." << endl; 
		return; 
	}
	size_t total = 0;
	for (int i = 0; i < n; i++) if (activo[i]) total += ar[i].size();
	cout << "Vertices: " << vivos << "   Aristas: " << total / 2 << endl;
	for (int i = 0; i < n; i++) {
		if (!activo[i]) continue;
		cout << i;
		if (miembros[i].size() > 1) {
			cout << " {";
			for (size_t k = 0; k < miembros[i].size(); k++)
				cout << (k ? "," : "") << miembros[i][k];
			cout << "}";
		}
		cout << " -> ";
		for (auto it = ar[i].begin(); it != ar[i].end(); it = ar[i].upper_bound(*it)) {
			size_t c = ar[i].count(*it);
			cout << *it;
			if (c > 1) cout << "(x" << c << ")";
			cout << " ";
		}
		cout << endl;
	}
}
void Grafo::contraccion(int a, int b)
{
	ar[a].erase(b);                              
	vector<int> vecinos(ar[b].begin(), ar[b].end()); 
	for (int w : vecinos) {
		if (w == a) continue;
		ar[w].erase(ar[w].find(b));              
		ar[w].insert(a);                         
		ar[a].insert(w);
	}
	ar[b].clear();
	activo[b] = false;
	vivos--;
	miembros[a].insert(miembros[a].end(), miembros[b].begin(), miembros[b].end());
}

void Grafo::contraccionAleatoria()
{
	if (vivos < 3) { cout << "Ya quedan 2 vertices o menos." << endl; return; }
	int a, b;
	elegirArista(a, b, rng);
	cout << "Arista elegida: (" << a << "," << b << ") -> " << b << " se fusiona en " << a << endl;
	contraccion(a, b);
}

int Grafo::corte() const
{
	for (int i = 0; i < n; i++) if (activo[i]) return (int)ar[i].size();
	return 0;
}

void Grafo::minimo()
{
	if (vivos < 2) { cout << "El grafo necesita al menos 2 vertices." << endl; return; }
	long long sugeridas = (long long)ceil((double)vivos * vivos * max(1.0, log2((double)vivos)));
	cout << "Numero de corridas (Enter = N^2*lg N = " << sugeridas << "): ";
	string entrada;
	getline(cin, entrada);
	long long corridas = sugeridas;
	if (!entrada.empty()) {
		try { corridas = stoll(entrada); }
		catch (...) { corridas = sugeridas; }
		if (corridas < 1) corridas = 1;
	}

	int mejor = -1;
	vector<int> grupoA, grupoB;
	for (long long i = 0; i < corridas; i++) {
		Grafo g = *this;  
		while (g.vivos > 2) {
			int a, b;
			g.elegirArista(a, b, rng);
			g.contraccion(a, b);
		}
		int c = g.corte();
		if (mejor == -1 || c < mejor) {
			mejor = c;
			grupoA.clear(); grupoB.clear();
			for (int k = 0; k < g.n; k++) {
				if (!g.activo[k]) continue;
				vector<int>& dest = grupoA.empty() ? grupoA : grupoB;
				dest = g.miembros[k];
				sort(dest.begin(), dest.end());
			}
		}
	}
	cout << "\nCorridas realizadas: " << corridas << endl;
	cout << "Corte minimo encontrado: " << mejor << " arista(s)" << endl;
	cout << "  Grupo A: "; for (int x : grupoA) cout << x << " ";
	cout << "\n  Grupo B: "; for (int x : grupoB) cout << x << " ";
	cout << endl;
}
void Grafo::elegirArista(int& a, int& b, mt19937& gen)
{
	int posb = gen() % cont;        
	b = activo[posb];                
	activo[posb] = activo[cont - 1]; 
	cont--;                           
	if (ar[b].empty()) { 
		a = activo[0];
		return; 
	}
	a = *next(ar[b].begin(), gen() % ar[b].size());
}