#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
#include "trie.h"
using namespace std;

void aMayusculas(char* s) {
	for (int i = 0; s[i] != '\0'; i++)
		s[i] = toupper(s[i]);
}

void menu() {
    cout << "Menu: " << endl;
    cout << "1.-Insertar nueva Palabra" << endl;
    cout << "2.-Buscar una Palabra" << endl;
    cout << "3.-Eliminar una Palabra" << endl;
    cout << "4.-Mostrar todas las palabras que empiecen POR..." << endl;
    cout << "5.-Salir" << endl;
}

static void opcionesMenu() {
    int opcion;
	trie t;
	char pal[100];
    do {
        menu();
        cout << "Escoja una opcion del menu: ";
        cin >> opcion;
        switch (opcion) {
        case 1:
            cin >> pal;
			aMayusculas(pal);
            t.insertar(pal, t.getRaiz(), 0);
            break;
        case 2:	
			cin >> pal;
			aMayusculas(pal);
			if (t.buscar(pal, t.getRaiz(), 0))
			cout << "Palabra encontrada: " << pal << endl;
			  else
			cout << "La palabra " << pal << " no existe." << endl;
            break;
		case 3:cout << "palabra a elimianr: " << endl;
			cin >> pal;
			aMayusculas(pal);
			t.eliminar(pal);
			cout << "Palabra eliminada" << endl;
            break;
		case 4:
			cin >> pal;
			aMayusculas(pal);
			t.mostrarPrefijo(pal);
			break;
		case 5:t.ContarPalabras(t.getRaiz());
            break;
		case 6:cout << "Saliendo" << endl;
								break;
        }
    } while (opcion != 5);
}

int main() {
    opcionesMenu();
    return 0;
}

void trie::insertar(const char* pal, Nodo* R, int i)
{
	if (i < strlen(pal))
	{
		int pos = pal[i] - 65;

		if (R->getHijo(pos) == nullptr)
			R->setHijo(pos, new Nodo());

		insertar(pal, R->getHijo(pos), i + 1);
	}

	if (i == strlen(pal)) {
		return R->setFinPalabra(true);
	}
	R->setCont(R->getCont()+1);
}

bool trie::buscar(const char* pal, Nodo* R, int i)
{
	if (i == strlen(pal))
		return R->getFinPalabra();

	int pos = pal[i] - 65;

	if (R->getHijo(pos) == nullptr)
		return false;

	return buscar(pal, R->getHijo(pos), i + 1);
}

void trie::eliminar(const char* pal)
{
	if (buscar(pal, raiz, 0))
	{
		eliminarRec(pal, raiz, 0);
		cout << "Palabra eliminada." << endl;
	}
	else
		cout << "La palabra no existe." << endl;
}

bool trie::eliminarRec(const char* pal, Nodo* R, int i)
{
	if (i == strlen(pal))
	{
		R->setFinPalabra(false);
	}
	else
	{
		int pos = pal[i] - 65;
		Nodo* hijo = R->getHijo(pos);

		if (eliminarRec(pal, hijo, i + 1))
		{
			delete hijo;
			R->setHijo(pos, nullptr);
		}
	}
	return !R->getFinPalabra() && !R->tieneHijos();
}

void trie::mostrarPrefijo(const char* pre)
{
	Nodo* aux = raiz;

	for (int i = 0; i < strlen(pre); i++)
	{
		aux = aux->getHijo(pre[i] - 65);
		if (aux == nullptr)
		{
			cout << "No hay palabras con ese prefijo." << endl;
			return;
		}
	}
	mostrarDesde(aux, pre);
}

void trie::ContarPalabras(Nodo* r)
{
	cout << "palabras leidas: " << r->getCont() << endl;

}

void trie::mostrarDesde(Nodo* R, string actual)
{
	if (R->getFinPalabra())
		cout << actual << endl;

	for (int k = 0; k < 26; k++)
		if (R->getHijo(k) != nullptr)
			mostrarDesde(R->getHijo(k), actual + (char)(k + 65));
}
