#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <array>
using namespace std;
class Lista2
{
private:
    static const int TAM = 15;
    string arr[TAM];
    int PRIMER = -1;
    int ULTIMO = -1;
public:
    bool Insertarfin(string el) {
        bool res;
        if (ULTIMO == -1) {
            PRIMER = 0;
            ULTIMO = 0;
            arr[0] = el;
            PRIMER = ULTIMO = 0;
            res = true;
        }
        else {
            if (ULTIMO - 1 == PRIMER || (ULTIMO == 0 && PRIMER == TAM - 1)) {
                res = false;
            }
            else {
                if (ULTIMO == 0) {
                    ULTIMO = TAM - 1;
                    arr[ULTIMO] = el;
                }
                else {
                    ULTIMO--;
                    arr[ULTIMO] = el;
                }
                res = true;
            }
        }
        return res;
    }
    void mostrar() {
        if (PRIMER == -1) {
            cout << "Lista vacia" << endl;
        }
        else {
            int i = PRIMER;
            while (true) {
                cout << arr[i] << "  ";
                if (i == ULTIMO) {
                    break;
                }
                i = (i - 1 + TAM) % TAM;
            }
        }
    }
    int buscar(string el) {
        if (PRIMER == -1) {
            return -1;
        }
        int i = PRIMER;
        while (true) {
            if (arr[i] == el) {
                return i;
            }
            else if (i == ULTIMO) {
                break;
            }
            i = (i - 1 + TAM) % TAM;
        }
        return -1;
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
                if (PRIMER == 0) {
                    PRIMER = TAM - 1;
                }
                else {
                    PRIMER--;
                }
            }
            res = true;
        }
        return res;
    }
    bool eliminarRes(string resi) {
        bool busc = false;
        int encontrado = buscar(resi);
        if (encontrado != -1) {
            busc = true;
            arr[encontrado] = arr[PRIMER];
            eliminarPrim();
        }
        return busc;
    }
};