#ifndef ESTRUCTURAS_AUXILIARES_H
#define ESTRUCTURAS_AUXILIARES_H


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
int pop(Pila* p);                 // devuelve -1 si la pila esta vacia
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
int desencolar(Cola* c);          // devuelve -1 si la cola esta vacia
bool estaVaciaCola(Cola* c);
void destruirCola(Cola* c);

// --- MONTICULO MINIMO (MIN-HEAP) ---
// ArcoMST: elemento del monticulo. Para Kruskal y Prim es una arista (origen, destino, peso).
// Para Dijkstra se puede usar destino = vertice y peso = distancia.
struct ArcoMST {
    int origen;
    int destino;
    int peso;
};
struct Monticulo {
    ArcoMST* arreglo;
    int capacidad;
    int tamano;
};
Monticulo* crearMonticulo(int capacidad);
void insertarMonticulo(Monticulo* m, int origen, int destino, int peso);
ArcoMST extraerMinimo(Monticulo* m);   // devuelve {-1,-1,-1} si esta vacio
bool estaVacioMonticulo(Monticulo* m);
void destruirMonticulo(Monticulo* m);

// --- UNION-FIND ---
struct UnionFind {
    int* padre;
    int* rango;
    int n;
};
UnionFind* crearUnionFind(int n);
int find(UnionFind* uf, int i);        // incluye compresion de caminos
void unir(UnionFind* uf, int i, int j); // union por rango
void destruirUnionFind(UnionFind* uf);

#endif