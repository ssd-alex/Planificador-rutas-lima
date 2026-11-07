// grafo_matriz.cpp -- GrafoMatriz con matriz de adyacencia plana.
#include "grafo.h"
#include <cstring>

static void copiarTexto(char* dest, const char* src) {
    std::strncpy(dest, src, MAX_NOMBRE - 1);
    dest[MAX_NOMBRE - 1] = '\0';
}

GrafoMatriz* matriz_crear(int capacidad) {
    if (capacidad <= 0) capacidad = 1;
    GrafoMatriz* g = new GrafoMatriz;
    g->n = 0; g->m = 0; g->capacidad = capacidad;
    g->vertices   = new Vertice[capacidad];
    g->pesos      = new int[capacidad * capacidad];
    g->transbordo = new bool[capacidad * capacidad];
    for (int i = 0; i < capacidad * capacidad; i++) { g->pesos[i] = SIN_ARISTA; g->transbordo[i] = false; }
    return g;
}

void matriz_destruir(GrafoMatriz* g) {
    if (!g) return;
    delete[] g->transbordo;
    delete[] g->pesos;
    delete[] g->vertices;
    delete g;
}

int matriz_agregarVertice(GrafoMatriz* g, const char* nombre, const char* linea) {
    if (g->n >= g->capacidad) return -1;
    copiarTexto(g->vertices[g->n].nombre, nombre);
    copiarTexto(g->vertices[g->n].linea, linea);
    return g->n++;
}

bool matriz_agregarArista(GrafoMatriz* g, int u, int v, int peso, bool esTransbordo) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n || u == v || peso <= 0) return false;
    int c = g->capacidad;
    if (g->pesos[u * c + v] != SIN_ARISTA) return false;
    g->pesos[u * c + v] = g->pesos[v * c + u] = peso;
    g->transbordo[u * c + v] = g->transbordo[v * c + u] = esTransbordo;
    g->m++;
    return true;
}

bool matriz_eliminarArista(GrafoMatriz* g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n) return false;
    int c = g->capacidad;
    if (g->pesos[u * c + v] == SIN_ARISTA) return false;
    g->pesos[u * c + v] = g->pesos[v * c + u] = SIN_ARISTA;
    g->transbordo[u * c + v] = g->transbordo[v * c + u] = false;
    g->m--;
    return true;
}

bool matriz_existeArista(const GrafoMatriz* g, int u, int v) {
    return matriz_pesoArista(g, u, v) != SIN_ARISTA;
}

int matriz_pesoArista(const GrafoMatriz* g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n) return SIN_ARISTA;
    return g->pesos[u * g->capacidad + v];
}

bool matriz_esTransbordo(const GrafoMatriz* g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n) return false;
    return g->transbordo[u * g->capacidad + v];
}

int matriz_buscarVertice(const GrafoMatriz* g, const char* nombre, const char* linea) {
    for (int i = 0; i < g->n; i++)
        if (std::strcmp(g->vertices[i].nombre, nombre) == 0 && std::strcmp(g->vertices[i].linea, linea) == 0)
            return i;
    return -1;
}

const Vertice& matriz_vertice(const GrafoMatriz* g, int id) { return g->vertices[id]; }
int matriz_numVertices(const GrafoMatriz* g) { return g->n; }
int matriz_numAristas(const GrafoMatriz* g)  { return g->m; }
int matriz_capacidad(const GrafoMatriz* g)   { return g->capacidad; }

bool matriz_copiarDesde(GrafoMatriz* g, const GrafoLista* origen) {
    if (g->n != 0 || origen->n > g->capacidad) return false;
    for (int i = 0; i < origen->n; i++)
        matriz_agregarVertice(g, origen->vertices[i].nombre, origen->vertices[i].linea);
    for (int u = 0; u < origen->n; u++)
        for (const Arista* a = lista_vecinos(origen, u); a; a = a->sig)
            if (u < a->destino) matriz_agregarArista(g, u, a->destino, a->peso, a->esTransbordo);
    return true;
}