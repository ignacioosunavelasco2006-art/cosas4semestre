#include <iostream>
#define MENU_H_INCLUDED
using namespace std;
const int TAM = 5;
int ARR[TAM];
int PRIMER=-1;     
int ULTIMO=-1;

bool InsertarPrin(int el) {
    bool res;
    if (PRIMER == -1) {
        PRIMER = 0;
        ULTIMO = 0;
        ARR[0] = el;
        PRIMER = ULTIMO = 0;
        res = true;
    }
    else {
        if (PRIMER - 1 == ULTIMO || (PRIMER == 0 && ULTIMO == TAM - 1)) {
            res = false;         
        }
        else {
            if (PRIMER == 0) { 
                PRIMER = TAM - 1;
                ARR[PRIMER] = el;
            }
            else {
                PRIMER--;
                ARR[PRIMER] = el;
            }
            res = true;
        }
    }

    return res;
}
bool eliminarPrim() {
    bool res;
    if (PRIMER == -1) {        
        res = false;
    }
    else {
        if (PRIMER == ULTIMO) {  
            PRIMER = -1;
            ULTIMO = -1;
        }
        else {
            if (PRIMER == TAM - 1) {   
                PRIMER = 0;
            }
            else {
                PRIMER++;
            }
        }
        res = true;
    }
    return res;
}
void MostrarLista() {
    if (PRIMER == -1) {        
        cout << "Lista vacia.\n";
    }
    else {
        int i = PRIMER;
        while (true) {
            cout << ARR[i] << " ";
            if (i == ULTIMO) break;   
            i = (i + 1) % TAM;        
        }
        cout << endl;
    }
}
void RecorrerVector() {
    cout << "Recorrido del vector (posiciones 0 a " << TAM - 1 << "):\n";
    for (int i = 0; i < TAM; i++) {
        cout << "ARR[" << i << "] = " << ARR[i];
        if (i == PRIMER) cout << "  <- Primer elemento";
        if (i == ULTIMO) cout << "  <- Ultimo elemento";
        cout << endl;
    }
}
int buscarRecursivoAux(int el, int i) {
    if (ARR[i] == el) return i;     
    if (i == ULTIMO) return -1;    
    return buscarRecursivoAux(el, (i + 1) % TAM); 
}

int buscarRecursivo(int el) {
    if (PRIMER == -1) return -1; 
    return buscarRecursivoAux(el, PRIMER);
}
int buscar(int el) {
    if (PRIMER == -1) {
        return -1; 
    }
    int i = PRIMER;
    while (true) {
        if (ARR[i] == el) {
            return i; 
        }
        if (i == ULTIMO) {
            break; 
        }
        i = (i + 1) % TAM; 
    }
    return -1;
}
void burbuja(int ARR[],int longitud) {
    for (int x = 0;x < longitud;x++) {
        for (int indActual = 0;indActual < longitud - 1 ;indActual++) {
            int indSigEl = indActual + 1;
            if (ARR[indActual] > ARR[indSigEl]) {
                swap(ARR[indActual], ARR[indSigEl]);
            }
            if (ARR[PRIMER] > ARR[ULTIMO]) {
                swap(ARR[PRIMER], ARR[ULTIMO]);
            }
        }
    }
}
void menu() {
    cout << "Menu" << endl;
    cout << "1.- Insertar principio" << endl;
    cout << "2.- Eliminar principio" << endl;
    cout << "3.- Mostrar lista" << endl;
    cout << "4.- Recorrer vector" << endl;
    cout << "5.- Buscar elemento no recursivo" << endl;
    cout << "6.- Buscar elemento recursivo" << endl;
    cout << "7.- Ordenar lista" << endl;
    cout << "8.- Salir" << endl;
}
void opcionesMneu() {
    int opcion;
    int n;
    do {
        menu();
        cout << "Escoja una opcion del menu " << endl;
        cin >> opcion;
        switch (opcion) {
        case 1: cout << "Que numero quiere insertar: " << endl;
            cin >> n;
            InsertarPrin(n);
            break;
        case 2:
            if (eliminarPrim()) {
                cout << "Eliminado correctamente" << endl;
            }
            else {
                cout << "No se elimino" << endl;
            }
            break;
        case 3: cout << "lista:" << endl;
            MostrarLista();
            break;
        case 4:cout << "Vecto recorrido" << endl;
            RecorrerVector();
            break;
        case 5: cout << "Que elemento busca?" << endl;
            cin >> n;
            if (buscar(n) != -1) {
                cout << "elemento encontrado" << endl;
            }
            else {
                cout << "no encontrado" << endl;
            }
            break;
        case 6: cout << "Que elemento busca?(recursivo)" << endl;
            cin >> n;
            if (buscarRecursivo(n) != -1) {
                cout << "elemento encontrado" << endl;
            }
            else {
                cout << "no encontrado" << endl;
            }
            break;
        case 7: cout << "Lista ordenada: " << endl;
            burbuja(ARR,TAM);
            MostrarLista();
            break;
        case 8:cout << "Saliendo" << endl;
            break;
        }
    } 
    while (opcion != 8);
}
int main()
{
    opcionesMneu();
    return 0;
}
