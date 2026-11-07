CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g
SRC      = src/grafo_lista.cpp src/grafo_matriz.cpp src/cargador.cpp

test_grafo: tests/test_grafo.cpp $(SRC) src/grafo.h
	$(CXX) $(CXXFLAGS) tests/test_grafo.cpp $(SRC) -o test_grafo

test: test_grafo
	./test_grafo

clean:
	rm -f test_grafo *.o