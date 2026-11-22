// cargador.cpp -- Lectura de estaciones.csv y conexiones.csv hacia un GrafoLista.
#include "grafo.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

static void error(char* msg, int tam, const char* texto, int linea) {
    if (msg && tam > 0) std::snprintf(msg, tam, "%s (linea %d)", texto, linea);
}

// Quita \r y \n del final.
static void recortar(char* s) {
    int n = (int)std::strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) s[--n] = '\0';
}

bool cargarRed(const char* rutaEstaciones, const char* rutaConexiones,
               GrafoLista* g, char* mensaje, int tamMensaje) {
    char linea[256];
    int nLinea = 0;

    // ---- estaciones: id,nombre,linea
    FILE* f = std::fopen(rutaEstaciones, "r");
    if (!f) { error(mensaje, tamMensaje, "no se pudo abrir estaciones.csv", 0); return false; }
    nLinea = 1; if (!std::fgets(linea, sizeof linea, f)) linea[0] = '\0';   // encabezado
    while (std::fgets(linea, sizeof linea, f)) {
        nLinea++;
        recortar(linea);
        if (linea[0] == '\0') continue;
        char* c1 = std::strchr(linea, ',');
        char* c2 = c1 ? std::strchr(c1 + 1, ',') : nullptr;
        if (!c1 || !c2) { error(mensaje, tamMensaje, "formato de estacion invalido", nLinea); std::fclose(f); return false; }
        *c1 = '\0'; *c2 = '\0';
        int id = std::atoi(linea);
        if (id != lista_numVertices(g)) { error(mensaje, tamMensaje, "los ids deben ser consecutivos desde 0", nLinea); std::fclose(f); return false; }
        if (lista_agregarVertice(g, c1 + 1, c2 + 1) < 0) { error(mensaje, tamMensaje, "capacidad del grafo insuficiente", nLinea); std::fclose(f); return false; }
    }
    std::fclose(f);

    // ---- conexiones: origen,destino,minutos,transbordo
    f = std::fopen(rutaConexiones, "r");
    if (!f) { error(mensaje, tamMensaje, "no se pudo abrir conexiones.csv", 0); return false; }
    nLinea = 1; if (!std::fgets(linea, sizeof linea, f)) linea[0] = '\0';
    while (std::fgets(linea, sizeof linea, f)) {
        nLinea++;
        recortar(linea);
        if (linea[0] == '\0') continue;
        int u, v, min, t;
        if (std::sscanf(linea, "%d,%d,%d,%d", &u, &v, &min, &t) != 4) {
            error(mensaje, tamMensaje, "formato de conexion invalido", nLinea); std::fclose(f); return false;
        }
        if (!lista_agregarArista(g, u, v, min, t != 0)) {
            error(mensaje, tamMensaje, "conexion invalida o repetida", nLinea); std::fclose(f); return false;
        }
    }
    std::fclose(f);
    if (mensaje && tamMensaje > 0) mensaje[0] = '\0';
    return true;
}