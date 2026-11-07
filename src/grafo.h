// grafo.h -- TAD Grafo ponderado no dirigido.
// Modelo: vertice = (estacion, linea). Aristas de viaje (misma linea) o transbordo.

#ifndef GRAFO_H
#define GRAFO_H

const int MAX_NOMBRE = 64;
const int SIN_ARISTA = 0;
const int PENALIDAD_TRANSBORDO = 1000; // costo = 1000*esTransbordo + minutos

struct Vertice {
    char nombre[MAX_NOMBRE];
    char linea[MAX_NOMBRE];
};

struct Arista {
    int     destino;
    int     peso;                      // minutos, > 0
    bool    esTransbordo;
    Arista* sig;
};

// Representacion mediante listas de adyacencia.
struct GrafoLista {
    Vertice* vertices;
    Arista** cabezas;                  // cabezas[u] = primera arista de u
    int      n, m, capacidad;
};

GrafoLista* lista_crear(int capacidad);
void lista_destruir(GrafoLista* g);

// Devuelve el id del nuevo vertice, o -1 si no hay espacio.
int lista_agregarVertice(GrafoLista* g, const char* nombre, const char* linea);

// Pre: u != v, peso > 0, no existe (u,v). Inserta en ambos sentidos.
bool lista_agregarArista(GrafoLista* g, int u, int v, int peso, bool esTransbordo);

bool lista_eliminarArista(GrafoLista* g, int u, int v);
bool lista_existeArista(const GrafoLista* g, int u, int v);
int lista_pesoArista(const GrafoLista* g, int u, int v); // SIN_ARISTA si no existe
const Arista* lista_vecinos(const GrafoLista* g, int u);

int lista_buscarVertice(const GrafoLista* g, const char* nombre, const char* linea); // -1 si no existe
const Vertice& lista_vertice(const GrafoLista* g, int id);

int lista_numVertices(const GrafoLista* g);
int lista_numAristas(const GrafoLista* g);
int lista_capacidad(const GrafoLista* g);

// Representacion mediante matriz de adyacencia.
struct GrafoMatriz {
    Vertice* vertices;
    int*     pesos;                    // indexacion plana: pesos[u*capacidad+v]
    bool*    transbordo;
    int      n, m, capacidad;
};

GrafoMatriz* matriz_crear(int capacidad);
void matriz_destruir(GrafoMatriz* g);

// Pre: origen->n <= g->capacidad y g vacia.
bool matriz_copiarDesde(GrafoMatriz* g, const GrafoLista* origen);

int  matriz_agregarVertice(GrafoMatriz* g, const char* nombre, const char* linea);
bool matriz_agregarArista(GrafoMatriz* g, int u, int v, int peso, bool esTransbordo);
bool matriz_eliminarArista(GrafoMatriz* g, int u, int v);
bool matriz_existeArista(const GrafoMatriz* g, int u, int v);
int  matriz_pesoArista(const GrafoMatriz* g, int u, int v);
bool matriz_esTransbordo(const GrafoMatriz* g, int u, int v);
int  matriz_buscarVertice(const GrafoMatriz* g, const char* nombre, const char* linea);
const Vertice& matriz_vertice(const GrafoMatriz* g, int id);
int  matriz_numVertices(const GrafoMatriz* g);
int  matriz_numAristas(const GrafoMatriz* g);
int  matriz_capacidad(const GrafoMatriz* g);

// CSV con encabezado: estaciones (id,nombre,linea) y conexiones (origen,destino,minutos,transbordo).
// Si falla devuelve false y escribe el detalle en 'mensaje'.
bool cargarRed(const char* rutaEstaciones, const char* rutaConexiones,
               GrafoLista* g, char* mensaje, int tamMensaje);

#endif // GRAFO_H