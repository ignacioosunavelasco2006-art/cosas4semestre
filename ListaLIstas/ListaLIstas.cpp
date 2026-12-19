#include "Lista8.h"
using namespace std;
void menu() {
    cout << "Menu lista" << endl;
    cout << "1.-Insertar fin" << endl;
    cout << "2.-Mostrar" << endl;
    cout << "3.-Buscar persona" << endl;
    cout << "4.-Mostrar personas de la residencia" << endl;
    cout << "5.-Eliminar residente" << endl;
    cout << "6.-Salir" << endl;
}
static void opcionesMneu(Lista<int>& lista) {
    int opcion;
    int n = 0;
    string persona;
    do {
        menu();
        cout << "Escoja una opcion del menu " << endl;
        cin >> opcion;
        switch (opcion) {
        case 1: cout << "Que casa y personas quiere insertar: " << endl;
            cin >> n;
            cin >> persona;
            cout << lista.insetarFin(n,persona);
            break;
        case 2:
            lista.Mostrar_LL();
            break;
        case 3: {
            cout << "A quien esta buscando?" << endl;
            string persona;
            cin >> persona;
            string resultado = lista.BuscarPer(persona);
            if (resultado == "") {
                cout << "no existe" << endl;
            }
            else {
                cout << "Persona encontrada: " << resultado << endl;
            }
            break;
        }
        case 4:cout << "Que residencia busca?" << endl;
            cin >> n;
            lista.MostrarPer(n);
            break;
        case 5: cout << "de que recidencia y a cual residente desea elimiar?" << endl;
            cin >> n;
            cin >> persona;
            lista.elimiarPersona(n,persona);
            break;
        case 6: cout << "Salir" << endl;
            break;
        }
    } while (opcion != 6);
}
int main()
{
    Lista<int> l;
    opcionesMneu(l);
}