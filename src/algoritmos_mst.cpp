#include "algoritmos_mst.h"

// Código de Prim
int prim(Grafo* g, int inicio) {
    int n = g->num_vertices;
    bool* visitado = new bool[n]{false};
    Monticulo* pq = crearMonticulo(g->num_aristas * 2); 
    int mst_costo = 0;

    NodoLista* actual = g->listas[inicio].cabeza;
    while(actual != nullptr) {
        insertarMonticulo(pq, inicio, actual->destino, actual->peso);
        actual = actual->siguiente;
    }
    visitado[inicio] = true;

    while (!estaVacioMonticulo(pq)) {
        Arista a = extraerMinimo(pq);
        
        if (visitado[a.destino]) continue;

        mst_costo += a.peso;
        visitado[a.destino] = true;

        actual = g->listas[a.destino].cabeza;
        while(actual != nullptr) {
            if (!visitado[actual->destino]) {
                insertarMonticulo(pq, a.destino, actual->destino, actual->peso);
            }
            actual = actual->siguiente;
        }
    }
    
    destruirMonticulo(pq);
    delete[] visitado;
    
    return mst_costo;
}

// Código de Kruskal
int kruskal(Grafo* g) {
    int mst_costo = 0;
    int m = g->num_aristas;
    int n = g->num_vertices;
    
    Arista* aristas = obtenerYOrdenarAristas(g); 
    UnionFind* uf = crearUnionFind(n);

    int aristas_agregadas = 0;
    for (int i = 0; i < m && aristas_agregadas < n - 1; i++) {
        int u = aristas[i].origen;
        int v = aristas[i].destino;
        int peso = aristas[i].peso;

        if (find(uf, u) != find(uf, v)) {
            unir(uf, u, v);
            mst_costo += peso;
            aristas_agregadas++;
        }
    }
    
    destruirUnionFind(uf);
    delete[] aristas;
    
    return mst_costo;
}