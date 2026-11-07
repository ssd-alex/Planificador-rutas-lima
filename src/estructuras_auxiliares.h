#ifndef ESTRUCTURAS_AUXILIARES_H
#define ESTRUCTURAS_AUXILIARES_H

#include "grafo.h" // Se asume que aquí tu compañero definió la struct Arista

// --- PILA ---
struct NodoPila {
    int dato;
    NodoPila* siguiente;
};
struct Pila {
    NodoPila* tope;
};
Pila* crearPila();
void push(Pila* p, int dato);
int pop(Pila* p);
bool estaVaciaPila(Pila* p);
void destruirPila(Pila* p);

// --- COLA ---
struct NodoCola {
    int dato;
    NodoCola* siguiente;
};
struct Cola {
    NodoCola* frente;
    NodoCola* final;
};
Cola* crearCola();
void encolar(Cola* c, int dato);
int desencolar(Cola* c);
bool estaVaciaCola(Cola* c);
void destruirCola(Cola* c);

// --- MONTÍCULO MÍNIMO (MIN-HEAP) ---
struct Monticulo {
    Arista* arreglo;
    int capacidad;
    int tamano;
};
Monticulo* crearMonticulo(int capacidad);
void insertarMonticulo(Monticulo* m, int origen, int destino, int peso);
Arista extraerMinimo(Monticulo* m);
bool estaVacioMonticulo(Monticulo* m);
void destruirMonticulo(Monticulo* m);

// --- UNION-FIND ---
struct UnionFind {
    int* padre;
    int* rango;
    int n;
};
UnionFind* crearUnionFind(int n);
int find(UnionFind* uf, int i); // Incluye compresión de caminos
void unir(UnionFind* uf, int i, int j);
void destruirUnionFind(UnionFind* uf);

#endif