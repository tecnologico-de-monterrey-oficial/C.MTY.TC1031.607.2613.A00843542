# Evidence 4 - Rutas por Europa 2026

**Nombre:** Regina Mugica  
**Matrícula:** A00843542  
**Materia:** TC1031 - Programación de estructuras de datos y algoritmos fundamentales  

## Descripción del proyecto

Este proyecto consiste en un sistema de rutas entre ciudades de Europa utilizando diferentes estructuras de datos y algoritmos vistos durante el curso.

El programa lee la información del archivo `EuropeCities2026.csv`, valida los datos y construye un grafo dirigido donde cada ciudad representa un vértice y cada conexión representa una arista.

Las rutas pueden tener información de tren, carro o ambos. A partir de esta información, el programa permite consultar las ciudades, visualizar la lista de adyacencia, realizar recorridos BFS y DFS y encontrar rutas utilizando el algoritmo de Dijkstra.

También se implementó una tabla hash propia para relacionar el nombre de cada ciudad con su posición dentro del grafo.

---

## Compilación y ejecución

Para compilar el programa desde la carpeta `Evidences/Evidence4`:

```bash
g++ -std=c++17 main.cpp -o main
```

Para ejecutarlo:

```bash
./main
```

El archivo `EuropeCities2026.csv` debe encontrarse en la misma carpeta.

---

## Lectura y validación del archivo

El programa procesa el archivo `EuropeCities2026.csv` antes de construir el grafo.

Durante las pruebas se obtuvieron los siguientes resultados:

- Filas leídas: 237
- Filas válidas: 230
- Filas descartadas: 7
- Ciudades cargadas: 85

Se descartan registros que no cumplen con las condiciones necesarias, por ejemplo:

- origen y destino iguales;
- número incorrecto de campos;
- origen o destino vacío;
- tiempos o distancias inválidas;
- conexiones repetidas;
- rutas sin información de tren ni carro.

El programa muestra el número de línea y la razón por la que se descartó cada registro.

---

## Normalización de ciudades

Para realizar las búsquedas se normalizan los nombres de las ciudades.

La normalización permite que las búsquedas no dependan de mayúsculas, minúsculas o algunos acentos. Por ejemplo:

- `Málaga` se compara como `malaga`.
- `Östersund` se compara como `ostersund`.

Sin embargo, para mostrar los resultados al usuario se conserva el nombre original de la ciudad.

---

## Tabla Hash

Se implementó una tabla hash con encadenamiento utilizando:

```text
vector<list<CiudadHash>>
```

La función principal utiliza un hash polinomial con base 31 mediante el método de Horner.

La tabla comienza con:

```text
m = 11
```

Cuando el factor de carga supera `0.75`, se realiza un rehash y el nuevo tamaño corresponde al primer número primo mayor o igual al doble del tamaño anterior.

Con las 85 ciudades del archivo se obtuvieron los siguientes resultados:

```text
m: 197
n: 85
Factor de carga: 0.431472
Casillas vacías: 127
Lista más larga: 3
Número de rehashes: 4
```

La tabla hash permite buscar rápidamente el índice correspondiente a una ciudad dentro del grafo.

---

## Experimento de Hash

También se compararon dos funciones hash utilizando las mismas 85 ciudades y la misma política de rehash.

Antes de realizar el experimento, mi predicción fue que el hash que utiliza únicamente el primer carácter tendría la lista más larga.

### Hash polinomial

```text
m: 197
alpha: 0.431472
Casillas vacías: 127
Lista más larga: 3
Promedio de comparaciones en búsqueda exitosa: 1.2
```

### Hash de primer carácter

```text
m: 197
alpha: 0.431472
Casillas vacías: 176
Lista más larga: 15
Promedio de comparaciones en búsqueda exitosa: 3.64706
```

Mi predicción fue correcta. El hash polinomial distribuye mejor las ciudades porque utiliza todos los caracteres del nombre. En cambio, el hash de primer carácter coloca muchas ciudades que empiezan con la misma letra dentro de una misma lista, aumentando las colisiones y las comparaciones necesarias.

---

## Grafo dirigido

Las ciudades se almacenan mediante una lista de adyacencia.

Cada conexión puede contener:

- destino;
- existencia de tren;
- distancia en tren;
- tiempo en tren;
- existencia de carro;
- distancia en carro;
- tiempo en carro.

El grafo es **dirigido**, por lo que una conexión de una ciudad A hacia una ciudad B no significa necesariamente que exista la conexión de B hacia A.

Esto se puede observar al comparar rutas como:

```text
Barcelona -> Sevilla
Sevilla -> Barcelona
```

Los resultados pueden ser diferentes dependiendo de la dirección de las conexiones disponibles.

---

## Opción 1 - Ciudades en orden alfabético

Esta opción muestra las 85 ciudades en orden alfabético.

Antes de realizar el ordenamiento, el programa pide hacer una predicción sobre la posición de ciudades como Málaga y Östersund.

Para ordenar se implementó **Merge Sort** sin utilizar `std::sort`.

Durante las pruebas se obtuvieron:

```text
Número de ciudades: 85
Número de comparaciones: 432
```

El resultado también se guarda en:

```text
output602-1.out
```

con una ciudad por línea.

---

## Opción 2 - Lista de adyacencia

Esta opción muestra cada ciudad y todas sus conexiones disponibles.

Tanto las ciudades como sus vecinos aparecen ordenados alfabéticamente.

Para cada conexión se muestran los datos disponibles de tren y carro, incluyendo distancia y tiempo.

Los tiempos se muestran en formato:

```text
h:mm
```

El resultado se genera también en:

```text
output602-2.out
```

Además, el programa muestra las estadísticas de la tabla hash.

---

## Opción 3 - BFS y DFS

El programa permite ingresar una ciudad de inicio y realiza dos recorridos sobre el grafo.

### BFS

BFS utiliza una cola y visita el grafo por niveles.

El programa muestra cada ciudad junto con su nivel desde la ciudad inicial.

El resultado se guarda en:

```text
output602-3.out
```

### DFS

DFS realiza un recorrido en profundidad y muestra el orden en que se visitan las ciudades.

El resultado se guarda en:

```text
output602-4.out
```

Al final de ambos archivos también se indican las ciudades que no fueron alcanzables desde la ciudad inicial.

---

## Opción 4 - Dijkstra

Para encontrar las mejores rutas entre dos ciudades se implementó el algoritmo de Dijkstra utilizando un min-heap propio.

El programa realiza cuatro cálculos:

1. Tren - menor distancia.
2. Tren - menor tiempo.
3. Carro - menor distancia.
4. Carro - menor tiempo.

Para cada resultado se muestra:

- ruta completa;
- distancia total en kilómetros;
- tiempo total en formato `h:mm`;
- número de tramos;
- pushes;
- pops;
- pops descartados;
- relajaciones.

Antes de calcular las rutas, el programa pide hacer una predicción sobre si la ruta más corta y la más rápida serán iguales y sobre cuál medio de transporte será más rápido.

La implementación utiliza **lazy deletion**. Esto significa que cuando aparece en el heap una entrada que ya no representa la mejor distancia conocida hacia un vértice, se descarta al extraerla en lugar de modificar elementos que ya estaban dentro del heap.

---

## Pruebas de rutas

Se realizaron diferentes pruebas para comprobar el funcionamiento del algoritmo.

### Lisboa -> Helsinki

En tren, la ruta de menor distancia y la ruta de menor tiempo fueron diferentes.

La ruta de menor distancia tuvo:

```text
4691 km
63:50
15 tramos
```

Mientras que la ruta de menor tiempo tuvo:

```text
5642 km
46:51
14 tramos
```

Esto demuestra que la ruta con menor distancia no necesariamente es la ruta con menor tiempo.

### Barcelona -> Sevilla

En tren:

```text
Menor distancia:
550 km
5:40

Menor tiempo:
1099 km
5:20
```

Nuevamente se observa que la ruta más corta y la más rápida pueden ser diferentes.

### Sevilla -> Barcelona

También se probó la dirección contraria para comprobar el comportamiento del grafo dirigido.

En tren:

```text
Menor distancia:
550 km
5:40

Menor tiempo:
1099 km
5:05
```

Los resultados cambian respecto a Barcelona -> Sevilla, lo que ayuda a comprobar que las conexiones se están tratando como dirigidas.

### Madrid -> Dubrovnik

La prueba permitió comprobar un caso donde un modo de transporte no tiene conexión disponible.

No existe una ruta completa en tren, mientras que sí fue posible encontrar una ruta en carro.

### Madrid -> Reykjavik

No se encontró una ruta válida, lo que permite comprobar que el programa también maneja correctamente los casos donde el destino no es alcanzable.

---

## Archivos principales

```text
main.cpp
Graph.h
HashCiudades.h
Reader.h
Ruta.h
Edge.h
MinHeap.h
NodoDijkstra.h
Sort.h
Utils.h
EuropeCities2026.csv
```

También se incluyen archivos `.cpp` utilizados para probar individualmente las estructuras y algoritmos implementados.

---

## Archivos de salida

El programa genera:

```text
output602-1.out
output602-2.out
output602-3.out
output602-4.out
```

Estos archivos contienen los resultados solicitados para el ordenamiento, lista de adyacencia y recorridos del grafo.

---

## Estructuras y algoritmos implementados

Durante el proyecto se utilizaron e implementaron:

- tabla hash con encadenamiento;
- función hash polinomial;
- rehash;
- grafo dirigido;
- lista de adyacencia;
- Merge Sort;
- BFS;
- DFS;
- min-heap;
- Dijkstra;
- lazy deletion.

No se utilizaron estructuras o algoritmos prohibidos como `map`, `unordered_map`, `set`, `priority_queue` o `std::sort`.

---

## Video de demostración

**Liga del video:**  
[Pegar aquí la liga del video]

En el video se muestra la ejecución del programa y se explican principalmente:

- tabla hash y proceso de rehash;
- funcionamiento de Dijkstra;
- relajación de aristas;
- lazy deletion;
- diferencia entre rutas dirigidas;
- casos de Dubrovnik y Reykjavik.

---

## Evidencia de desarrollo

El proyecto se desarrolló mediante diferentes commits realizados durante varios días.

Entre los commits realizados se encuentran:

```text
2026-11-30
2026-12-03
2026-12-06
```

Esto muestra el avance progresivo de la evidencia y el desarrollo de las diferentes estructuras y funcionalidades.