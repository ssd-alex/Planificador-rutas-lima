#ifndef WARSHALL_H
#define WARSHALL_H

#include "grafo.h"

// TAD MatrizCaminos: matriz booleana n x n guardada en un arreglo plano.
// Invariante: alcanza[u*n + v] es true si existe un camino de u a v (siempre true si u == v).
struct MatrizCaminos {
    int n;
    bool* alcanza;
};

// Pre: g valido. Post: matriz con la adyacencia inicial (aristas directas); aun SIN cerrar.
MatrizCaminos* caminos_crear(const GrafoMatriz* g);
void caminos_destruir(MatrizCaminos* c);

// Warshall: cierre transitivo. Pre: c creado con caminos_crear. Post: c indica alcanzabilidad. O(V^3).
void caminos_warshall(MatrizCaminos* c);

// Pre: 0 <= u,v < n y warshall ya ejecutado. O(1).
bool caminos_hayCamino(const MatrizCaminos* c, int u, int v);

// Cantidad de pares ordenados (u,v), u != v, SIN camino. 0 significa red conexa.
int caminos_paresSinCamino(const MatrizCaminos* c);

#endif