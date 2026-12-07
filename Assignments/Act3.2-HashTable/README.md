# Actividad 3.2 - Hash Tables

**Regina Mugica - A00843542**

## Compilar y ejecutar

```bash
g++ -std=c++17 main.cpp -o hash
./hash
```

El programa lee `Students.csv` y genera:
- `encadenamiento.out`
- `sondeo.out`
- `comparacion_hash.out`

## Predicciones

### Paso 1
Antes de ejecutar pensé que el sondeo lineal tendría peor promedio de búsqueda cuando la tabla estuviera casi llena, porque las colisiones pueden formar bloques largos y obligar a revisar varias casillas.

### Paso 3
Predije que sin lápidas fallarían varias búsquedas de alumnos que sí siguen inscritos. Al dejar una casilla VACÍA después de una baja, la búsqueda puede detenerse antes de llegar a un alumno que fue desplazado por una colisión.

### Polinomial base 31
Pensé que usar todos los caracteres iba a distribuir mejor las matrículas. Sin embargo, con m=31 pasó lo contrario: la base de la función también es 31 y la distribución se vuelve muy mala.

## Comparación de funciones hash

| Función | m | Vacías | Lista más larga | Bloque más largo |
|---|---:|---:|---:|---:|
| número mod m | 31 | 14 | 4 | 26 |
| número mod m | 67 | 42 | 2 | 4 |
| polinomial base 31 | 31 | 21 | 7 | 28 |
| polinomial base 31 | 67 | 42 | 2 | 6 |
| mi función: polinomial base 27 | 31 | 10 | 3 | 15 |
| mi función: polinomial base 27 | 67 | 49 | 5 | 8 |

Mi función usa una polinomial base 27. La elegí porque sigue tomando en cuenta todos los caracteres de la matrícula, pero no usa la misma base que el tamaño inicial m=31. Con m=31 tuvo una lista máxima de 3 y un bloque máximo de 15, mientras que número mod m tuvo lista máxima de 4 y bloque máximo de 26.

## Preguntas

### 1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?

En sondeo lineal, una casilla VACÍA significa que la búsqueda puede terminar. Si al eliminar un alumno dejamos esa casilla VACÍA, podemos cortar la búsqueda antes de llegar a otra matrícula que había sido desplazada por una colisión. Con lápidas esto no pasa porque BORRADA indica que hay que seguir buscando. En encadenamiento tampoco pasa porque cada casilla tiene una lista y eliminar un nodo no rompe el acceso a los demás.

### 2. En el paso 3, buscar A01287161 cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas?

A01287161 ya fue eliminada, pero su posición quedó como BORRADA. La búsqueda no puede detenerse ahí y tiene que seguir hasta encontrar una casilla VACÍA. En mi ejecución costó 21 sondeos. Si hubiera cientos de bajas, se acumularían muchas lápidas y las búsquedas podrían hacerse cada vez más largas. Un rehash ayuda porque elimina esas lápidas.

### 3. ¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?

A00846007 ya seguía en la tabla. Si al insertar se usara inmediatamente la primera lápida encontrada, se podría insertar otra copia antes de llegar a su posición real. Por eso hay que recordar la primera lápida, pero continuar hasta una casilla VACÍA o hasta encontrar la matrícula.

### 4. Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?

El sondeo lineal se degrada más cuando α está cerca de 0.90 porque quedan pocas casillas vacías y se forman bloques largos. Al inicio, con m=31, el bloque más largo fue 26. Con m=67 el factor de carga baja aproximadamente a 0.42 y el bloque máximo después del rehash fue 4, así que las búsquedas requieren menos sondeos. En encadenamiento las colisiones también afectan, pero se quedan dentro de listas y no forman estos bloques.

### 5. ¿Qué hace buena o mala a una función hash para matrículas? Usa los datos de tu tabla.

Una buena función hash distribuye las matrículas entre muchas casillas y evita listas o bloques demasiado largos. Con m=31, número mod m dejó 14 casillas vacías, lista máxima 4 y bloque máximo 26. La polinomial base 31 fue peor: dejó 21 vacías, lista máxima 7 y bloque máximo 28. Mi función base 27 distribuyó mejor para ese tamaño: dejó 10 vacías, lista máxima 3 y bloque máximo 15. Esto muestra que no basta con usar una fórmula más complicada; también importa cómo se combina con el tamaño de la tabla.
