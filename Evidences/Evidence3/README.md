# Evidencia 3 - Estructuras de Datos Jerárquicas

**Nombre:** Regina Mugica  
**Matrícula:** A00843542  
**Materia:** TC1031 - Estructuras de Datos  
**Evidencia:** Evidencia 3

## Descripción

En esta evidencia se trabajó con estructuras de datos jerárquicas para analizar un archivo de registros de seguridad.

El programa lee los registros del archivo JSON, valida la información y guarda únicamente los registros válidos. Para el ordenamiento se implementaron MinHeap y MaxHeap utilizando una misma clase Heap con comparadores. También se implementó un BST para almacenar las IPs y contar cuántas veces aparece cada una.

El programa permite:

1. Ordenar los registros de forma descendente utilizando MaxHeap.
2. Ordenar los registros de forma ascendente utilizando MinHeap.
3. Obtener las 10 IPs con mayor número de accesos.
4. Buscar una IP dentro del BST y conocer su número de apariciones.
5. Salir del programa.

## Estructura de archivos

```text
Evidence3/
│
├── include/
│   ├── Heap.h
│   ├── BSTIP.h
│   ├── Registro.h
│   └── LogReader.h
│
├── src/
│   ├── main.cpp
│   ├── Heap-test.cpp
│   └── Reader-test.cpp
│
├── out/
│   ├── output608-1.out
│   └── output608-2.out
│
├── log607-3.json
└── README.md
```

## Compilación

Para compilar el programa principal desde la carpeta `Evidence3`:

```bash
g++ -std=c++17 src/main.cpp -o Evidence3
```

Para ejecutarlo:

```bash
./Evidence3
```

Para compilar y ejecutar las pruebas del Heap:

```bash
g++ -std=c++17 src/Heap-test.cpp -o Heap-test
./Heap-test
```

Para compilar y ejecutar las pruebas de lectura:

```bash
g++ -std=c++17 src/Reader-test.cpp -o Reader-test
./Reader-test
```

## Resultados de lectura

Al procesar el archivo se obtuvieron los siguientes resultados:

- Total de registros leídos: 7309
- Registros válidos: 7301
- Registros inválidos: 8
- IPs diferentes almacenadas en el BST: 1881
- Altura del BST: 24

Los registros inválidos son reportados indicando su posición y la razón del error, por ejemplo fecha inválida, mes inválido, hora inválida, IP inválida, campo faltante o mensaje vacío.

## Ordenamiento

Los registros se comparan primero utilizando el valor numérico de la IP. En caso de tener la misma IP, se utiliza la fecha, después la hora y finalmente el mensaje.

Para el orden descendente se utiliza un MaxHeap y se genera:

`out/output608-1.out`

Para el orden ascendente se utiliza un MinHeap y se genera:

`out/output608-2.out`

Cada archivo contiene los 7301 registros válidos.

## BST y Top 10

El BST utiliza como llave el valor numérico de cada IP. Cuando una IP ya existe en el árbol no se crea un nodo nuevo, sino que se incrementa su contador.

Para obtener el Top 10 se recorren las IPs almacenadas en el BST y se insertan junto con su contador en un MaxHeap. Después se extraen las IPs con mayor cantidad de accesos.

La IP con más apariciones en los datos fue `192.168.4.17`, con 57 accesos.

## Uso de inteligencia artificial

Se utilizó inteligencia artificial como apoyo durante el desarrollo de la evidencia para revisar el cumplimiento de los requisitos, encontrar posibles casos de borde, mejorar las validaciones y apoyar en la creación de pruebas.

Una de las revisiones realizadas fue la validación de las direcciones IP. Se detectó que no era suficiente comprobar solamente que existieran cuatro valores numéricos, por lo que se reforzó la validación para comprobar correctamente el formato de la IP.

También se utilizó como apoyo para revisar las pruebas del Heap. A partir de esta revisión se agregaron casos como Heap vacío, un solo elemento, valores repetidos, datos ordenados y datos en orden inverso.

Las sugerencias se probaron antes de incorporarlas al programa para verificar que no cambiaran los resultados correctos que ya se obtenían.

## Video

Liga del video de demostración:


https://drive.google.com/file/d/1VCR4Li9ibcQispgsavHVO3Yon2NecxeA/view?usp=sharing 