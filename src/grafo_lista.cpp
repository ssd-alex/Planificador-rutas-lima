// grafo_lista.cpp -- GrafoLista con listas de adyacencia enlazadas propias.
#include "grafo.h"
#include <cstring>

static void copiarTexto(char* dest, const char* src) {
    std::strncpy(dest, src, MAX_NOMBRE - 1);
    dest[MAX_NOMBRE - 1] = '\0';
}

GrafoLista* lista_crear(int capacidad) {
    if (capacidad <= 0) capacidad = 1;
    GrafoLista* g = new GrafoLista;
    g->n = 0; g->m = 0; g->capacidad = capacidad;
    g->vertices = new Vertice[capacidad];
    g->cabezas  = new Arista*[capacidad];
    for (int i = 0; i < capacidad; i++) g->cabezas[i] = nullptr;
    return g;
}

void lista_destruir(GrafoLista* g) {
    if (!g) return;
    for (int u = 0; u < g->n; u++) {
        Arista* a = g->cabezas[u];
        while (a) { Arista* sig = a->sig; delete a; a = sig; }
    }
    delete[] g->cabezas;
    delete[] g->vertices;
    delete g;
}

int lista_agregarVertice(GrafoLista* g, const char* nombre, const char* linea) {
    if (g->n >= g->capacidad) return -1;
    copiarTexto(g->vertices[g->n].nombre, nombre);
    copiarTexto(g->vertices[g->n].linea, linea);
    g->cabezas[g->n] = nullptr;
    return g->n++;
}

bool lista_agregarArista(GrafoLista* g, int u, int v, int peso, bool esTransbordo) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n || u == v || peso <= 0) return false;
    if (lista_existeArista(g, u, v)) return false;
    // insercion al inicio: O(1) tras verificar duplicados (O(grado))
    Arista* a = new Arista{v, peso, esTransbordo, g->cabezas[u]}; g->cabezas[u] = a;
    Arista* b = new Arista{u, peso, esTransbordo, g->cabezas[v]}; g->cabezas[v] = b;
    g->m++;
    return true;
}

// Quita de la lista la arista hacia 'v'. Devuelve true si existia.
static bool quitar(Arista** cabeza, int v) {
    for (Arista** p = cabeza; *p; p = &(*p)->sig) {
        if ((*p)->destino == v) { Arista* borrar = *p; *p = borrar->sig; delete borrar; return true; }
    }
    return false;
}

bool lista_eliminarArista(GrafoLista* g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n) return false;
    if (!quitar(&g->cabezas[u], v)) return false;
    quitar(&g->cabezas[v], u);
    g->m--;
    return true;
}

bool lista_existeArista(const GrafoLista* g, int u, int v) {
    return lista_pesoArista(g, u, v) != SIN_ARISTA;
}

int lista_pesoArista(const GrafoLista* g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n) return SIN_ARISTA;
    for (const Arista* a = g->cabezas[u]; a; a = a->sig)
        if (a->destino == v) return a->peso;
    return SIN_ARISTA;
}

const Arista* lista_vecinos(const GrafoLista* g, int u) {
    if (u < 0 || u >= g->n) return nullptr;
    return g->cabezas[u];
}

int lista_buscarVertice(const GrafoLista* g, const char* nombre, const char* linea) {
    for (int i = 0; i < g->n; i++)
        if (std::strcmp(g->vertices[i].nombre, nombre) == 0 && std::strcmp(g->vertices[i].linea, linea) == 0)
            return i;
    return -1;
}

const Vertice& lista_vertice(const GrafoLista* g, int id) { return g->vertices[id]; }
int lista_numVertices(const GrafoLista* g) { return g->n; }
int lista_numAristas(const GrafoLista* g)  { return g->m; }
int lista_capacidad(const GrafoLista* g)   { return g->capacidad; }