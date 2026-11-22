// Prueba de Warshall: casos de borde, grafo pequeno, y red real contra DFS.
#include <cstdio>
#include "../src/grafo.h"
#include "../src/warshall.h"
#include "../src/algoritmos.h"

static int fallos = 0;
#define VERIFICAR(c) do { if (!(c)) { std::printf("FALLO linea %d: %s\n", __LINE__, #c); fallos++; } } while (0)

int main() {
    // --- grafo pequeno: componente {0,1,2} con camino 0-1-2, componente {3,4}, vertice 5 aislado
    GrafoMatriz* m = matriz_crear(6);
    for (int i = 0; i < 6; i++) matriz_agregarVertice(m, "E", "L");
    matriz_agregarArista(m, 0, 1, 2, false);
    matriz_agregarArista(m, 1, 2, 3, false);
    matriz_agregarArista(m, 3, 4, 1, false);
    MatrizCaminos* c = caminos_crear(m);
    VERIFICAR(!caminos_hayCamino(c, 0, 2));     // antes de Warshall solo hay aristas directas
    caminos_warshall(c);
    VERIFICAR(caminos_hayCamino(c, 0, 2) && caminos_hayCamino(c, 2, 0));   // transitividad y simetria
    VERIFICAR(caminos_hayCamino(c, 3, 4));
    VERIFICAR(!caminos_hayCamino(c, 0, 3) && !caminos_hayCamino(c, 5, 0)); // componentes distintas
    VERIFICAR(caminos_hayCamino(c, 5, 5));                                  // un vertice llega a si mismo
    // pares sin camino: 6*5 = 30 ordenados; con camino: (0,1,2)->6, (3,4)->2  => 22 sin camino
    VERIFICAR(caminos_paresSinCamino(c) == 22);
    caminos_destruir(c); matriz_destruir(m);

    // --- grafo vacio y de un vertice
    GrafoMatriz* v0 = matriz_crear(1);
    MatrizCaminos* c0 = caminos_crear(v0);
    caminos_warshall(c0);
    VERIFICAR(caminos_paresSinCamino(c0) == 0);
    caminos_destruir(c0); matriz_destruir(v0);

    // --- red real: Warshall debe coincidir con la conectividad de DFS
    GrafoLista* g = lista_crear(200);
    char msg[200];
    VERIFICAR(cargarRed("datos/estaciones.csv", "datos/conexiones.csv", g, msg, sizeof msg));
    GrafoMatriz* mr = matriz_crear(200);
    VERIFICAR(matriz_copiarDesde(mr, g));
    MatrizCaminos* cr = caminos_crear(mr);
    caminos_warshall(cr);
    VERIFICAR(caminos_paresSinCamino(cr) == 0);               // red conexa
    VERIFICAR(!algoritmos_zonas_inaccesibles(g));             // DFS coincide
    caminos_destruir(cr);

    // aislar un vertice: cerrar todas sus aristas y comprobar que Warshall y DFS lo detectan
    int ves = lista_buscarVertice(g, "Villa El Salvador", "Linea 1");
    VERIFICAR(ves >= 0);
    for (const Arista* a = lista_vecinos(g, ves); a; a = lista_vecinos(g, ves)) {
        int destino = a->destino;
        lista_eliminarArista(g, ves, destino);
        matriz_eliminarArista(mr, ves, destino);
    }
    cr = caminos_crear(mr);
    caminos_warshall(cr);
    int n = lista_numVertices(g);
    VERIFICAR(caminos_paresSinCamino(cr) == 2 * (n - 1));     // 1 aislado: (n-1) pares en cada sentido
    VERIFICAR(algoritmos_zonas_inaccesibles(g));
    caminos_destruir(cr); matriz_destruir(mr); lista_destruir(g);

    std::printf(fallos == 0 ? "Warshall: TODAS LAS PRUEBAS PASARON\n" : "Warshall: %d FALLOS\n", fallos);
    return fallos == 0 ? 0 : 1;
}