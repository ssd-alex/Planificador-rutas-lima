#include "estructuras_auxiliares.h"
#include <iostream>

// --- PILA ---
Pila* crearPila() {
    Pila* p = new Pila;
    p->tope = nullptr;
    return p;
}
void push(Pila* p, int dato) {
    NodoPila* nuevo = new NodoPila{dato, p->tope};
    p->tope = nuevo;
}
int pop(Pila* p) {
    if (estaVaciaPila(p)) return -1;
    NodoPila* temp = p->tope;
    int dato = temp->dato;
    p->tope = p->tope->siguiente;
    delete temp;
    return dato;
}
bool estaVaciaPila(Pila* p) {
    return p->tope == nullptr;
}
void destruirPila(Pila* p) {
    while (!estaVaciaPila(p)) pop(p);
    delete p;
}

// --- COLA ---
Cola* crearCola() {
    Cola* c = new Cola;
    c->frente = c->final = nullptr;
    return c;
}
void encolar(Cola* c, int dato) {
    NodoCola* nuevo = new NodoCola{dato, nullptr};
    if (estaVaciaCola(c)) {
        c->frente = c->final = nuevo;
    } else {
        c->final->siguiente = nuevo;
        c->final = nuevo;
    }
}
int desencolar(Cola* c) {
    if (estaVaciaCola(c)) return -1;
    NodoCola* temp = c->frente;
    int dato = temp->dato;
    c->frente = c->frente->siguiente;
    if (c->frente == nullptr) c->final = nullptr;
    delete temp;
    return dato;
}
bool estaVaciaCola(Cola* c) {
    return c->frente == nullptr;
}
void destruirCola(Cola* c) {
    while (!estaVaciaCola(c)) desencolar(c);
    delete c;
}

// --- MONTÍCULO MÍNIMO ---
Monticulo* crearMonticulo(int capacidad) {
    Monticulo* m = new Monticulo;
    m->capacidad = capacidad;
    m->tamano = 0;
    m->arreglo = new ArcoMST[capacidad];
    return m;
}
void intercambiar(ArcoMST* a, ArcoMST* b) {
    ArcoMST temp = *a;
    *a = *b;
    *b = temp;
}
void insertarMonticulo(Monticulo* m, int origen, int destino, int peso) {
    if (m->tamano == m->capacidad) return;
    m->arreglo[m->tamano] = {origen, destino, peso};
    int i = m->tamano;
    m->tamano++;
    while (i != 0 && m->arreglo[(i - 1) / 2].peso > m->arreglo[i].peso) {
        intercambiar(&m->arreglo[i], &m->arreglo[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}
void minHeapify(Monticulo* m, int i) {
    int izq = 2 * i + 1;
    int der = 2 * i + 2;
    int menor = i;
    if (izq < m->tamano && m->arreglo[izq].peso < m->arreglo[menor].peso) menor = izq;
    if (der < m->tamano && m->arreglo[der].peso < m->arreglo[menor].peso) menor = der;
    if (menor != i) {
        intercambiar(&m->arreglo[i], &m->arreglo[menor]);
        minHeapify(m, menor);
    }
}
ArcoMST extraerMinimo(Monticulo* m) {
    if (m->tamano <= 0) return {-1, -1, -1};
    if (m->tamano == 1) {
        m->tamano--;
        return m->arreglo[0];
    }
    ArcoMST raiz = m->arreglo[0];
    m->arreglo[0] = m->arreglo[m->tamano - 1];
    m->tamano--;
    minHeapify(m, 0);
    return raiz;
}
bool estaVacioMonticulo(Monticulo* m) {
    return m->tamano == 0;
}
void destruirMonticulo(Monticulo* m) {
    delete[] m->arreglo;
    delete m;
}

// --- UNION-FIND ---
UnionFind* crearUnionFind(int n) {
    UnionFind* uf = new UnionFind;
    uf->n = n;
    uf->padre = new int[n];
    uf->rango = new int[n];
    for (int i = 0; i < n; i++) {
        uf->padre[i] = i;
        uf->rango[i] = 0;
    }
    return uf;
}
int find(UnionFind* uf, int i) {
    if (uf->padre[i] != i) {
        uf->padre[i] = find(uf, uf->padre[i]); // Compresión de caminos
    }
    return uf->padre[i];
}
void unir(UnionFind* uf, int i, int j) {
    int raizI = find(uf, i);
    int raizJ = find(uf, j);
    if (raizI != raizJ) {
        if (uf->rango[raizI] < uf->rango[raizJ]) {
            uf->padre[raizI] = raizJ;
        } else if (uf->rango[raizI] > uf->rango[raizJ]) {
            uf->padre[raizJ] = raizI;
        } else {
            uf->padre[raizJ] = raizI;
            uf->rango[raizI]++;
        }
    }
}
void destruirUnionFind(UnionFind* uf) {
    delete[] uf->padre;
    delete[] uf->rango;
    delete uf;
}