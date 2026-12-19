#include <iostream>
#include <string>
#include "Lista.h"
using namespace std;
void menu() {
    cout << "Menu lista" << endl;
    cout << "1.-Insertar principio" << endl;
    cout << "2.-Insertar fin" << endl;
    cout << "3.-Eliminar principio" << endl;
    cout << "4.-ELiminar fin" << endl;
    cout << "5.-Mostrar lista(Recursivamente)" << endl;
    cout << "6.-Mostrar lista" << endl;
    cout << "7.-Buscar" << endl;
    cout << "8.-Buscar posicion" << endl;
    cout << "9.-Salir" << endl;
}
void opcionesMneu(Lista<int>& lista) {
    int opcion;
    int dato;
    int n = 0;
    do {
        menu();
        cout << "Escoja una opcion del menu " << endl;
        cin >> opcion;
        switch (opcion) {
        case 1: cout << "Que numero quiere insertar: " << endl;
            cin >> n;
             dato = n;
            cout<<lista.insertar_principio(dato);
            break;
        case 2:cout << "Numero insertado al final " << endl;
            cin >> n;
             dato = n;
            cout << lista.insertar_fin(dato);
            break;
        case 3: 
            if (lista.eliminar_prin()) {
                cout << "Principio eliminado.";
                lista.MostrarLista();
            }
            else {
                cout << "Lista vacia.";
            }
            break;
        case 4:
            if (lista.eliminar_fin()) {
                cout << "Final eliminado.";
            }
            else {
                cout << "Lista vacia.";
            }
            break;
        case 5: cout << "Lista:" << endl;
            lista.MostrarLista();
            break;
        case 6: cout << "Lista:" << endl;
            lista.MostrarRecList();
            break;
        case 7: cout << "Que elemento busca?" << endl;
            cin >> n;
            if (lista.buscarRec(n, lista.getPRi()) != NULL) {
                cout << "Elemento encontrado.\n";
            }
            else {
                cout << "No encontrado.\n";
            }
            break;
        case 8:cout << "Posic ion del nodo?" << endl;
            cin >> n;
            cout<<lista.BuscarPos(n);
            break;
        case 9:cout << "Saliendo" << endl;
            break;
        }
    } while (opcion != 9);
}
int main()
{
    Lista<int> l;
    opcionesMneu(l);
}