#include <iostream>
#include "Arbol.h"
using namespace std;
void menu() {
    cout << "Menu: " << endl;
    cout << "1.-INSERTAR ELEMENTO en secuencia" << endl;
    cout << "2.-ELIMINAR UNA HOJA" << endl;
    cout << "3.-CONTAR NODOS" << endl;
    cout << "4.-CALCULAR ALTURA" << endl;
    cout << "5.-MOSTRAR IN ORDER" << endl;
    cout << "6.-MOSTRAR PRE ORDER" << endl;
    cout << "7.-MOSTRAR POST ORDER" << endl;
    cout << "8.-RECORRER POR NIVELES" << endl;
    cout << "9.-Salir" << endl;
}
static void opcionesMneu(Arbol<int>& arbol) {
    int opcion;
    int dato=0;
    do {
        menu();
        cout << "Escoja una opcion del menu " << endl;
        cin >> opcion;
        switch (opcion) {
        case 1: cout << "ingrese el dato:" << endl;
            cin >> dato;
            arbol.insertar(dato);
            break;
        case 2:cout<< "ingrese el dato a eliminar:" << endl;
            cin >> dato;
            arbol.eliminar(dato);
            cout << "Dato eliminado" << endl;
            break;
        case 3:cout << "Nodos: ";
            cout << arbol.contarNodos() << endl;
            break;
        case 4: cout << "Niveles: ";
            cout << arbol.contarNiveles() << endl;
            break;
        case 5:cout << "In Order:" << endl;
            arbol.mostrarInOrder();
            break;
        case 6: cout << "Pre Order" << endl;
            arbol.mostrarPreOrder();
            break;
        case 7: cout << "Post Order:" << endl;
            arbol.mostrarPostOrder();
            break;
        case 8: cout << "Recorrer por niveles: " << endl;
            arbol.recorrerNiveles();
            cout << endl;
            break;
        case 9: cout << "Saliendo" << endl;
            break;
        }
    } while (opcion !=9 );
}
int main()
{
    Arbol<int>* a = new Arbol<int>();
    opcionesMneu(*a);
    delete a;
    return 0;
}