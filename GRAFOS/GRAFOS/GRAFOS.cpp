#include <iostream>
#include <string>
#include "grafo.h"
using namespace std;

void menu() {
    cout << "Menu: " << endl;
    cout << "1. Leer Archivo que contiene pares de numeros (Pares Aristas)" << endl;
    cout << "2. Insertar Arista" << endl;
    cout << "3. Mostrar Grafo" << endl;
    cout << "4. Iniciar Padre=-1 y Marca=false // antes de ejecutar las búsquedas " << endl;
    cout << "5. BUSQUEDA en Amplitud" << endl;
    cout << "6. BUSQUEDA en Profundidad" << endl;
    cout << "7. Mostrar camino" << endl;
    cout << "8. Salir" << endl;
}

void opcionesMenu() {
    Grafo g;
    int opcion;
    int a, b, ori, dest;
    int ultOri = -1, ultDest = -1;  
    string dato;
    do {
        menu();
        cout << "Escoja una opcion del menu: ";
        cin >> opcion;
        switch (opcion) {
        case 1:
            g.leerArchivo();
            break;
        case 2:
            cout << "Vertice A: ";
            cin >> a;
            cout << "Vertice B: ";
            cin >> b;
            if (a < 0 || b < 0)
                cout << "Los vertices deben ser >= 0." << endl;
            else
                g.insertarArista(a, b);
            break;
        case 3:
            g.mostrar();
            break;
        case 4:
            g.iniciar();
            cout << "Padre=-1 y Marca=false para todos los vertices." << endl;
            break;
        case 5:
            cout << "Vertice ORIgen: ";
            cin >> ori;
            cout << "Vertice DESTino: ";
            cin >> dest;
            if (!g.valido(ori) || !g.valido(dest)) {
                cout << "Vertice inexistente." << endl;
            }
            else {
                g.iniciar();
                if (g.bfs(ori, dest))
                    cout << "BFS: SI existe camino." << endl;
                else
                    cout << "BFS: NO existe camino." << endl;
                ultOri = ori;
                ultDest = dest;
            }
            break;
        case 6:
            cout << "Vertice ORIgen: ";
            cin >> ori;
            cout << "Vertice DESTino: ";
            cin >> dest;
            if (!g.valido(ori) || !g.valido(dest)) {
                cout << "Vertice inexistente." << endl;
            }
            else {
                g.iniciar();
                if (g.dfs(ori, dest))
                    cout << "DFS: SI existe camino." << endl;
                else
                    cout << "DFS: NO existe camino." << endl;
                ultOri = ori;
                ultDest = dest;
            }
            break;
        case 7:
            if (ultOri == -1)
                cout << "Primero ejecute la busqueda 5 o 6." << endl;
            else
                g.mostrarCamino(ultOri, ultDest);
            break;
        case 8:
            cout << "salir" << endl;
            break;
        default:
            cout << "Opcion invalida." << endl;
        }
        cout << endl;
    } while (opcion != 8);
}

int main() {
    opcionesMenu();
    return 0;
}
