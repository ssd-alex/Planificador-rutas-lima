// Prueba del modulo Grafo: casos de borde, red real, y lista contra matriz.
#include "../src/grafo.h"
#include <cstdio>

static int fallos = 0;
#define VERIFICAR(cond) do { if (!(cond)) { std::printf("FALLO linea %d: %s\n", __LINE__, #cond); fallos++; } } while (0)

int main() {
    // --- casos de borde con un grafo pequeno
    GrafoLista* p = lista_crear(3);
    int a = lista_agregarVertice(p, "A", "L"), b = lista_agregarVertice(p, "B", "L"), c = lista_agregarVertice(p, "C", "L");
    VERIFICAR(lista_agregarVertice(p, "D", "L") == -1);          // lleno
    VERIFICAR(lista_agregarArista(p, a, b, 2, false));
    VERIFICAR(!lista_agregarArista(p, b, a, 2, false));          // repetida
    VERIFICAR(!lista_agregarArista(p, a, a, 2, false));          // lazo
    VERIFICAR(!lista_agregarArista(p, a, c, 0, false));          // peso invalido
    VERIFICAR(!lista_agregarArista(p, a, 9, 1, false));          // vertice inexistente
    VERIFICAR(lista_pesoArista(p, b, a) == 2 && lista_numAristas(p) == 1);
    VERIFICAR(lista_eliminarArista(p, a, b) && lista_numAristas(p) == 0 && !lista_existeArista(p, a, b));
    VERIFICAR(!lista_eliminarArista(p, a, b));
    lista_destruir(p);

    // --- red real
    GrafoLista* g = lista_crear(100);
    char msg[200];
    bool ok = cargarRed("datos/estaciones.csv", "datos/conexiones.csv", g, msg, sizeof msg);
    if (!ok) { std::printf("ERROR de carga: %s\n", msg); return 1; }
    std::printf("Lista:  %d vertices, %d aristas\n", lista_numVertices(g), lista_numAristas(g));
    VERIFICAR(lista_numVertices(g) >= 40);

    GrafoMatriz* m = matriz_crear(100);
    VERIFICAR(matriz_copiarDesde(m, g));
    std::printf("Matriz: %d vertices, %d aristas\n", matriz_numVertices(m), matriz_numAristas(m));
    VERIFICAR(matriz_numVertices(m) == lista_numVertices(g) && matriz_numAristas(m) == lista_numAristas(g));

    // lista y matriz deben coincidir en TODOS los pares
    for (int u = 0; u < lista_numVertices(g); u++)
        for (int v = 0; v < lista_numVertices(g); v++)
            VERIFICAR(lista_pesoArista(g, u, v) == matriz_pesoArista(m, u, v));

    int central = lista_buscarVertice(g, "Central", "Metropolitano"), grau = lista_buscarVertice(g, "Grau", "Linea 1");
    VERIFICAR(central >= 0 && grau >= 0 && lista_existeArista(g, central, grau) && matriz_esTransbordo(m, central, grau));
    VERIFICAR(lista_buscarVertice(g, "Inexistente", "X") == -1);

    // archivo inexistente
    GrafoLista* h = lista_crear(5);
    VERIFICAR(!cargarRed("no_existe.csv", "no_existe2.csv", h, msg, sizeof msg));
    lista_destruir(h);

    matriz_destruir(m);
    lista_destruir(g);
    std::printf(fallos == 0 ? "TODAS LAS PRUEBAS PASARON\n" : "%d fallos\n", fallos);
    return fallos != 0;
}