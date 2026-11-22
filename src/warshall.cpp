#include "warshall.h"

MatrizCaminos* caminos_crear(const GrafoMatriz* g) {
    int n = matriz_numVertices(g);
    MatrizCaminos* c = new MatrizCaminos;
    c->n = n;
    c->alcanza = new bool[(n > 0 ? n : 1) * (n > 0 ? n : 1)];
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++)
            c->alcanza[u * n + v] = (u == v) || matriz_existeArista(g, u, v);
    return c;
}

void caminos_destruir(MatrizCaminos* c) {
    if (!c) return;
    delete[] c->alcanza;
    delete c;
}

// Para cada intermedio k: si u llega a k y k llega a v, entonces u llega a v.
void caminos_warshall(MatrizCaminos* c) {
    int n = c->n;
    for (int k = 0; k < n; k++)
        for (int u = 0; u < n; u++) {
            if (!c->alcanza[u * n + k]) continue;   // poda: sin camino u->k no hay nada que propagar
            for (int v = 0; v < n; v++)
                if (c->alcanza[k * n + v]) c->alcanza[u * n + v] = true;
        }
}

bool caminos_hayCamino(const MatrizCaminos* c, int u, int v) {
    return c->alcanza[u * c->n + v];
}

int caminos_paresSinCamino(const MatrizCaminos* c) {
    int n = c->n, cuenta = 0;
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++)
            if (u != v && !c->alcanza[u * n + v]) cuenta++;
    return cuenta;
}