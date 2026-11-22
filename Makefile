# Makefile -- Planificador de rutas de Lima
#   make        compila la aplicacion (rutas.exe)
#   make test   compila y ejecuta las pruebas del grafo y de las estructuras
#   make clean  borra lo compilado
# Ejecutar siempre desde la raiz del repositorio (los datos se leen de datos/).

CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g

APP_SRC  = $(wildcard src/*.cpp)
GRAFO_SRC = src/grafo_lista.cpp src/grafo_matriz.cpp src/cargador.cpp
HEADERS  = $(wildcard src/*.h)

all: rutas.exe

rutas.exe: $(APP_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(APP_SRC) -o rutas.exe

test_grafo.exe: tests/test_grafo.cpp $(GRAFO_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/test_grafo.cpp $(GRAFO_SRC) -o test_grafo.exe

test_estructuras.exe: tests/test_estructuras.cpp src/estructuras_auxiliares.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/test_estructuras.cpp src/estructuras_auxiliares.cpp -o test_estructuras.exe

test_warshall.exe: tests/test_warshall.cpp $(GRAFO_SRC) src/warshall.cpp src/algoritmos.cpp src/estructuras_auxiliares.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/test_warshall.cpp $(GRAFO_SRC) src/warshall.cpp src/algoritmos.cpp src/estructuras_auxiliares.cpp -o test_warshall.exe

test: test_grafo.exe test_estructuras.exe test_warshall.exe
	./test_grafo.exe
	./test_estructuras.exe
	./test_warshall.exe

bench.exe: bench/bench.cpp $(GRAFO_SRC) src/warshall.cpp src/algoritmos.cpp src/algoritmos_mst.cpp src/estructuras_auxiliares.cpp $(HEADERS)
	$(CXX) -std=c++11 -O2 -Wall -Wextra bench/bench.cpp $(GRAFO_SRC) src/warshall.cpp src/algoritmos.cpp src/algoritmos_mst.cpp src/estructuras_auxiliares.cpp -o bench.exe

bench: bench.exe
	./bench.exe

clean:
	rm -f rutas.exe test_grafo.exe test_estructuras.exe test_warshall.exe bench.exe *.o

.PHONY: all test clean