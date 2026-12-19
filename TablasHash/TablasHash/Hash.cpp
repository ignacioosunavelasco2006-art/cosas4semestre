#include "Hash.h"

void Hash::quitarTildes(string& palabra)
{
	string resultado = "";
	for (size_t i = 0; i < palabra.length(); i++) {
		unsigned char c = palabra[i];
		if (c == 0xC3 && i + 1 < palabra.length()) {
			unsigned char c2 = palabra[i + 1];
			switch (c2) {
			case 0xA1: resultado += 'a'; break; // á
			case 0xA9: resultado += 'e'; break; // é
			case 0xAD: resultado += 'i'; break; // í
			case 0xB3: resultado += 'o'; break; // ó
			case 0xBA: resultado += 'u'; break; // ú
			case 0xB1: resultado += 'n'; break; // ñ
			default: break;
			}
			i++;
		}
		else {
			resultado += c;
		}
	}
	palabra = resultado;
}
void Hash::leertxt()
{
	int cont = 0;
	ifstream arch("El_Principito.txt");
	if (!arch) {
		cout << "Archivo inexistente" << endl;
	}
	string palabra;
	while(arch>>palabra){
		quitarTildes(palabra);
		insertarPal(palabra);
		cont++;
	}
	cout << "Palabras leidas " << cont << endl;
}

void Hash::leertxtMult()
{
	ifstream arch("El_Principito.txt");
	if (!arch) {
		cout << "Archivo inexistente" << endl;
	}
	string palabra;
	while (arch >> palabra) {
		quitarTildes(palabra);
		insertarMult(palabra);
	}
}

void Hash::insertarPal(string pal)
{
	int pos = funcRes(pal);
	arr[pos].insertarCont(pal);
}

void Hash::insertarMult(string pal)
{
	int pos = Funcfloor(pal);
	arr[pos].insertarCont(pal);
}

int Hash::buscarPal(string pal)
{
	int pos = funcRes(pal);
	return arr[pos].buscarPal(pal);
}

void Hash::Mostrar()
{
	for (int i = 0;i < TAM;i++) {
		if (arr[i].getPrimer() != NULL) {
			arr[i].mostrarRep();
			cout << "posicion " << i << "  colisiones: " << endl;
			arr[i].MostrarLista();
		}
	}
}

int Hash::funcRes(string pal)
{
	int sum = 0;
	for (int i = 0;i < pal.length();i++) {
		sum = pal[i] + sum;
	}
	return abs(sum%TAM);
}

int Hash::Funcfloor(string pal)
{
	int sum = 0;
	for(int i=0;i<pal.length();i++){
		sum += pal[i]*pow(2,i);
	}
	double mult = sum*a;
	int piso = floor(mult);
	double fraccion = mult - piso;
	int pos = floor(fraccion * TAM);
	return pos;
}

void Hash::cmp(string el)
{
	int mult = Funcfloor(el);
	int sum = funcRes(el);
	if (mult < sum) {
		cout << "funcion multipilicacion" << endl;
		cout << mult;
	}
	else {
		cout << "funcion hash" << endl;
		cout << sum;
	}
	cout << endl;
}

void Hash::colisiones()
{
	vector<int> vec(TAM, 0);
	int totalColisiones = 0;
	bool huboColision = false;
	for (int i = 0; i < TAM; i++) {
		if (arr[i].getPrimer() != NULL) {
			int cantidad = arr[i].contarNodos();
			if (cantidad > 1) {
				huboColision = true;
				vec[i] = cantidad - 1;
				totalColisiones += vec[i];
				cout << "Posicion: " << i << " (" << vec[i] << " colisiones)" << endl;
			}
		}
	}
	if (!huboColision) {
		cout << "No hubo colisiones." << endl;
	}
	else {
		cout << "Total de colisiones: " << totalColisiones << endl;
	}
}