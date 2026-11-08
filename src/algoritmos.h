#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "grafo.h"
#include "estructuras_auxiliares.h"

// RF4: Detección de zonas innacesibles usando DFS recursivo.
bool algoritmos_zonas_inaccesibles(const GrafoLista* g);

// RF2 y RF3: Dijkstra version Matriz (O(V^2))
int algoritmos_dijkstra_matriz(const GrafoMatriz* g, int origen, int destino, bool optTransbordos);

// RF2 y RF3: Dijkstra version Montículo (O((V+E) log V))
int algoritmos_dijkstra_monticulo(const GrafoLista* g, int origen, int destino, bool optTransbordos);

#endif