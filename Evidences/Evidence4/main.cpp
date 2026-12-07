#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>

#include "Reader.h"
#include "Graph.h"
#include "Sort.h"
#include "HashCiudades.h"

using namespace std;


// ======================================================
// CONVERTIR MINUTOS A h:mm
// ======================================================

string formatoTiempo(int minutos) {

    int horas = minutos / 60;
    int mins = minutos % 60;

    string resultado =
        to_string(horas) + ":";

    if (mins < 10) {
        resultado += "0";
    }

    resultado += to_string(mins);

    return resultado;
}


// ======================================================
// MOSTRAR RESULTADO DIJKSTRA
// ======================================================

void mostrarResultado(
    string titulo,
    ResultadoDijkstra resultado,
    string origen,
    string destino,
    string modo) {

    cout << endl;
    cout << "===== " << titulo << " =====" << endl;

    if (!resultado.existeRuta) {

        cout << "No hay ruta en "
             << modo
             << " de "
             << origen
             << " a "
             << destino
             << "."
             << endl;

        return;
    }

    cout << "Ruta: ";

    for (int i = 0;
         i < resultado.ruta.size();
         i++) {

        cout << resultado.ruta[i];

        if (i < resultado.ruta.size() - 1) {
            cout << " -> ";
        }
    }

    cout << endl;

    cout << "Distancia total: "
         << resultado.distanciaTotal
         << " km"
         << endl;

    cout << "Tiempo total: "
         << formatoTiempo(resultado.tiempoTotal)
         << endl;

    cout << "Numero de tramos: "
         << resultado.ruta.size() - 1
         << endl;

    cout << "Pushes: "
         << resultado.pushes
         << endl;

    cout << "Pops: "
         << resultado.pops
         << endl;

    cout << "Pops descartados: "
         << resultado.popsDescartados
         << endl;

    cout << "Relajaciones: "
         << resultado.relajaciones
         << endl;
}


// ======================================================
// MAIN
// ======================================================

int main() {

    Reader reader;

    reader.leerArchivo(
        "EuropeCities2026.csv"
    );

    vector<Ruta> rutas =
        reader.getRutas();

    Graph grafo;

    for (int i = 0;
         i < rutas.size();
         i++) {

        grafo.agregarRuta(
            rutas[i]
        );
    }

    cout << endl;

    cout << "Ciudades cargadas: "
         << grafo.getNumeroCiudades()
         << endl;


    // ======================================================
    // EXPERIMENTO HASH B.3
    // ======================================================

    cout << endl;
    cout << "===== EXPERIMENTO HASH B.3 =====" << endl;

    string prediccionHash;

    cout << "Antes del experimento, cual hash crees que tendra la lista mas larga? ";
    getline(cin, prediccionHash);

    vector<string> ciudadesExperimento =
        grafo.getCiudades();

    HashCiudades hashPolinomial;
    HashCiudades hashPrimerCaracter(11, true);

    for (int i = 0;
         i < ciudadesExperimento.size();
         i++) {

        string nombreNormalizado =
            normalizarNombre(
                ciudadesExperimento[i]
            );

        hashPolinomial.insertar(
            nombreNormalizado,
            i
        );

        hashPrimerCaracter.insertar(
            nombreNormalizado,
            i
        );
    }

    cout << endl;
    cout << "--- Hash polinomial ---" << endl;
    cout << "m: " << hashPolinomial.getTamano() << endl;
    cout << "alpha: " << hashPolinomial.getFactorCarga() << endl;
    cout << "Casillas vacias: " << hashPolinomial.getCasillasVacias() << endl;
    cout << "Lista mas larga: " << hashPolinomial.getListaMasLarga() << endl;
    cout << "Promedio comparaciones busqueda exitosa: "
         << hashPolinomial.promedioComparacionesExitosas()
         << endl;

    cout << endl;
    cout << "--- Hash primer caracter ---" << endl;
    cout << "m: " << hashPrimerCaracter.getTamano() << endl;
    cout << "alpha: " << hashPrimerCaracter.getFactorCarga() << endl;
    cout << "Casillas vacias: " << hashPrimerCaracter.getCasillasVacias() << endl;
    cout << "Lista mas larga: " << hashPrimerCaracter.getListaMasLarga() << endl;
    cout << "Promedio comparaciones busqueda exitosa: "
         << hashPrimerCaracter.promedioComparacionesExitosas()
         << endl;

    cout << endl;
    cout << "El hash polinomial distribuye mejor los nombres porque utiliza "
         << "todos los caracteres. El hash de primer caracter concentra las "
         << "ciudades que empiezan con la misma letra en una misma lista."
         << endl;


    int opcion = 0;


    while (opcion != 5) {

        cout << endl;

        cout
            << "======================================"
            << endl;

        cout
            << "       RUTAS POR EUROPA 2026"
            << endl;

        cout
            << "======================================"
            << endl;

        cout
            << "1. Ciudades en orden alfabetico"
            << endl;

        cout
            << "2. Lista de adyacencia"
            << endl;

        cout
            << "3. Recorridos BFS y DFS"
            << endl;

        cout
            << "4. Rutas entre dos ciudades"
            << endl;

        cout
            << "5. Salir"
            << endl;

        cout << endl;

        cout
            << "Selecciona una opcion: ";


        if (!(cin >> opcion)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout
                << "Entrada invalida. Escribe un numero del 1 al 5."
                << endl;

            continue;
        }

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );


        // ==================================================
        // OPCION 1
        // ==================================================

        if (opcion == 1) {

            string prediccionOrden;

cout << endl;
cout << "Antes de ordenar, haz una prediccion." << endl;
cout << "Donde crees que apareceran Malaga y Ostersund al ordenar? ";
getline(cin, prediccionOrden);

cout << "La comparacion se realizara con nombres normalizados, "
     << "sin distinguir mayusculas ni acentos." << endl;

            vector<string> ciudades =
                grafo.getCiudades();

            Sort sort;

            sort.ordenar(
                ciudades
            );

            cout << endl;

            cout
                << "===== CIUDADES EN ORDEN ALFABETICO ====="
                << endl;

            cout
                << "Algoritmo utilizado: Merge Sort"
                << endl;

            cout
                << "Numero de ciudades: "
                << ciudades.size()
                << endl;

            cout
                << "Numero de comparaciones: "
                << sort.getComparaciones()
                << endl;

            cout << endl;


            ofstream archivo(
                "output602-1.out"
            );


            for (int i = 0;
                 i < ciudades.size();
                 i++) {

                cout
                    << ciudades[i]
                    << endl;

                archivo
                    << ciudades[i]
                    << endl;
            }


            archivo.close();


            cout << endl;

            cout
                << "Archivo output602-1.out generado correctamente."
                << endl;
        }


        // ==================================================
        // OPCION 2
        // ==================================================

        else if (opcion == 2) {

            cout << endl;

            grafo.imprimir();

            cout << endl;

            grafo.mostrarEstadisticasHash();

            cout << endl;

            cout
                << "Consulta tambien el archivo output602-2.out."
                << endl;
        }


        // ==================================================
        // OPCION 3
        // ==================================================

        else if (opcion == 3) {

            string inicio;


            while (true) {

                cout << endl;

                cout
                    << "Ciudad de inicio: ";

                getline(
                    cin,
                    inicio
                );


                vector<int> niveles;

                vector<string> prueba =
                    grafo.obtenerBFS(
                        inicio,
                        niveles
                    );


                if (!prueba.empty()) {
                    break;
                }


                cout
                    << "La ciudad no existe. Intenta nuevamente."
                    << endl;
            }


            vector<int> niveles;

            vector<string> bfs =
                grafo.obtenerBFS(
                    inicio,
                    niveles
                );

            vector<string> dfs =
                grafo.obtenerDFS(
                    inicio
                );


            cout << endl;

            cout
                << "===== BFS ====="
                << endl;


            for (int i = 0;
                 i < bfs.size();
                 i++) {

                cout
                    << bfs[i]
                    << " - Nivel "
                    << niveles[i]
                    << endl;
            }


            cout << endl;

            cout
                << "===== DFS ====="
                << endl;


            for (int i = 0;
                 i < dfs.size();
                 i++) {

                cout
                    << i + 1
                    << ". "
                    << dfs[i]
                    << endl;
            }


            vector<string> noAlcanzables =
                grafo.obtenerNoAlcanzables(
                    bfs
                );


            ofstream archivoBFS(
                "output602-3.out"
            );


            for (int i = 0;
                 i < bfs.size();
                 i++) {

                archivoBFS
                    << bfs[i]
                    << " - Nivel "
                    << niveles[i]
                    << endl;
            }


            archivoBFS
                << "No alcanzables: ";


            if (noAlcanzables.empty()) {

                archivoBFS
                    << "-";
            }

            else {

                for (int i = 0;
                     i < noAlcanzables.size();
                     i++) {

                    archivoBFS
                        << noAlcanzables[i];

                    if (
                        i <
                        noAlcanzables.size() - 1
                    ) {

                        archivoBFS
                            << ", ";
                    }
                }
            }


            archivoBFS
                << endl;

            archivoBFS.close();


            noAlcanzables =
                grafo.obtenerNoAlcanzables(
                    dfs
                );


            ofstream archivoDFS(
                "output602-4.out"
            );


            for (int i = 0;
                 i < dfs.size();
                 i++) {

                archivoDFS
                    << dfs[i]
                    << endl;
            }


            archivoDFS
                << "No alcanzables: ";


            if (noAlcanzables.empty()) {

                archivoDFS
                    << "-";
            }

            else {

                for (int i = 0;
                     i < noAlcanzables.size();
                     i++) {

                    archivoDFS
                        << noAlcanzables[i];

                    if (
                        i <
                        noAlcanzables.size() - 1
                    ) {

                        archivoDFS
                            << ", ";
                    }
                }
            }


            archivoDFS
                << endl;

            archivoDFS.close();


            cout << endl;

            cout
                << "Archivos output602-3.out y output602-4.out generados."
                << endl;
        }


        // ==================================================
        // OPCION 4
        // ==================================================

        else if (opcion == 4) {

            string origen;
            string destino;


            while (true) {

                cout << endl;

                cout
                    << "Ciudad de origen: ";

                getline(
                    cin,
                    origen
                );


                vector<int> niveles;

                if (
                    !grafo.obtenerBFS(
                        origen,
                        niveles
                    ).empty()
                ) {

                    break;
                }


                cout
                    << "La ciudad de origen no existe."
                    << endl;
            }


            while (true) {

                cout
                    << "Ciudad de destino: ";

                getline(
                    cin,
                    destino
                );


                vector<int> niveles;


                if (
                    grafo.obtenerBFS(
                        destino,
                        niveles
                    ).empty()
                ) {

                    cout
                        << "La ciudad de destino no existe."
                        << endl;

                    continue;
                }


                if (
                    normalizarNombre(origen)
                    ==
                    normalizarNombre(destino)
                ) {

                    cout
                        << "Origen y destino no pueden ser la misma ciudad."
                        << endl;

                    continue;
                }


                break;
            }


            string prediccion1;
            string prediccion2;


            cout << endl;

            cout
                << "Antes de calcular, haz una prediccion."
                << endl;


            cout
                << "Crees que la ruta mas corta y la mas rapida seran iguales? ";

            getline(
                cin,
                prediccion1
            );


            cout
                << "Crees que tren o carro sera mas rapido? ";

            getline(
                cin,
                prediccion2
            );


            ResultadoDijkstra trenDistancia =
                grafo.dijkstra(
                    origen,
                    destino,
                    "tren",
                    "distancia"
                );


            ResultadoDijkstra trenTiempo =
                grafo.dijkstra(
                    origen,
                    destino,
                    "tren",
                    "tiempo"
                );


            ResultadoDijkstra carroDistancia =
                grafo.dijkstra(
                    origen,
                    destino,
                    "carro",
                    "distancia"
                );


            ResultadoDijkstra carroTiempo =
                grafo.dijkstra(
                    origen,
                    destino,
                    "carro",
                    "tiempo"
                );


            mostrarResultado(
                "TREN - MENOR DISTANCIA",
                trenDistancia,
                origen,
                destino,
                "tren"
            );


            mostrarResultado(
                "TREN - MENOR TIEMPO",
                trenTiempo,
                origen,
                destino,
                "tren"
            );


            mostrarResultado(
                "CARRO - MENOR DISTANCIA",
                carroDistancia,
                origen,
                destino,
                "carro"
            );


            mostrarResultado(
                "CARRO - MENOR TIEMPO",
                carroTiempo,
                origen,
                destino,
                "carro"
            );


            cout << endl;

            cout
                << "===== COMPARACION ====="
                << endl;


            if (
                trenDistancia.existeRuta &&
                trenTiempo.existeRuta
            ) {

                if (
                    trenDistancia.ruta !=
                    trenTiempo.ruta
                ) {

                    cout
                        << "En tren, la ruta mas corta y la mas rapida son diferentes."
                        << endl;
                }

                else {

                    cout
                        << "En tren, la ruta mas corta y la mas rapida son iguales."
                        << endl;
                }
            }


            if (
                carroDistancia.existeRuta &&
                carroTiempo.existeRuta
            ) {

                if (
                    carroDistancia.ruta !=
                    carroTiempo.ruta
                ) {

                    cout
                        << "En carro, la ruta mas corta y la mas rapida son diferentes."
                        << endl;
                }

                else {

                    cout
                        << "En carro, la ruta mas corta y la mas rapida son iguales."
                        << endl;
                }
            }
        }


        else if (opcion == 5) {

            cout << endl;

            cout
                << "Programa terminado."
                << endl;
        }


        else {

            cout
                << "Opcion invalida. Selecciona un numero del 1 al 5."
                << endl;
        }
    }


    return 0;
}
