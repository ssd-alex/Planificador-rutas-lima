//algoritmos.cpp -- Implementacion
#include "algoritmos.h"
#include <iostream>

static void dfs_recursivo(const GrafoLista* g, int u, bool visitados[]) {

    visitados[u] = true;

    for (const Arista* a = lista_vecinos(g, u); a; a = a->sig) {

        if(!visitados[a->destino]) {

            dfs_recursivo(g, a->destino, visitados);

        }

    }

}

bool algoritmos_zonas_inaccesibles(const GrafoLista* g) {

    int n = lista_numVertices(g);
    if (n == 0) return false;

    bool* visitados = new bool[n];
    for (int i = 0; i < n; i++) visitados[i] = false;

    dfs_recursivo(g, 0, visitados);

    bool redInconexa = false;
    for (int i = 0; i < n; i++) {

        if (!visitados[i]) {

            redInconexa = true;
            break;

        }

    }

    delete[] visitados;
    return redInconexa;

}

int algoritmos_dijkstra_matriz(const GrafoMatriz* g, int origen, int destino, bool optTransbordos) {

    int n = matriz_numVertices (g);
    if (origen < 0 || origen >= n || destino < 0 || destino >= n) return -1;

    const int INF = 99999999;
    int* distancias = new int[n];
    bool* visitados = new bool[n];

    for (int i = 0; i < n; i++) {

        distancias[i] = INF;
        visitados[i] = false;

    }

    distancias[origen] = 0;

    for (int count = 0; count < n - 1; count++) {

        int u = -1;
        int min_dist = INF;

        for (int v = 0; v < n; v++) {

            if (!visitados[v] && distancias[v] <= min_dist) {

                min_dist = distancias[v];
                u = v;

            }

        }

        if (u == -1 || min_dist == INF) break;
        visitados[u] = true;

        for (int v = 0; v < n; v++) {

            if (!visitados[v]) {

                int peso = matriz_pesoArista(g, u, v);
                if (peso != SIN_ARISTA) {

                    int costoFinal = peso;

                    if (optTransbordos && matriz_esTransbordo(g, u, v)) {

                        costoFinal += PENALIDAD_TRANSBORDO;

                    }

                    if (distancias [u] + costoFinal < distancias[v]){

                        distancias[v] = distancias[u] + costoFinal;

                    }

                }

            }

        }

    }

    int resultado = distancias[destino];

    delete[] distancias;
    delete[] visitados;

    return (resultado == INF) ? -1 : resultado;

}

int algoritmos_dijkstra_monticulo(const GrafoLista* g, int origen, int destino, bool optTransbordos) {
    int n = lista_numVertices(g);
    if (origen < 0 || origen >= n || destino < 0 || destino >= n) return -1;

    const int INF = 99999999;
    int* distancias = new int[n];
    bool* visitados = new bool[n];

    for (int i = 0; i < n; i++) {
        distancias[i] = INF;
        visitados[i] = false;
    }
    
    distancias[origen] = 0;

    Monticulo* pq = crearMonticulo(lista_numAristas(g) * 2 + n); 
    
    insertarMonticulo(pq, origen, origen, 0);

    while (!estaVacioMonticulo(pq)) {
        ArcoMST minArista = extraerMinimo(pq);
        int u = minArista.destino;
        
        if (visitados[u]) continue;
        
        visitados[u] = true;
        
        if (u == destino) break;

        for (const Arista* a = lista_vecinos(g, u); a; a = a->sig) {
            int v = a->destino;
            
            if (!visitados[v]) {
                int costoAdicional = a->peso;
                
                if (optTransbordos && a->esTransbordo) {
                    costoAdicional += PENALIDAD_TRANSBORDO;
                }
                
                if (distancias[u] + costoAdicional < distancias[v]) {
                    distancias[v] = distancias[u] + costoAdicional;
                    insertarMonticulo(pq, u, v, distancias[v]);
                }
            }
        }
    }

    int resultado = distancias[destino];

    destruirMonticulo(pq);
    delete[] distancias;
    delete[] visitados;

    return (resultado == INF) ? -1 : resultado;
}