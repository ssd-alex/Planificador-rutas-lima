# Planificador de rutas de Lima

Planificador de rutas del transporte público de Lima, modelado con grafos y escrito en C++11.
Calcula la ruta de menor tiempo, la ruta con menos transbordos, las estaciones inaccesibles, el costo
mínimo de expansión (Prim y Kruskal) y si existe camino entre dos estaciones (Warshall).

Proyecto 10 del curso Algoritmos y Estructuras de Datos, Universidad Nacional Mayor de San Marcos,
Facultad de Ingeniería de Sistemas e Informática (grupo 2, docente Luis Angel Guerra Grados).

## Qué hace

La red (versión 2) tiene **80 estaciones y 84 conexiones** repartidas en cuatro ejes:

| Eje | Estaciones |
|---|---|
| Metropolitano | 42 |
| Línea 1 | 26 |
| Corredor Azul (Arequipa y Angamos) | 8 |
| Corredor Rojo (Javier Prado) | 4 |

Tiene 8 transbordos y 5 ciclos, así que no es un árbol: cerrar una conexión no siempre desconecta la red.

**Modelo.** Grafo ponderado y no dirigido con un vértice por cada par (estación, línea). Una conexión de viaje
une estaciones consecutivas de una misma línea, con el tiempo en minutos. Una conexión de transbordo une la
misma estación física en dos líneas distintas y lleva la marca `transbordo = 1`.

**Criterios de ruta.** Los dos usan el mismo Dijkstra con distinto costo por arista:

- Menor tiempo: `costo = minutos`.
- Menos transbordos: `costo = 1000 × transbordo + minutos` (constante `PENALIDAD_TRANSBORDO` en `src/grafo.h`).

Con el segundo criterio el tiempo solo desempata. Esto vale mientras todo camino simple cueste menos de
1000 minutos; en esta red los pesos suman 189.

**Reglas del proyecto.** Sin clases y sin contenedores de la biblioteca estándar (`std::vector`, `std::queue`,
`std::priority_queue`, etc.) en las estructuras centrales. Todo se implementó con punteros y arreglos propios.

## Estructura del repositorio

```
.
├── src/
│   ├── grafo.h                  contrato (TAD) del grafo: lista y matriz
│   ├── grafo_lista.cpp          grafo con listas de adyacencia enlazadas
│   ├── grafo_matriz.cpp         grafo con matriz de adyacencia (arreglo plano)
│   ├── cargador.cpp             lector de los CSV
│   ├── estructuras_auxiliares.* pila, cola, montículo mínimo y unión-búsqueda
│   ├── algoritmos.*             DFS (conectividad) y Dijkstra con montículo y con matriz
│   ├── algoritmos_mst.*         Prim y Kruskal
│   ├── warshall.*               Warshall y matriz de caminos
│   └── main.cpp                 menú principal
├── tests/                       pruebas (grafo, estructuras, Warshall)
├── bench/bench.cpp              banco de mediciones con grafos de 50 a 800 vértices
├── datos/
│   ├── estaciones.csv
│   ├── conexiones.csv
│   └── fuentes.md               fuentes y supuestos de los datos
├── resultados/mediciones.csv    lo genera el banco
└── Makefile
```

## Cómo compilar y ejecutar

Se necesita `g++` con soporte de C++11. En Windows se usó MSYS2 (UCRT64).
**Todos los comandos se ejecutan desde la raíz del repositorio**, porque los CSV se leen con rutas relativas (`datos/`).

### Windows (PowerShell)

```powershell
$env:Path += ";C:\msys64\ucrt64\bin"      # solo si g++ no está en el PATH
g++ -std=c++11 -Wall -Wextra -g src/*.cpp -o rutas.exe
.\rutas.exe
```

### Linux o macOS

```bash
g++ -std=c++11 -Wall -Wextra -g src/*.cpp -o rutas.exe
./rutas.exe
```

### Con make

```bash
make          # compila rutas.exe
make test     # compila y ejecuta las pruebas
make bench    # compila y ejecuta el banco de mediciones
make clean    # borra lo compilado
```

Si `make` no existe en tu PC, usa los comandos `g++` de arriba.

Para usar otros archivos de datos, pasa las dos rutas (estaciones primero):

```
.\rutas.exe datos/estaciones.csv datos/conexiones.csv
```

## Menú

```
 1. Ruta de menor tiempo
 2. Ruta con menos transbordos
 3. Zonas inaccesibles (conectividad)
 4. Costo mínimo de expansión (Prim y Kruskal)
 5. Cerrar una conexión
 6. Abrir (agregar) una conexión
 7. Recargar la red original
 8. Ver todas las estaciones
 9. ¿Hay camino entre dos estaciones? (Warshall)
 0. Salir
```

| Opción | Qué hace |
|---|---|
| 1 | Pide origen y destino. Muestra el menor tiempo y lo verifica con la versión de Dijkstra con matriz. |
| 2 | Igual, pero minimiza primero los transbordos y desempata por tiempo. |
| 3 | Dice si la red es conexa. Si no, lista las estaciones que no se alcanzan desde Matellini. |
| 4 | Calcula el costo mínimo de expansión con Prim y con Kruskal; deben coincidir. |
| 5 | Cierra una conexión (simula un tramo fuera de servicio). |
| 6 | Agrega una conexión pidiendo los minutos y si es transbordo. |
| 7 | Vuelve a cargar los CSV originales y descarta los cambios. |
| 8 | Lista las estaciones con su número, línea y cantidad de conexiones. |
| 9 | Dice si hay camino entre dos estaciones y cuántos pares ordenados de estaciones no tienen camino. |

**Cómo escribir una estación.** Sin tildes, en mayúsculas o minúsculas, y basta una parte del nombre
(por ejemplo `bayovar` o `villa el`). Si hay varias coincidencias, el programa las lista con un número entre
corchetes y se escribe ese número. Una línea vacía cancela.

### Ejemplos con la red incluida

| Consulta | Resultado |
|---|---|
| Opción 1, Matellini → Bayovar | 70 min, con 2 transbordos (por Angamos) |
| Opción 2, Matellini → Bayovar | 1 transbordo y 74 min (por Central–Grau) |
| Opción 4 | Prim = Kruskal = 166 min |
| Cerrar Central–Grau, luego opción 1, Central → Grau | 20 min con 2 transbordos; la red sigue conexa |
| Cerrar Parque Industrial–Villa El Salvador, luego opciones 3 y 9 | Villa El Salvador queda aislada; Warshall da 158 pares sin camino |

## Formato de los CSV

Los dos archivos llevan una fila de encabezado. Los nombres van sin tildes para evitar problemas de
codificación en la consola.

**`datos/estaciones.csv`**: `id,nombre,linea`

```
id,nombre,linea
0,Matellini,Metropolitano
1,Rosario de Villa,Metropolitano
```

- Los `id` son consecutivos desde 0 (si no, la carga falla).
- Las líneas son `Metropolitano`, `Linea 1`, `Corredor Azul` y `Corredor Rojo`.

**`datos/conexiones.csv`**: `origen,destino,minutos,transbordo`

```
origen,destino,minutos,transbordo
0,1,1,0
19,57,6,1
```

- `origen` y `destino` son ids de `estaciones.csv`.
- `minutos` es un entero mayor que 0.
- `transbordo` es `1` si la conexión es un cambio de línea y `0` si es un tramo de viaje.
- Cada fila define una conexión en ambos sentidos. No se aceptan lazos ni conexiones repetidas.

Si un archivo tiene un error, el programa lo informa con el número de línea y no inicia.
La capacidad del menú es de 200 estaciones.

## Pruebas

Se ejecutan desde la raíz del repositorio. Con `make test` se compilan y corren juntas. A mano, en PowerShell:

```powershell
g++ -std=c++11 -Wall -Wextra -g tests/test_grafo.cpp src/grafo_lista.cpp src/grafo_matriz.cpp src/cargador.cpp -o test_grafo.exe
.\test_grafo.exe        # termina con: TODAS LAS PRUEBAS PASARON

g++ -std=c++11 -Wall -Wextra -g tests/test_estructuras.cpp src/estructuras_auxiliares.cpp -o test_estructuras.exe
.\test_estructuras.exe  # termina con: Todos los tests pasaron exitosamente.

g++ -std=c++11 -Wall -Wextra -g tests/test_warshall.cpp src/grafo_lista.cpp src/grafo_matriz.cpp src/cargador.cpp src/warshall.cpp src/algoritmos.cpp src/estructuras_auxiliares.cpp -o test_warshall.exe
.\test_warshall.exe     # termina con: Warshall: TODAS LAS PRUEBAS PASARON
```

| Prueba | Qué comprueba |
|---|---|
| `test_grafo` | Casos de borde (grafo lleno, lazo, arista repetida, peso 0, vértice inexistente), la red real con 80 estaciones y 84 conexiones, y que lista y matriz coincidan en todos los pares. |
| `test_estructuras` | Pila, cola, montículo mínimo y unión-búsqueda. |
| `test_warshall` | Grafos pequeños con varias componentes, grafo de un vértice, y la red real contra DFS, incluida la estación aislada. |


## Banco de mediciones

Genera grafos conexos y con ciclos de 50, 100, 200, 400 y 800 vértices con semilla fija (2026), así que los
grafos son los mismos en cualquier PC. Mide Dijkstra con montículo y con matriz (promedio de 100 consultas),
DFS, Prim, Kruskal y Warshall.

```powershell
g++ -std=c++11 -O2 -Wall -Wextra bench/bench.cpp src/grafo_lista.cpp src/grafo_matriz.cpp src/cargador.cpp src/warshall.cpp src/algoritmos.cpp src/algoritmos_mst.cpp src/estructuras_auxiliares.cpp -o bench.exe
.\bench.exe
```

Escribe la tabla en pantalla y la guarda en `resultados/mediciones.csv` con las columnas
`V,E,dijkstra_monticulo_ms,dijkstra_matriz_ms,bfs_dfs_ms,prim_ms,kruskal_ms,mst_prim,mst_kruskal,warshall_ms`.
Los tiempos dependen de la computadora; lo que se compara es cómo crecen al duplicar V. Prim y Kruskal
deben dar el mismo costo en cada tamaño.

## Fuentes y supuestos de los datos

Detalle completo en [`datos/fuentes.md`](datos/fuentes.md).

**Fuentes.** Metropolitano: La República (27 dic. 2023) y metrolima.info (ramal del centro). Línea 1:
OpenStreetMap Wiki, "Metro de Lima". Tiempo del troncal completo (referencia): Peru Gestiona.

**Supuestos propios** (no son datos oficiales):

1. Los tiempos entre estaciones son **estimados**, de 1 a 3 minutos, generados con semilla fija 2026. No hay tiempos oficiales por tramo.
2. Los **minutos de transbordo son supuestos** por cercanía a pie, y no están verificados.
3. Los corredores Azul y Rojo usan paraderos **representativos** en cruces reales de avenidas, no una lista oficial de la ATU. La figura de la red es esquemática y no está a escala.
4. El ramal del centro (Colmena, Jirón de la Unión, Tacna, Ramón Castilla) se modela como rama del troncal.
5. Quedan fuera la ampliación norte del Metropolitano y la Línea 2.

## Integrantes

- Jhonatan Jesus Gomez Huallanca
- Jhordan Alexis Pasion Paucar
- Alex Ramos Rojas
- Cristofer Jhans Gamboa Quispe

Módulos: grafo y datos; estructuras auxiliares y árbol de expansión; algoritmos de ruta; integración, pruebas e informe.
