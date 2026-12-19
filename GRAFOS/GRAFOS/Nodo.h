#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <list>
#include <queue>
#include <algorithm>
using namespace std;
class Nodo {
public:
    int padre = -1;
    bool marca = false;
    list<int> lista;
    int sacarSiguienteAdyacente(int i) const {
        if (i < 1 || i >(int)lista.size()) 
            return -1;
        auto it = lista.begin();
        advance(it, i - 1);
        return *it;
    }
};