#ifndef Graph_h
#define Graph_h

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <fstream>

#include "Edge.h"
#include "Ruta.h"
#include "Utils.h"
#include "Sort.h"
#include "MinHeap.h"
#include "NodoDijkstra.h"
#include "HashCiudades.h"

using namespace std;


// ======================================================
// RESULTADO DE DIJKSTRA
// ======================================================

struct ResultadoDijkstra {

    bool existeRuta;

    vector<string> ruta;

    int distanciaTotal;
    int tiempoTotal;

    int pushes;
    int pops;
    int popsDescartados;
    int relajaciones;

    ResultadoDijkstra() {

        existeRuta = false;

        distanciaTotal = 0;
        tiempoTotal = 0;

        pushes = 0;
        pops = 0;
        popsDescartados = 0;
        relajaciones = 0;
    }
};


// ======================================================
// GRAFO
// ======================================================

class Graph {

private:

    vector<string> ciudades;
    vector<vector<Edge>> adjList;

    HashCiudades tablaCiudades;


    // --------------------------------------------------
    // BUSCAR CIUDAD CON HASH TABLE
    // --------------------------------------------------

    int buscarCiudad(const string& ciudad) const {

        string buscada =
            normalizarNombre(ciudad);

        return tablaCiudades.buscar(
            buscada
        );
    }


    // --------------------------------------------------
    // DFS RECURSIVO
    // --------------------------------------------------

    void DFSRecursivo(
        int actual,
        vector<bool>& visitado,
        vector<string>& recorrido) const {

        visitado[actual] = true;

        recorrido.push_back(
            ciudades[actual]
        );

        vector<string> nombresVecinos;

        for (int i = 0;
             i < adjList[actual].size();
             i++) {

            Edge arista =
                adjList[actual][i];

            if (arista.existeTren ||
                arista.existeCarro) {

                nombresVecinos.push_back(
                    ciudades[arista.destino]
                );
            }
        }

        Sort sort;

        sort.ordenar(
            nombresVecinos
        );

        for (int i = 0;
             i < nombresVecinos.size();
             i++) {

            int vecino =
                buscarCiudad(
                    nombresVecinos[i]
                );

            if (vecino != -1 &&
                !visitado[vecino]) {

                DFSRecursivo(
                    vecino,
                    visitado,
                    recorrido
                );
            }
        }
    }


public:

    // ==================================================
    // CONSTRUCTOR
    // ==================================================

    Graph() {
    }


    // ==================================================
    // AGREGAR CIUDAD
    // ==================================================

    int agregarCiudad(
        const string& ciudad) {

        int indice =
            buscarCiudad(ciudad);

        if (indice != -1) {
            return indice;
        }

        ciudades.push_back(
            ciudad
        );

        adjList.push_back(
            vector<Edge>()
        );

        int nuevoIndice =
            ciudades.size() - 1;

        tablaCiudades.insertar(
            normalizarNombre(ciudad),
            nuevoIndice
        );

        return nuevoIndice;
    }


    // ==================================================
    // AGREGAR RUTA
    // ==================================================

    void agregarRuta(
        const Ruta& ruta) {

        int origen =
            agregarCiudad(
                ruta.ciudadOrigen
            );

        int destino =
            agregarCiudad(
                ruta.ciudadDestino
            );

        Edge nuevaArista(
            destino,

            ruta.tiempoTren,
            ruta.distanciaTren,

            ruta.tiempoCarro,
            ruta.distanciaCarro,

            ruta.existeTren,
            ruta.existeCarro
        );

        adjList[origen].push_back(
            nuevaArista
        );
    }


    // ==================================================
    // GETTERS
    // ==================================================

    int getNumeroCiudades() const {

        return ciudades.size();
    }


    vector<string> getCiudades() const {

        return ciudades;
    }


    vector<Edge> getAdyacencias(
        int indice) const {

        if (indice < 0 ||
            indice >= adjList.size()) {

            return vector<Edge>();
        }

        return adjList[indice];
    }


    // ==================================================
    // ESTADISTICAS HASH
    // ==================================================

    void mostrarEstadisticasHash() const {

        tablaCiudades.mostrarEstadisticas();
    }


    // ==================================================
    // IMPRIMIR LISTA DE ADYACENCIA
    // ==================================================

    void imprimir() const {

        cout << endl;
        cout
            << "===== LISTA DE ADYACENCIA ====="
            << endl;

        vector<string> ciudadesOrdenadas =
            ciudades;

        Sort sortCiudades;

        sortCiudades.ordenar(
            ciudadesOrdenadas
        );

        ofstream archivo(
            "output602-2.out"
        );


        for (int i = 0;
             i < ciudadesOrdenadas.size();
             i++) {

            string nombreOrigen =
                ciudadesOrdenadas[i];

            int indiceOrigen =
                buscarCiudad(
                    nombreOrigen
                );

            cout
                << nombreOrigen
                << " -> ";

            archivo
                << nombreOrigen
                << " -> ";


            vector<string> vecinos;


            for (int j = 0;
                 j < adjList[indiceOrigen].size();
                 j++) {

                Edge arista =
                    adjList[indiceOrigen][j];

                if (arista.existeTren ||
                    arista.existeCarro) {

                    vecinos.push_back(
                        ciudades[
                            arista.destino
                        ]
                    );
                }
            }


            Sort sortVecinos;

            sortVecinos.ordenar(
                vecinos
            );


            if (vecinos.empty()) {

                cout << "-";
                archivo << "-";
            }


            for (int j = 0;
                 j < vecinos.size();
                 j++) {

                string nombreDestino =
                    vecinos[j];

                int indiceDestino =
                    buscarCiudad(
                        nombreDestino
                    );

                bool encontrada = false;
                Edge arista;


                for (int k = 0;
                     k < adjList[indiceOrigen].size();
                     k++) {

                    if (
                        adjList[indiceOrigen][k].destino
                        ==
                        indiceDestino
                    ) {

                        arista =
                            adjList[indiceOrigen][k];

                        encontrada = true;

                        break;
                    }
                }


                if (!encontrada) {
                    continue;
                }


                cout << nombreDestino;
                archivo << nombreDestino;


                cout << " (tren ";
                archivo << " (tren ";


                if (arista.existeTren) {

                    int horas =
                        arista.tiempoTren / 60;

                    int minutos =
                        arista.tiempoTren % 60;


                    cout
                        << horas
                        << ":";

                    archivo
                        << horas
                        << ":";


                    if (minutos < 10) {

                        cout << "0";
                        archivo << "0";
                    }


                    cout
                        << minutos
                        << ", "
                        << arista.distanciaTren
                        << " km";

                    archivo
                        << minutos
                        << ", "
                        << arista.distanciaTren
                        << " km";
                }

                else {

                    cout << "-";
                    archivo << "-";
                }


                cout << " | carro ";
                archivo << " | carro ";


                if (arista.existeCarro) {

                    int horas =
                        arista.tiempoCarro / 60;

                    int minutos =
                        arista.tiempoCarro % 60;


                    cout
                        << horas
                        << ":";

                    archivo
                        << horas
                        << ":";


                    if (minutos < 10) {

                        cout << "0";
                        archivo << "0";
                    }


                    cout
                        << minutos
                        << ", "
                        << arista.distanciaCarro
                        << " km";

                    archivo
                        << minutos
                        << ", "
                        << arista.distanciaCarro
                        << " km";
                }

                else {

                    cout << "-";
                    archivo << "-";
                }


                cout << ")";
                archivo << ")";


                if (j <
                    vecinos.size() - 1) {

                    cout << ", ";
                    archivo << ", ";
                }
            }


            cout << endl;
            archivo << endl;
        }


        archivo.close();
    }


    // ==================================================
    // BFS
    // ==================================================

    vector<string> obtenerBFS(
        const string& ciudadInicio,
        vector<int>& niveles) const {

        vector<string> recorrido;

        int inicio =
            buscarCiudad(
                ciudadInicio
            );

        if (inicio == -1) {

            return recorrido;
        }

        vector<bool> visitado(
            ciudades.size(),
            false
        );

        vector<int> nivel(
            ciudades.size(),
            -1
        );

        queue<int> fila;

        visitado[inicio] = true;

        nivel[inicio] = 0;

        fila.push(inicio);

        while (!fila.empty()) {

            int actual =
                fila.front();

            fila.pop();

            recorrido.push_back(
                ciudades[actual]
            );

            niveles.push_back(
                nivel[actual]
            );

            vector<string>
                nombresVecinos;

            for (int i = 0;
                 i < adjList[actual].size();
                 i++) {

                Edge arista =
                    adjList[actual][i];

                if (arista.existeTren ||
                    arista.existeCarro) {

                    nombresVecinos.push_back(
                        ciudades[
                            arista.destino
                        ]
                    );
                }
            }

            Sort sort;

            sort.ordenar(
                nombresVecinos
            );

            for (int i = 0;
                 i < nombresVecinos.size();
                 i++) {

                int vecino =
                    buscarCiudad(
                        nombresVecinos[i]
                    );

                if (vecino != -1 &&
                    !visitado[vecino]) {

                    visitado[vecino] =
                        true;

                    nivel[vecino] =
                        nivel[actual] + 1;

                    fila.push(
                        vecino
                    );
                }
            }
        }

        return recorrido;
    }


    // ==================================================
    // DFS
    // ==================================================

    vector<string> obtenerDFS(
        const string& ciudadInicio) const {

        vector<string> recorrido;

        int inicio =
            buscarCiudad(
                ciudadInicio
            );

        if (inicio == -1) {

            return recorrido;
        }

        vector<bool> visitado(
            ciudades.size(),
            false
        );

        DFSRecursivo(
            inicio,
            visitado,
            recorrido
        );

        return recorrido;
    }


    // ==================================================
    // NO ALCANZABLES
    // ==================================================

    vector<string> obtenerNoAlcanzables(
        const vector<string>& recorrido) const {

        vector<string>
            noAlcanzables;

        for (int i = 0;
             i < ciudades.size();
             i++) {

            bool encontrada =
                false;

            for (int j = 0;
                 j < recorrido.size();
                 j++) {

                if (
                    normalizarNombre(
                        ciudades[i]
                    )
                    ==
                    normalizarNombre(
                        recorrido[j]
                    )
                ) {

                    encontrada = true;

                    break;
                }
            }

            if (!encontrada) {

                noAlcanzables.push_back(
                    ciudades[i]
                );
            }
        }

        Sort sort;

        sort.ordenar(
            noAlcanzables
        );

        return noAlcanzables;
    }


    // ==================================================
    // MOSTRAR BFS
    // ==================================================

    void BFS(
        const string& ciudadInicio) const {

        vector<int> niveles;

        vector<string> recorrido =
            obtenerBFS(
                ciudadInicio,
                niveles
            );

        if (recorrido.empty()) {

            cout
                << "La ciudad no existe en el grafo."
                << endl;

            return;
        }

        cout << endl;

        cout
            << "===== BFS ====="
            << endl;

        for (int i = 0;
             i < recorrido.size();
             i++) {

            cout
                << recorrido[i]
                << " - Nivel "
                << niveles[i]
                << endl;
        }
    }


    // ==================================================
    // MOSTRAR DFS
    // ==================================================

    void DFS(
        const string& ciudadInicio) const {

        vector<string> recorrido =
            obtenerDFS(
                ciudadInicio
            );

        if (recorrido.empty()) {

            cout
                << "La ciudad no existe en el grafo."
                << endl;

            return;
        }

        cout << endl;

        cout
            << "===== DFS ====="
            << endl;

        for (int i = 0;
             i < recorrido.size();
             i++) {

            cout
                << i + 1
                << ". "
                << recorrido[i]
                << endl;
        }
    }


    // ==================================================
    // DIJKSTRA
    // ==================================================

    ResultadoDijkstra dijkstra(
        const string& ciudadOrigen,
        const string& ciudadDestino,
        const string& modo,
        const string& metrica) const {

        ResultadoDijkstra resultado;

        int origen =
            buscarCiudad(
                ciudadOrigen
            );

        int destino =
            buscarCiudad(
                ciudadDestino
            );


        if (origen == -1 ||
            destino == -1) {

            return resultado;
        }


        if (modo != "tren" &&
            modo != "carro") {

            return resultado;
        }

        if (metrica != "distancia" &&
            metrica != "tiempo") {

            return resultado;
        }


        int n =
            ciudades.size();


        vector<int> costo(
            n,
            INT_MAX
        );


        vector<int> anterior(
            n,
            -1
        );


        MinHeap<NodoDijkstra>
            heap;


        costo[origen] = 0;

        heap.push(
            NodoDijkstra(
                origen,
                0
            )
        );

        resultado.pushes++;


        while (!heap.empty()) {

            NodoDijkstra actual =
                heap.pop();

            resultado.pops++;

            int verticeActual =
                actual.vertice;

            int costoActual =
                actual.costo;


            if (
                costoActual !=
                costo[verticeActual]
            ) {

                resultado
                    .popsDescartados++;

                continue;
            }


            if (
                verticeActual ==
                destino
            ) {

                break;
            }


            for (
                int i = 0;
                i <
                adjList[
                    verticeActual
                ].size();
                i++
            ) {

                Edge arista =
                    adjList[
                        verticeActual
                    ][i];


                bool existeModo =
                    false;

                int peso = 0;


                if (modo == "tren") {

                    if (
                        arista.existeTren
                    ) {

                        existeModo =
                            true;

                        if (
                            metrica ==
                            "distancia"
                        ) {

                            peso =
                                arista
                                .distanciaTren;
                        }

                        else {

                            peso =
                                arista
                                .tiempoTren;
                        }
                    }
                }


                else if (
                    modo == "carro"
                ) {

                    if (
                        arista.existeCarro
                    ) {

                        existeModo =
                            true;

                        if (
                            metrica ==
                            "distancia"
                        ) {

                            peso =
                                arista
                                .distanciaCarro;
                        }

                        else {

                            peso =
                                arista
                                .tiempoCarro;
                        }
                    }
                }


                if (!existeModo) {

                    continue;
                }


                resultado
                    .relajaciones++;


                int vecino =
                    arista.destino;


                int nuevoCosto =
                    costoActual +
                    peso;


                if (
                    nuevoCosto <
                    costo[vecino]
                ) {

                    costo[vecino] =
                        nuevoCosto;

                    anterior[vecino] =
                        verticeActual;


                    heap.push(
                        NodoDijkstra(
                            vecino,
                            nuevoCosto
                        )
                    );

                    resultado.pushes++;
                }
            }
        }


        if (
            costo[destino] ==
            INT_MAX
        ) {

            return resultado;
        }


        resultado.existeRuta =
            true;


        vector<int>
            rutaInvertida;

        int actual =
            destino;

        while (
            actual != -1
        ) {

            rutaInvertida
                .push_back(
                    actual
                );

            actual =
                anterior[actual];
        }


        for (
            int i =
                rutaInvertida.size() - 1;
            i >= 0;
            i--
        ) {

            resultado.ruta
                .push_back(
                    ciudades[
                        rutaInvertida[i]
                    ]
                );
        }


        resultado.distanciaTotal =
            0;

        resultado.tiempoTotal =
            0;


        for (
            int i =
                rutaInvertida.size() - 1;
            i > 0;
            i--
        ) {

            int desde =
                rutaInvertida[i];

            int hasta =
                rutaInvertida[i - 1];


            for (
                int j = 0;
                j <
                adjList[desde].size();
                j++
            ) {

                Edge arista =
                    adjList[desde][j];


                if (
                    arista.destino ==
                    hasta
                ) {


                    if (
                        modo == "tren" &&
                        arista.existeTren
                    ) {

                        resultado
                            .distanciaTotal
                            +=
                            arista
                            .distanciaTren;

                        resultado
                            .tiempoTotal
                            +=
                            arista
                            .tiempoTren;
                    }


                    else if (
                        modo == "carro" &&
                        arista.existeCarro
                    ) {

                        resultado
                            .distanciaTotal
                            +=
                            arista
                            .distanciaCarro;

                        resultado
                            .tiempoTotal
                            +=
                            arista
                            .tiempoCarro;
                    }


                    break;
                }
            }
        }


        return resultado;
    }

};

#endif