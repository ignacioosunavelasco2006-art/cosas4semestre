#pragma once
#include "Nodo.h"
#include <fstream>
#include <stack>
#include <queue>
template<class T>
class Arbol
{
private:
    Nodo<T>* raiz;
public:
    Arbol();
    ~Arbol();
    void insertar(T dato);
    int contarNodos();
    int calcularAltura();
    void mostrarInOrder();
    bool eliminar(T dato);
    Nodo<T>* buscar(T dato);
    bool obtenerMenor(T& dato);
    bool obtenerMayor(T& dato);
    void leerArchivo();
    void quitarTildes(string& palabra);
    void contarRepeticiones(string palabra);
};

template<class T>
 Arbol<T>::Arbol()
{
     raiz = NULL;
}

template<class T>
 Arbol<T>::~Arbol()
{
}

 template<class T>
 void Arbol<T>::insertar(T dato)
 {
     if (raiz == NULL) {
         raiz = new Nodo<T>(dato);
         return;
     }
     Nodo<T>* A = raiz;
     while (true) {
         if (dato < A->getDato()) {
             if (A->getIzq() == NULL) {
                 A->setIzq(new Nodo<T>(dato)); 
             return;
             }
             A = A->getIzq();
         }
         else if (dato > A->getDato()) {
             if (A->getDer() == NULL) { 
                 A->setDer(new Nodo<T>(dato));
             return;
             }
             A = A->getDer();
         }
         else {
             A->setCont(A->getCont() + 1);
             return;
         }
     }
 }

 template<class T>
  int Arbol<T>::contarNodos()
 {
      int cont = 0;
      std::stack<Nodo<T>*> pila;
      if (raiz != NULL) pila.push(raiz);
      while (!pila.empty()) {
          Nodo<T>* n = pila.top();
          pila.pop();
          cont++;
          if (n->getIzq() != NULL) pila.push(n->getIzq());
          if (n->getDer() != NULL) pila.push(n->getDer());
      }
      return cont;
  }

 template<class T>
  int Arbol<T>::calcularAltura()
 {
      int niveles = 0;
      std::queue<Nodo<T>*> cola;
      if (raiz != NULL) cola.push(raiz);
      while (!cola.empty()) {
          int cantidad = (int)cola.size();          
          for (int i = 0; i < cantidad; i++) {
              Nodo<T>* n = cola.front();
              cola.pop();
              if (n->getIzq() != NULL) cola.push(n->getIzq());
              if (n->getDer() != NULL) cola.push(n->getDer());
          }
          niveles++;
      }
      return niveles;
  }

 template<class T>
  void Arbol<T>::mostrarInOrder()
 {
      stack<Nodo<T>*> pila;
      Nodo<T>* A = raiz;
      while (A != NULL || !pila.empty()) {
          while (A != NULL) {
              pila.push(A);
              A = A->getIzq();
          }
          A = pila.top();
          pila.pop();
          cout << A->getDato() << " y se repite: " << A->getCont()<<endl;
          A = A->getDer();
      }
   cout << endl;
 }

 template<class T>
  bool Arbol<T>::eliminar(T dato)
 {
      Nodo<T>* padre = NULL;
      Nodo<T>* A = raiz;
      while (A != NULL && (dato < A->getDato() || dato > A->getDato())) {
          padre = A;
          if (dato < A->getDato()) A = A->getIzq();
          else                     A = A->getDer();
      }
      if (A == NULL) return false;                 

      if (A->getIzq() == NULL && A->getDer() == NULL) {
          if (padre == NULL)               raiz = NULL;
          else if (padre->getIzq() == A)   padre->setIzq(NULL);
          else                             padre->setDer(NULL);
          delete A;
      }
      else {
          Nodo<T>* p = A;                           
          Nodo<T>* n;                              
          if (A->getDer() != NULL) {
              n = A->getDer();
              while (n->getIzq() != NULL) { p = n; n = n->getIzq(); }
              A->setDato(n->getDato());
              if (p == A) p->setDer(n->getDer());
              else        p->setIzq(n->getDer());
          }
          else {
              n = A->getIzq();
              while (n->getDer() != NULL) { p = n; n = n->getDer(); }
              A->setDato(n->getDato());
              if (p == A) p->setIzq(n->getIzq());
              else        p->setDer(n->getIzq());
          }
          delete n;
      }
      return true;
  }

 template<class T>
 Nodo<T>* Arbol<T>::buscar(T dato)
 {
      Nodo<T>* A = raiz;
      while (A != NULL) {
          if (dato < A->getDato())  
              A = A->getIzq();
          else if (dato > A->getDato())  
              A = A->getDer();
          else 
              return A;
      }
      return NULL;
  }

 template<class T>
  bool Arbol<T>::obtenerMenor(T& dato)
 {
      if (raiz == NULL) return false;
      Nodo<T>* A = raiz;
      while (A->getIzq() != NULL) A = A->getIzq();
      dato = A->getDato();
      return true;
  }

 template<class T>
  bool Arbol<T>::obtenerMayor(T& dato)
 {
      if (raiz == NULL) return false;
      Nodo<T>* A = raiz;
      while (A->getDer() != NULL) A = A->getDer();
      dato = A->getDato();
      return true;
  }

 template<class T>
  void Arbol<T>::leerArchivo()
 {
          int cont = 0;
          ifstream arch("cien_anios_de_soledad.txt");
          if (!arch) {
              cout << "Archivo inexistente" << endl;
          }
          string palabra;
          while (arch >> palabra) {
              quitarTildes(palabra);
              insertar(palabra);
              cont++;
          }
          cout << "Palabras leidas " << cont << endl;
      }

  template<class T>
   void Arbol<T>::quitarTildes(string& palabra)
  {
      string resultado = "";
      for (size_t i = 0; i < palabra.length(); i++) {
          unsigned char c = palabra[i];
          if (c >= 'A' && c <= 'Z') resultado += (char)(c - 'A' + 'a');   
          else if (c >= 'a' && c <= 'z') resultado += (char)c;
          else if (c == 0xC3 && i + 1 < palabra.length()) {               
              unsigned char c2 = palabra[++i];
              switch (c2) {
              case 0xA1: case 0x81: resultado += 'a'; break;              
              case 0xA9: case 0x89: resultado += 'e'; break;              
              case 0xAD: case 0x8D: resultado += 'i'; break;              
              case 0xB3: case 0x93: resultado += 'o'; break;              
              case 0xBA: case 0x9A:
              case 0xBC: case 0x9C: resultado += 'u'; break;              
              case 0xB1: case 0x91: resultado += 'n'; break;              
              }
          }
          else if (c >= 0x80) {                                           
              while (i + 1 < palabra.length() && ((unsigned char)palabra[i + 1] & 0xC0) == 0x80) i++;
          }
      }
      palabra = resultado;
  }
