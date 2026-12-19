#include <iostream>
#include <string>
#include "Hash.h"
#include "Timer.h"
using namespace std;
void menu() {
    cout << "Menu lista" << endl;
    cout << "1.-Insertar Contando palabras" << endl;
    cout << "2.-Insertar multiplicando palabras" << endl;
    cout << "3.-Buscar palabras y sus repeticiones" << endl;
    cout << "4.-Mostrar tabla" << endl;
    cout << "5.-Funcion Hash" << endl;
    cout << "6.-Salir" << endl;
  }
void opcionesMneu(Hash& hash) {
    int opcion;
    string dato;
    timer t;
    int n = 0;
    do {
        menu();
        cout << "Escoja una opcion del menu " << endl;
        cin >> opcion;
        switch (opcion) {
        case 1:t.start();
            hash.leertxt();
            t.stop();
			cout << "Tiempo de ejecucion: " << t.elapsed_time() << " segundos" << endl;
            cout << "palabras insertadas" << endl;
            break;
        case 2: hash.leertxtMult();
            cout << "palabras insertadas" << endl;
            break;
        case 3:cout << "Palabra buscada:" << endl;
            cin >> dato;
            cout << dato << " aparece: " << hash.buscarPal(dato) << " veces" << endl;
            break;
        case 4: cout << "Tabla:" << endl;
            hash.Mostrar();
            hash.colisiones();
            break;
        case 5:cout << "Residuo:" << endl;
            cout << "Palabra: ";
            cin >> dato;
             hash.cmp(dato);
            break;
        case 6: cout << "Saliendo" << endl;
            break;
        }
    } while (opcion != 6);
}
int main()
{
    Hash* h=new Hash();
    opcionesMneu(*h);
    delete h;
    return 0;
}