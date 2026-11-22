// main.cpp -- Menu principal del planificador de rutas de Lima.
// Une los modulos: grafo (A), estructuras auxiliares y MST (B), algoritmos de ruta (C).
// Se ejecuta desde la raiz del repositorio (busca datos/estaciones.csv).
#include "grafo.h"
#include "estructuras_auxiliares.h"
#include "algoritmos.h"
#include "warshall.h"
#include "algoritmos_mst.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int CAPACIDAD = 200;
static const int MAX_LISTADO = 20;

// ------------------------------------------------------------------ entrada
static bool leerLinea(const char* mensaje, char* buf, int tam) {
    std::printf("%s", mensaje);
    if (!std::fgets(buf, tam, stdin)) return false;           // fin de entrada
    int n = (int)std::strlen(buf);
    while (n > 0 && (buf[n-1] == '\n' || buf[n-1] == '\r')) buf[--n] = '\0';
    return true;
}

static char minuscula(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c; }

static void aMinusculas(const char* src, char* dst, int tam) {
    int i = 0;
    for (; src[i] && i < tam - 1; i++) dst[i] = minuscula(src[i]);
    dst[i] = '\0';
}

// Pide una estacion por nombre (sin tildes, mayusculas o minusculas, o parte del nombre).
// Devuelve el id del vertice, o -1 si se cancela (linea vacia) o no hay entrada.
static int elegirEstacion(const GrafoLista* g, const char* etiqueta) {
    int n = lista_numVertices(g);
    char texto[128], buscado[128], nombre[MAX_NOMBRE];
    char mensaje[160];
    std::snprintf(mensaje, sizeof mensaje, "%s (nombre sin tildes, vacio = cancelar): ", etiqueta);

    while (true) {
        if (!leerLinea(mensaje, texto, sizeof texto) || texto[0] == '\0') return -1;
        aMinusculas(texto, buscado, sizeof buscado);

        int* coinc = new int[n];
        int cant = 0;
        // 1) coincidencia exacta
        for (int i = 0; i < n; i++) {
            aMinusculas(lista_vertice(g, i).nombre, nombre, sizeof nombre);
            if (std::strcmp(nombre, buscado) == 0) coinc[cant++] = i;
        }
        // 2) si no hay exactas, contiene el texto
        if (cant == 0) {
            for (int i = 0; i < n; i++) {
                aMinusculas(lista_vertice(g, i).nombre, nombre, sizeof nombre);
                if (std::strstr(nombre, buscado)) coinc[cant++] = i;
            }
        }

        int elegido = -1;
        if (cant == 0) {
            std::printf("  No se encontro ninguna estacion con ese nombre.\n");
        } else if (cant == 1) {
            elegido = coinc[0];
        } else if (cant > MAX_LISTADO) {
            std::printf("  Hay %d coincidencias; escribe mas letras del nombre.\n", cant);
        } else {
            std::printf("  Hay varias coincidencias:\n");
            for (int k = 0; k < cant; k++)
                std::printf("    [%d] %s (%s)\n", coinc[k], lista_vertice(g, coinc[k]).nombre,
                            lista_vertice(g, coinc[k]).linea);
            char num[32];
            if (leerLinea("  Escribe el numero entre corchetes: ", num, sizeof num)) {
                char* fin;
                long id = std::strtol(num, &fin, 10);
                if (num[0] != '\0' && *fin == '\0')
                    for (int k = 0; k < cant; k++) if (coinc[k] == id) elegido = (int)id;
                if (elegido == -1) std::printf("  Numero no valido.\n");
            }
        }
        delete[] coinc;
        if (elegido != -1) {
            std::printf("  -> %s (%s)\n", lista_vertice(g, elegido).nombre, lista_vertice(g, elegido).linea);
            return elegido;
        }
    }
}

// ------------------------------------------------------------------ carga
static bool cargar(GrafoLista*& g, GrafoMatriz*& m, const char* rEst, const char* rCon) {
    g = lista_crear(CAPACIDAD);
    m = matriz_crear(CAPACIDAD);
    char msg[200];
    if (!cargarRed(rEst, rCon, g, msg, sizeof msg)) {
        std::printf("Error al cargar la red: %s\n", msg);
        lista_destruir(g); matriz_destruir(m); g = nullptr; m = nullptr;
        return false;
    }
    matriz_copiarDesde(m, g);
    return true;
}

// ------------------------------------------------------------------ opciones
static void opcionRuta(const GrafoLista* g, const GrafoMatriz* m, bool menosTransbordos) {
    int o = elegirEstacion(g, "Origen");   if (o < 0) return;
    int d = elegirEstacion(g, "Destino");  if (d < 0) return;
    if (o == d) { std::printf("El origen y el destino son la misma estacion.\n"); return; }

    int r  = algoritmos_dijkstra_monticulo(g, o, d, menosTransbordos);
    int rm = algoritmos_dijkstra_matriz(m, o, d, menosTransbordos);
    if (r < 0) { std::printf("No existe ruta entre esas estaciones.\n"); return; }

    if (menosTransbordos) {
        std::printf("Ruta con menos transbordos: %d transbordo(s), %d min de viaje.\n",
                    r / PENALIDAD_TRANSBORDO, r % PENALIDAD_TRANSBORDO);
    } else {
        std::printf("Ruta de menor tiempo: %d min.\n", r);
    }
    std::printf("(Verificacion con Dijkstra de matriz: %s)\n", r == rm ? "coincide" : "NO COINCIDE");
}

// Lista las estaciones que no se alcanzan desde el vertice 0, con un recorrido en anchura (BFS).
static void listarInaccesibles(const GrafoLista* g) {
    int n = lista_numVertices(g);
    bool* visto = new bool[n];
    for (int i = 0; i < n; i++) visto[i] = false;
    Cola* c = crearCola();
    visto[0] = true; encolar(c, 0);
    while (!estaVaciaCola(c)) {
        int u = desencolar(c);
        for (const Arista* a = lista_vecinos(g, u); a; a = a->sig)
            if (!visto[a->destino]) { visto[a->destino] = true; encolar(c, a->destino); }
    }
    destruirCola(c);
    int cont = 0;
    for (int i = 0; i < n; i++) if (!visto[i]) cont++;
    std::printf("Desde %s (%s) no se puede llegar a %d estacion(es):\n",
                lista_vertice(g, 0).nombre, lista_vertice(g, 0).linea, cont);
    int mostradas = 0;
    for (int i = 0; i < n && mostradas < 30; i++)
        if (!visto[i]) { std::printf("  - %s (%s)\n", lista_vertice(g, i).nombre, lista_vertice(g, i).linea); mostradas++; }
    if (cont > mostradas) std::printf("  ... y %d mas.\n", cont - mostradas);
    delete[] visto;
}

static void opcionZonas(const GrafoLista* g) {
    if (algoritmos_zonas_inaccesibles(g)) {
        std::printf("La red esta DESCONECTADA: hay zonas inaccesibles.\n");
        listarInaccesibles(g);
    } else {
        std::printf("La red es conexa: todas las estaciones son accesibles.\n");
    }
}

static void opcionMST(GrafoLista* g) {
    int p = prim(g, 0);
    int k = kruskal(g);
    std::printf("Costo minimo de expansion: Prim = %d min, Kruskal = %d min.\n", p, k);
    if (algoritmos_zonas_inaccesibles(g))
        std::printf("Aviso: la red esta desconectada; Prim cubre solo la zona de la estacion 0 y Kruskal el bosque completo.\n");
}

static void opcionCerrar(GrafoLista* g, GrafoMatriz* m) {
    int u = elegirEstacion(g, "Estacion A de la conexion");  if (u < 0) return;
    int v = elegirEstacion(g, "Estacion B de la conexion");  if (v < 0) return;
    if (lista_eliminarArista(g, u, v)) {
        matriz_eliminarArista(m, u, v);
        std::printf("Conexion cerrada.\n");
    } else {
        std::printf("Esas estaciones no estan conectadas directamente.\n");
    }
}

static void opcionAbrir(GrafoLista* g, GrafoMatriz* m) {
    int u = elegirEstacion(g, "Estacion A de la conexion");  if (u < 0) return;
    int v = elegirEstacion(g, "Estacion B de la conexion");  if (v < 0) return;
    char txt[32];
    if (!leerLinea("Minutos (entero positivo): ", txt, sizeof txt)) return;
    int min = std::atoi(txt);
    if (!leerLinea("Es transbordo? (1 = si, 0 = no): ", txt, sizeof txt)) return;
    bool trans = std::atoi(txt) == 1;
    if (lista_agregarArista(g, u, v, min, trans)) {
        matriz_agregarArista(m, u, v, min, trans);
        std::printf("Conexion agregada.\n");
    } else {
        std::printf("No se pudo agregar (ya existe, o los datos no son validos).\n");
    }
}

// Lista todos los vertices (estaciones) con su numero, nombre, linea y cantidad de conexiones.
// Warshall sobre la matriz: dice si hay camino entre dos estaciones y cuantos pares no se conectan.
static void opcionAlcanzabilidad(const GrafoLista* g, const GrafoMatriz* m) {
    int o = elegirEstacion(g, "Origen");   if (o < 0) return;
    int d = elegirEstacion(g, "Destino");  if (d < 0) return;
    MatrizCaminos* c = caminos_crear(m);
    caminos_warshall(c);
    std::printf("%s hay camino entre las dos estaciones.\n", caminos_hayCamino(c, o, d) ? "SI" : "NO");
    std::printf("Pares de estaciones sin camino (Warshall): %d%s\n", caminos_paresSinCamino(c),
                caminos_paresSinCamino(c) == 0 ? " (red conexa)" : "");
    caminos_destruir(c);
}

static void opcionListar(const GrafoLista* g) {
    int n = lista_numVertices(g);
    std::printf("\n%-4s %-24s %-14s %s\n", "ID", "ESTACION", "LINEA", "CONEXIONES");
    for (int i = 0; i < n; i++) {
        int grado = 0;
        for (const Arista* a = lista_vecinos(g, i); a; a = a->sig) grado++;
        std::printf("%-4d %-24s %-14s %d\n", i, lista_vertice(g, i).nombre, lista_vertice(g, i).linea, grado);
    }
    std::printf("Total: %d estaciones, %d conexiones.\n", n, lista_numAristas(g));
}

// ------------------------------------------------------------------ main
int main(int argc, char** argv) {
    const char* rEst = (argc > 2) ? argv[1] : "datos/estaciones.csv";
    const char* rCon = (argc > 2) ? argv[2] : "datos/conexiones.csv";

    GrafoLista* g = nullptr;
    GrafoMatriz* m = nullptr;
    if (!cargar(g, m, rEst, rCon)) return 1;
    std::printf("Planificador de rutas de Lima\n");
    std::printf("Red cargada: %d estaciones, %d conexiones.\n", lista_numVertices(g), lista_numAristas(g));

    char linea[64];
    while (true) {
        std::printf("\n=== MENU ===\n"
                    " 1. Ruta de menor tiempo\n"
                    " 2. Ruta con menos transbordos\n"
                    " 3. Zonas inaccesibles (conectividad)\n"
                    " 4. Costo minimo de expansion (Prim y Kruskal)\n"
                    " 5. Cerrar una conexion\n"
                    " 6. Abrir (agregar) una conexion\n"
                    " 7. Recargar la red original\n"
                    " 8. Ver todas las estaciones\n"
                    " 9. Hay camino entre dos estaciones? (Warshall)\n"
                    " 0. Salir\n");
        if (!leerLinea("Opcion: ", linea, sizeof linea)) break;
        if (linea[0] == '\0') continue;
        char* fin;
        long op = std::strtol(linea, &fin, 10);
        if (*fin != '\0') { std::printf("Opcion no valida.\n"); continue; }

        if      (op == 1) opcionRuta(g, m, false);
        else if (op == 2) opcionRuta(g, m, true);
        else if (op == 3) opcionZonas(g);
        else if (op == 4) opcionMST(g);
        else if (op == 5) opcionCerrar(g, m);
        else if (op == 6) opcionAbrir(g, m);
        else if (op == 7) {
            GrafoLista* g2 = nullptr; GrafoMatriz* m2 = nullptr;
            if (cargar(g2, m2, rEst, rCon)) {
                lista_destruir(g); matriz_destruir(m); g = g2; m = m2;
                std::printf("Red original recargada: %d estaciones, %d conexiones.\n",
                            lista_numVertices(g), lista_numAristas(g));
            }
        }
        else if (op == 8) opcionListar(g);
        else if (op == 9) opcionAlcanzabilidad(g, m);
        else if (op == 0) break;
        else std::printf("Opcion no valida.\n");
    }

    matriz_destruir(m);
    lista_destruir(g);
    std::printf("Hasta luego.\n");
    return 0;
}