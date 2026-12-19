#include "Grafo.h"
#include <iostream>
#include <string>
using namespace std;

int main()
{
	Grafo original, trabajo;
	while (true) {
		cout << "\n===== MIN CUT (Karger) =====\n"
			<< "1. Leer de archivo\n2. Mostrar el grafo\n3. Contraccion (una arista al azar)\n"
			<< "4. Encontrar el minimo\n5. Restaurar grafo original\n0. Salir\nOpcion: ";
		string op;
		if (!getline(cin, op)) break;
		if (op == "1") { original.leerArchivo(); trabajo = original; }
		else if (op == "2") trabajo.Mostrar();
		else if (op == "3") {
			trabajo.contraccionAleatoria();
			trabajo.Mostrar();
			if (trabajo.verticesVivos() == 2)
				cout << "Quedan 2 vertices. Corte = " << trabajo.corte() << " arista(s)." << endl;
		}
		else if (op == "4") original.minimo();
		else if (op == "5") { trabajo = original; cout << "Grafo restaurado." << endl; }
		else if (op == "0") break;
		else cout << "Opcion no valida." << endl;
	}
	return 0;
}
