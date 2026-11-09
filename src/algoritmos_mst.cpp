#include "algoritmos_mst.h"

// ---------------------------------------------------------------- Prim
// Usa el monticulo minimo para elegir siempre la arista mas barata que sale del
// conjunto ya visitado. Complejidad: O(E log E) = O(E log V).
int prim(GrafoLista* g, int inicio) {
    int n = lista_numVertices(g);
    if (inicio < 0 || inicio >= n) return -1;

    bool* visitado = new bool[n]();                       // todo en false
    // cada arista dirigida entra a lo sumo una vez: capacidad 2*m
    int capacidad = 2 * lista_numAristas(g);
    if (capacidad < 1) capacidad = 1;
    Monticulo* pq = crearMonticulo(capacidad);
    int mst_costo = 0;

    visitado[inicio] = true;
    for (const Arista* a = lista_vecinos(g, inicio); a; a = a->sig)
        insertarMonticulo(pq, inicio, a->destino, a->peso);

    while (!estaVacioMonticulo(pq)) {
        ArcoMST e = extraerMinimo(pq);

        if (visitado[e.destino]) continue;                // evitaria un ciclo

        mst_costo += e.peso;
        visitado[e.destino] = true;

        for (const Arista* a = lista_vecinos(g, e.destino); a; a = a->sig)
            if (!visitado[a->destino])
                insertarMonticulo(pq, e.destino, a->destino, a->peso);
    }

    destruirMonticulo(pq);
    delete[] visitado;
    return mst_costo;
}

// ------------------------------------------------------------- Kruskal
// Ordena las aristas con el monticulo y las une con union-find si no forman ciclo.
// Complejidad: O(E log E) = O(E log V).
int kruskal(GrafoLista* g) {
    int n = lista_numVertices(g);
    int m = lista_numAristas(g);
    int mst_costo = 0;

    int capacidad = (m < 1) ? 1 : m;
    Monticulo* pq = crearMonticulo(capacidad);
    // cada arista no dirigida se inserta una sola vez (u < destino)
    for (int u = 0; u < n; u++)
        for (const Arista* a = lista_vecinos(g, u); a; a = a->sig)
            if (u < a->destino) insertarMonticulo(pq, u, a->destino, a->peso);

    UnionFind* uf = crearUnionFind(n);
    int aristas_agregadas = 0;
    while (!estaVacioMonticulo(pq) && aristas_agregadas < n - 1) {
        ArcoMST e = extraerMinimo(pq);
        if (find(uf, e.origen) != find(uf, e.destino)) {
            unir(uf, e.origen, e.destino);
            mst_costo += e.peso;
            aristas_agregadas++;
        }
    }

    destruirUnionFind(uf);
    destruirMonticulo(pq);
    return mst_costo;
}