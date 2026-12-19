
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

struct Nodo {
    Nodo* ARR[26];
    bool finpalabra;

    Nodo() {
        finpalabra = false;

        for (int i = 0; i < 26; i++) {
            ARR[i] = nullptr;
        }
    }
};

class TRIE {
private:
    Nodo* R;

    int pos(char c) {
        return tolower(static_cast<unsigned char>(c)) - 'a';
    }

    void insertar(string pal, Nodo* actual, int i) {
        if (i == (int)pal.length()) {
            actual->finpalabra = true;
            return;
        }

        int p = pos(pal[i]);

        if (actual->ARR[p] == nullptr) {
            actual->ARR[p] = new Nodo();
        }

        insertar(pal, actual->ARR[p], i + 1);
    }

    bool buscar(string pal, Nodo* actual, int i) {
        if (i == (int)pal.length()) {
            return actual->finpalabra;
        }

        int p = pos(pal[i]);

        if (actual->ARR[p] == nullptr) {
            return false;
        }

        return buscar(pal, actual->ARR[p], i + 1);
    }

    // Verificar si un nodo tiene hijos
    bool sinHijos(Nodo* actual) {
        for (int i = 0; i < 26; i++) {
            if (actual->ARR[i] != nullptr) {
                return false;
            }
        }
        return true;
    }

    bool eliminar(string pal, Nodo* actual, int i) {
        if (i == (int)pal.length()) {
            if (!actual->finpalabra) {
                return false;
            }

            actual->finpalabra = false;
            return true;
        }

        int p = pos(pal[i]);

        if (actual->ARR[p] == nullptr) {
            return false;
        }

        bool eliminado = eliminar(pal, actual->ARR[p], i + 1);

        if (eliminado &&
            !actual->ARR[p]->finpalabra &&
            sinHijos(actual->ARR[p])) {

            delete actual->ARR[p];
            actual->ARR[p] = nullptr;
        }

        return eliminado;
    }

    void mostrar(Nodo* actual, string palabra) {
        if (actual->finpalabra) {
            cout << palabra << endl;
        }

        for (int i = 0; i < 26; i++) {
            if (actual->ARR[i] != nullptr) {
                mostrar(actual->ARR[i],
                    palabra + char('a' + i));
            }
        }
    }

    bool valida(string pal) {
        if (pal.empty()) return false;

        for (char c : pal) {
            if (pos(c) < 0 || pos(c) >= 26) {
                return false;
            }
        }

        return true;
    }

public:
    TRIE() {
        R = new Nodo();
    }

    void insertar(string pal) {
        if (!valida(pal)) {
            cout << "Palabra no valida." << endl;
            return;
        }

        for (char& c : pal) {
            c = tolower(static_cast<unsigned char>(c));
        }

        insertar(pal, R, 0);
    }

    bool buscar(string pal) {
        if (!valida(pal)) return false;

        for (char& c : pal) {
            c = tolower(static_cast<unsigned char>(c));
        }

        return buscar(pal, R, 0);
    }

    void eliminar(string pal) {
        if (!valida(pal)) {
            cout << "Palabra no valida." << endl;
            return;
        }

        for (char& c : pal) {
            c = tolower(static_cast<unsigned char>(c));
        }

        if (eliminar(pal, R, 0)) {
            cout << "Palabra eliminada." << endl;
        }
        else {
            cout << "La palabra no existe." << endl;
        }
    }

    void mostrarPor(string prefijo) {
        if (!valida(prefijo)) {
            cout << "Prefijo no valido." << endl;
            return;
        }

        for (char& c : prefijo) {
            c = tolower(static_cast<unsigned char>(c));
        }

        Nodo* actual = R;

        for (char c : prefijo) {
            int p = pos(c);

            if (actual->ARR[p] == nullptr) {
                cout << "No hay palabras con ese prefijo."
                    << endl;
                return;
            }

            actual = actual->ARR[p];
        }

        mostrar(actual, prefijo);
    }
};

int main() {
    TRIE T;
    int op;
    string palabra;

    do {
        cout << "\n--- MENU TRIE ---" << endl;
        cout << "1. Insertar palabra" << endl;
        cout << "2. Buscar palabra" << endl;
        cout << "3. Eliminar palabra" << endl;
        cout << "4. Mostrar palabras por prefijo" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;

        switch (op) {
        case 1:
            cout << "Palabra a insertar: ";
            cin >> palabra;
            T.insertar(palabra);
            break;

        case 2:
            cout << "Palabra a buscar: ";
            cin >> palabra;

            if (T.buscar(palabra)) {
                cout << "La palabra existe." << endl;
            }
            else {
                cout << "La palabra no existe." << endl;
            }
            break;

        case 3:
            cout << "Palabra a eliminar: ";
            cin >> palabra;
            T.eliminar(palabra);
            break;

        case 4:
            cout << "Prefijo: ";
            cin >> palabra;
            T.mostrarPor(palabra);
            break;

        case 0:
            cout << "Fin del programa." << endl;
            break;

        default:
            cout << "Opcion incorrecta." << endl;
        }

    } while (op != 0);

    return 0;
}
