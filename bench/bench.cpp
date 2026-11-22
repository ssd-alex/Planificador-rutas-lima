// Banco de mediciones: genera grafos con semilla fija y mide los algoritmos del proyecto.
// Uso (desde la raiz del repo):  make bench    ->  escribe resultados/mediciones.csv y la tabla en pantalla.
#include <cstdio>
#include <chrono>
#include <sys/stat.h>
#include "../src/grafo.h"
#include "../src/algoritmos.h"
#include "../src/algoritmos_mst.h"
#include "../src/warshall.h"

// ---- generador pseudoaleatorio propio (xorshift32): mismos grafos en cualquier PC
static unsigned estado = 2026;
static unsigned sig() { estado ^= estado << 13; estado ^= estado >> 17; estado ^= estado << 5; return estado; }
static int entre(int a, int b) { return a + (int)(sig() % (unsigned)(b - a + 1)); }   // [a, b]

// Grafo conexo: arbol aleatorio (V-1 aristas) + aristas extra hasta tener ~2V aristas (hay ciclos).
static GrafoLista* generar(int V, unsigned semilla) {
    estado = semilla;
    GrafoLista* g = lista_crear(V);
    char nombre[64], linea[64];
    for (int i = 0; i < V; i++) {
        std::snprintf(nombre, sizeof nombre, "E%d", i);
        std::snprintf(linea, sizeof linea, "L%d", i % 5);
        lista_agregarVertice(g, nombre, linea);
    }
    for (int i = 1; i < V; i++) lista_agregarArista(g, i, entre(0, i - 1), entre(1, 3), entre(0, 9) == 0);
    int extra = V + 1, intentos = 0;
    while (extra > 0 && intentos < 50 * V) {
        intentos++;
        int u = entre(0, V - 1), v = entre(0, V - 1);
        if (lista_agregarArista(g, u, v, entre(1, 3), entre(0, 9) == 0)) extra--;
    }
    return g;
}

static double ahora() {
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

int main() {
    const int tamanos[] = {50, 100, 200, 400, 800};
    const int NT = 5;
    const int CONSULTAS = 100;   // pares origen-destino por tamano para Dijkstra
    mkdir("resultados", 0777);
    FILE* f = std::fopen("resultados/mediciones.csv", "w");
    if (!f) { std::printf("No se pudo crear resultados/mediciones.csv\n"); return 1; }
    std::fprintf(f, "V,E,dijkstra_monticulo_ms,dijkstra_matriz_ms,bfs_dfs_ms,prim_ms,kruskal_ms,mst_prim,mst_kruskal,warshall_ms\n");
    std::printf("%5s %6s | %12s %12s | %9s | %9s %9s | %9s %9s | %11s\n", "V", "E",
                "Dijk.monti", "Dijk.matriz", "BFS/DFS", "Prim", "Kruskal", "MST Prim", "MST Krus", "Warshall");
    std::printf("(tiempos en ms; Dijkstra = promedio de %d consultas; otros = promedio de repeticiones)\n", CONSULTAS);

    for (int t = 0; t < NT; t++) {
        int V = tamanos[t];
        GrafoLista* g = generar(V, 2026);
        GrafoMatriz* m = matriz_crear(V);
        matriz_copiarDesde(m, g);
        int E = lista_numAristas(g);

        // --- Dijkstra: mismas consultas para las dos versiones; se comprueba que den igual costo
        int* o = new int[CONSULTAS]; int* d = new int[CONSULTAS];
        for (int q = 0; q < CONSULTAS; q++) { o[q] = entre(0, V - 1); do { d[q] = entre(0, V - 1); } while (d[q] == o[q]); }
        long control1 = 0, control2 = 0;
        double t0 = ahora();
        for (int q = 0; q < CONSULTAS; q++) control1 += algoritmos_dijkstra_monticulo(g, o[q], d[q], false);
        double dm = (ahora() - t0) / CONSULTAS;
        t0 = ahora();
        for (int q = 0; q < CONSULTAS; q++) control2 += algoritmos_dijkstra_matriz(m, o[q], d[q], false);
        double dx = (ahora() - t0) / CONSULTAS;
        if (control1 != control2) std::printf("AVISO: los costos de Dijkstra no coinciden (V=%d)\n", V);
        delete[] o; delete[] d;

        // --- conectividad (DFS) 
        const int R = 200;
        t0 = ahora();
        for (int r = 0; r < R; r++) algoritmos_zonas_inaccesibles(g);
        double dfs = (ahora() - t0) / R;

        // --- Prim y Kruskal
        const int RM = 100;
        int cp = 0, ck = 0;
        t0 = ahora(); for (int r = 0; r < RM; r++) cp = prim(g, 0);   double tp = (ahora() - t0) / RM;
        t0 = ahora(); for (int r = 0; r < RM; r++) ck = kruskal(g);   double tk = (ahora() - t0) / RM;
        if (cp != ck) std::printf("AVISO: Prim y Kruskal difieren (V=%d): %d vs %d\n", V, cp, ck);

        // --- Warshall (incluye crear la matriz de caminos)
        const int RW = (V >= 400) ? 3 : 10;
        t0 = ahora();
        for (int r = 0; r < RW; r++) { MatrizCaminos* c = caminos_crear(m); caminos_warshall(c); caminos_destruir(c); }
        double tw = (ahora() - t0) / RW;

        std::printf("%5d %6d | %12.4f %12.4f | %9.4f | %9.4f %9.4f | %9d %9d | %11.3f\n", V, E, dm, dx, dfs, tp, tk, cp, ck, tw);
        std::fprintf(f, "%d,%d,%.5f,%.5f,%.5f,%.5f,%.5f,%d,%d,%.4f\n", V, E, dm, dx, dfs, tp, tk, cp, ck, tw);
        matriz_destruir(m); lista_destruir(g);
    }
    std::fclose(f);
    std::printf("\nGuardado en resultados/mediciones.csv\n");
    return 0;
}