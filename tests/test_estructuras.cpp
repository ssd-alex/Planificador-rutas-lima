#include <iostream>
#include <cassert>
#include "../src/estructuras_auxiliares.h"

void test_pila() {
    Pila* p = crearPila();
    push(p, 10);
    push(p, 20);
    assert(pop(p) == 20);
    assert(pop(p) == 10);
    assert(estaVaciaPila(p) == true);
    destruirPila(p);
    std::cout << "Pila: OK\n";
}

void test_cola() {
    Cola* c = crearCola();
    encolar(c, 1);
    encolar(c, 2);
    assert(desencolar(c) == 1);
    assert(desencolar(c) == 2);
    assert(estaVaciaCola(c) == true);
    destruirCola(c);
    std::cout << "Cola: OK\n";
}

void test_monticulo() {
    Monticulo* m = crearMonticulo(10);
    insertarMonticulo(m, 0, 1, 50);
    insertarMonticulo(m, 1, 2, 10);
    insertarMonticulo(m, 2, 3, 30);
    
    Arista min1 = extraerMinimo(m);
    assert(min1.peso == 10); // El menor debe salir primero
    
    Arista min2 = extraerMinimo(m);
    assert(min2.peso == 30);
    
    destruirMonticulo(m);
    std::cout << "Monticulo: OK\n";
}

void test_unionfind() {
    UnionFind* uf = crearUnionFind(5);
    unir(uf, 0, 1);
    unir(uf, 2, 3);
    
    assert(find(uf, 0) == find(uf, 1));
    assert(find(uf, 2) == find(uf, 3));
    assert(find(uf, 0) != find(uf, 2));
    
    unir(uf, 1, 2); // Une los dos grupos
    assert(find(uf, 0) == find(uf, 3));
    
    destruirUnionFind(uf);
    std::cout << "Union-Find: OK\n";
}

int main() {
    std::cout << "Iniciando pruebas de estructuras auxiliares...\n";
    test_pila();
    test_cola();
    test_monticulo();
    test_unionfind();
    std::cout << "Todos los tests pasaron exitosamente.\n";
    return 0;
}