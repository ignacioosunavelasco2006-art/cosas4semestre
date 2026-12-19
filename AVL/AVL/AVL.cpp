#include <iostream>
#include <string>
#include "avl.h"
#include "Timer.h"
#include <set>
#include <map>
using namespace std;

set<string> palabrasDe(const string& archivo) {
    set<string> s;
    ifstream f(archivo);
    string pal;
    while (f >> pal) {
        string limpia;
        for (unsigned char c : pal)
            if (!ispunct(c)) 
                limpia += tolower(c);
        if (!limpia.empty())
            s.insert(limpia);
    }
    return s;
}

void interseccion(Nodo<string>* n, const set<string>& otro, avl<string>& res) {
    int cont = 0;
    if (n == NULL) {
        return;
    }
    interseccion(n->getIzq(), otro, res);
    if (otro.count(n->getDato())){
        res.insertar(n->getDato(), res.getRaiz());
        cont++;
}
    interseccion(n->getDer(), otro, res);
    cout << cont;
}
map<string, int> contarPalabras(const string& archivo) {
    map<string, int> m;
    ifstream f(archivo);
    string pal;
    while (f >> pal) {
        string limpia;
        for (unsigned char c : pal)
            if (!ispunct(c))
                limpia += tolower(c);
        if (!limpia.empty())
            m[limpia]++;
    }
    return m;
}

void menu() {
    cout << "Menu: " << endl;
    cout << "1.-INSERTAR EQUILIBRADO"<< endl;
    cout << "2.-ROTAR SIMPLE" << endl;
    cout << "3.-ROTAR COMPUESTO" << endl;
    cout << "4.-CONTAR NODOS" << endl;
    cout << "5.-CALCULAR ALTURA" << endl;
    cout << "6.-MOSTRAR IN ORDER" << endl;
    cout << "7.-ELIMINAR TODO" << endl;
    cout << "8.-LEER TEXTO" << endl;
    cout << "9.-Palabras interseccion" << endl;
    cout << "10.-SALIR" << endl;

}

static void opcionesMenu(avl<string>& arbol) {
    int opcion;
    bool cont = false;
    string respuesta;
    string paridad, lado;
    string dato;
    timer t;
    set<string> s2 = palabrasDe("El_Principito.txt");
    avl<string> comunes;
    do {
        menu();
        cout << "Escoja una opcion del menu: ";
        cin >> opcion;
        switch (opcion) {
        case 1:
            cin >> dato;
            arbol.insertar(dato, arbol.getRaiz());
            break;
        case 2:cout << "Rotacion simple" << endl;
            if (arbol.getRaiz() != NULL && arbol.getRaiz()->getIzq() != NULL)
                arbol.rotarDerSimp(arbol.getRaiz());
            else
                cout << "No se puede rotar a la derecha" << endl;
            break;
        case 3:cout << "Rotacion compuesta" << endl;
            if (arbol.getRaiz() != NULL && arbol.getRaiz()->getIzq() != NULL
                && arbol.getRaiz()->getIzq()->getDer() != NULL) {
                arbol.rotarDerComp(arbol.getRaiz());
            }
            else {
                cout << "No se puede rotar" << endl;
            }
            break;
        case 4:
            cout << "Nodos: " << arbol.contarNodos() << endl;
            break;
        case 5:cout << "Altura: " << arbol.calcularAltura() << endl;
            break;
        case 6:cout << "In Order: " << endl;
            arbol.mostrarInOrder();
            break;
        case 7:cout << "Desea eliminar todo? (si/no):" << endl;
            cin >> respuesta;
            if (respuesta == "si")
            {
                arbol.eliminarTodo(arbol.getRaiz());
                cout << "Nodos eliminados" << endl;
            }
            break;
        case 8:t.restart();
            arbol.leertxt();
            t.stop();
            cout << "Tiempo de lectura: " << t.elapsed_time() << " segundos" << endl;
            break;
        case 9:
            t.start();
            interseccion(arbol.getRaiz(), s2, comunes);
            t.stop();
            cout << "Tiempo de interseccion: " << t.elapsed_time() << " segundos" << endl;
            cout << "Comunes: " << comunes.contarNodos() << endl;
            comunes.mostrarInOrder();
            break;
        case 10: cout << "Saliendo" << endl;
        case 11: cout << "Leer Map" << endl;
            t.start();
			contarPalabras("El_Principito.txt");
            t.stop();
			cout << "Tiempo de lectura con map: " << t.elapsed_time() << " segundos" << endl;
            break;
        }
    } while (opcion != 10);
}

int main() {
    avl<string>* a = new avl<string>();
    opcionesMenu(*a);
    delete a;
    return 0;
}

