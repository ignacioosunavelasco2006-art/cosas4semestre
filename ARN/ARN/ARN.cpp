#include <iostream>
#include <string>
#include "Timer.h"
#include "arn.h"
using namespace std;

void menu() {
    cout << "Menu: " << endl;
    cout << "1.-INSERTAR(ROTANDO)" << endl;
    cout << "2.-ROTAR DERECHA" << endl;
    cout << "3.-ROTAR IZQUIERDA" << endl;
    cout << "4.-CONTAR NODOS" << endl;
    cout << "5.-CALCULAR ALTURA" << endl;
    cout << "6.-MOSTRAR IN ORDER" << endl;
    cout << "7.-BUSCAR" << endl;
    cout << "8.-ELIMINAR TODO" << endl;
    cout << "9.-LEER TEXTO" << endl;
    cout<<"10.-VERIFICAR ROJOS"<<endl;
    cout << "11.-SALIR" << endl;
}

static void opcionesMenu(arn<string>& arbol) {
    int opcion;
	bool cont = false;  
    string respuesta;
    string paridad, lado;
    string dato;
    timer t;
    do {
        menu();
        cout << "Escoja una opcion del menu: ";
        cin >> opcion;
        switch (opcion) {
        case 1:
            cin >> dato;
            arbol.insertar(dato, arbol.getRaiz(), cont, paridad, lado);
            break;
        case 2:cout << "Rotando a la izquierda" << endl;
            if (arbol.getRaiz() != NULL && arbol.getRaiz()->getDer() != NULL)
            {
                arbol.rotarIzquierda(arbol.getRaiz());
        }
            break;
        case 3:cout << "Rotando a la derecha" << endl;
            if (arbol.getRaiz() != NULL && arbol.getRaiz()->getIzq() != NULL)
            {
                arbol.rotarDerecha(arbol.getRaiz());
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
        case 7:cout << "elemento a buscar: " << endl;
            cin >> dato;
            if (arbol.buscar(dato) != NULL) {
				cout << "Elemento encontrado: " << arbol.buscar(dato)->getDato()<<" color: "<< arbol.buscar(dato)->getColor() << endl;
			}
            else {
                cout << "Elemento no encontrado" << endl;
            }
            break;
        case 8:cout << "Desea eliminar todo? (si/no):" << endl;
			cin >> respuesta;
            if(respuesta=="si")
            {
                arbol.eliminarTodo();
                cout << "Nodos eliminados" << endl;
            }
            break;
        case 9: cout << "Texto leido" << endl;
            t.restart();
            arbol.leerTexto();
            t.stop();
			cout << "Tiempo de lectura: " << t.elapsed_time() << " segundos" << endl;
            cout<<"Altura: "<<arbol.calcularAltura()<<endl;
            break;
        case 10: cout << "Verificando rojos" << endl;
            if (arbol.verificarRojos(arbol.getRaiz()) != true) {
                cout << "No hay hijos rojos" << endl;
            }
            else {
                cout << "Hay hijos rojos" << endl;
            }
            break;
        case 11: cout << "saliendo" << endl;
            break;
        }
    } while (opcion != 11);
}

int main() {
    arn<string>* a = new arn<string>();
    opcionesMenu(*a);
    delete a;
    return 0;
}

