#pragma once
#include "Nodo.h"
#define MAX 10001
class Grafo {
public:
    Nodo arr[MAX];
    int n = 0;   
    void insertarArista(int a, int b) {
        if (a < 0 || b < 0 || a >= MAX || b >= MAX) {
            cout << "Vertice fuera de rango (0 a " << MAX - 1 << ")." << endl;
            return;
        }
        n = max(n, max(a, b) + 1);
        if (find(arr[a].lista.begin(), arr[a].lista.end(), b) == arr[a].lista.end())
            arr[a].lista.push_back(b);
        if (find(arr[b].lista.begin(), arr[b].lista.end(), a) == arr[b].lista.end())
            arr[b].lista.push_back(a);
    }

       void leerArchivo() {
        ifstream f("10000_numeros.txt");
        if (!f) {
            cout << "No se encontro el archivo" << endl;
            return;
        }
        int a, b, cont = 0;
        while (f >> a >> b) {
            insertarArista(a, b);
            cont++;
        }
        cout << "Aristas leidas: " << cont << endl;
    }

    void mostrar() const {
        if (n == 0) {
            cout << "Grafo vacio." << endl;
            return;
        }
        for (int i = 0; i < n; i++) {
            cout << i << " [Padre=" << arr[i].padre << ", Marca="
                << (arr[i].marca ? "true" : "false") << "] -> ";
            for (int v : arr[i].lista) cout << v << " ";
            cout << endl;
        }
    }

    void iniciar() {
        for (int i = 0; i < n; i++) {
            arr[i].padre = -1;
            arr[i].marca = false;
        }
    }

    bool valido(int v) const { return v >= 0 && v < n; }

    bool bfs(int ori, int dest) {
        bool encontre = false;
        arr[ori].marca = true;
        queue<int> cola;
        cola.push(ori);
        while (!cola.empty() && !encontre) {
            int iEsimo = 1;
            int vert = cola.front();
            cola.pop();
            int adya = arr[vert].sacarSiguienteAdyacente(iEsimo);
            while (adya != -1 && !encontre) {
                if (!arr[adya].marca) {
                    arr[adya].padre = vert;
                    if (adya == dest) {
                        encontre = true;
                    }
                    else {
                        arr[adya].marca = true;
                        cola.push(adya);
                    }
                }
                iEsimo++;
                adya = arr[vert].sacarSiguienteAdyacente(iEsimo);
            }
        }
        return encontre;
    }

    // DFS (ORI, DEST) recursivo
    bool dfs(int ori, int dest) {
        bool encontreCam = false;
        arr[ori].marca = true;
        int iEsimo = 1;
        int adya = arr[ori].sacarSiguienteAdyacente(iEsimo);
        while (adya != -1) {
            if (!encontreCam && !arr[adya].marca) {
                arr[adya].padre = ori;
                if (adya == dest)
                    encontreCam = true;
                else
                    encontreCam = dfs(adya, dest);
            }
            iEsimo++;
            adya = arr[ori].sacarSiguienteAdyacente(iEsimo);
        }
        return encontreCam;
    }

    void mostrarCamino(int ori, int dest) const {
        list<int> camino;
        int v = dest;
        while (v != -1 && v != ori) {
            camino.push_front(v);
            v = arr[v].padre;
        }
        if (v != ori) {
            cout << "No hay camino registrado entre " << ori << " y " << dest
                << ". Ejecute primero una busqueda (5 o 6)." << endl;
            return;
        }
        camino.push_front(ori);
        cout << "Camino: ";
        bool primero = true;
        for (int x : camino) {
            if (!primero) cout << " -> ";
            cout << x;
            primero = false;
        }
        cout << endl;
    }
};
