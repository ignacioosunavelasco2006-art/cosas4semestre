#include <iostream>
#include <string>
#include "Arbol.h"
#include "Timer.h"
using namespace std;

void menu() {
    cout << "Menu: " << endl;
    cout << "1.-INSERTAR" << endl;
    cout << "2.-CONTAR NODOS" << endl;
    cout << "3.-CALCULAR ALTURA" << endl;
    cout << "4.-MOSTRAR IN ORDER" << endl;
    cout << "5.-ELIMINAR UN ELEMENTO DADO" << endl;
    cout << "6.-BUSCAR" << endl;
    cout << "7.-MENOR" << endl;
    cout << "8.-MAYOR" << endl;
    cout << "9.-LEER ARCHIVO" << endl;
    cout << "10.-REPETICION PALABRA" << endl;
    cout << "11.-Salir" << endl;
}

void opcionesMenu(Arbol<string>& arbol) {
    int opcion;
    string dato;
    timer t;
    do {
        menu();
        cout << "Escoja una opcion del menu: ";
        cin >> opcion;
        switch (opcion) {
        case 1:
            cout << "Ingrese el dato: ";
            cin >> dato;
            arbol.insertar(dato);
            cout << "Dato insertado" << endl;
            break;
        case 2:
            cout << "Nodos: " << arbol.contarNodos() << endl;
            break;
        case 3:
            cout << "Altura: " << arbol.calcularAltura() << endl;
            break;
        case 4:
            cout << "In Order:" << endl;
             arbol.mostrarInOrder();
            break;
        case 5:
            cout << "Ingrese el dato a eliminar: ";
            cin >> dato;
            if (arbol.eliminar(dato)) cout << "Dato eliminado" << endl;
            else cout << "El dato no existe" << endl;
            break;
        case 6:
            cout << "Ingrese el dato a buscar: ";
            cin >> dato;
            if (arbol.buscar(dato) != NULL) {
                cout<<"dato encontrado: "<<dato<<endl; 
                cout<<"el dato se repite: "<<arbol.buscar(dato)->getCont()<<endl;
            }
            else {
                cout<<"dato no encontrado"<<endl;
            }
            break;
        case 7:
            if (arbol.obtenerMenor(dato)) cout << "Menor: " << dato << endl;
            else cout << "El arbol esta vacio" << endl;
            break;
        case 8:
            if (arbol.obtenerMayor(dato)) cout << "Mayor: " << dato << endl;
            else cout << "El arbol esta vacio" << endl;
            break;
        case 9: {
            cout << "Texto: ";
            t.start();
            arbol.leerArchivo();
            t.stop();
			cout << "Tiempo de lectura: " << t.elapsed_time() << " segundos" << endl;
            cout << "Distintas en el arbol: " << arbol.contarNodos() << endl;
            break;
        }
        case 10:
            cout<< " Repetición de palabra: ";
            break;
        case 11:
            cout << "Saliendo" << endl;
            break;
        }
    } while (opcion != 11);
}

int main() {
    Arbol<string>* a = new Arbol<string>();
    opcionesMenu(*a);
    delete a;
    return 0;
}

