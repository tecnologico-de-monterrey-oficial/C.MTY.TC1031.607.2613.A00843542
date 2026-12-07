#include <iostream>
#include <vector>

#include "Reader.h"
#include "Graph.h"
#include "Utils.h"

using namespace std;


// ======================================================
// IMPRIMIR RESULTADO DE DIJKSTRA
// ======================================================

void imprimirResultado(
    const string& titulo,
    const ResultadoDijkstra& resultado) {

    cout << endl;
    cout << "===== " << titulo << " =====" << endl;

    if (!resultado.existeRuta) {

        cout << "No existe una ruta." << endl;

        return;
    }


    // Mostrar ruta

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


    // Mostrar distancia

    cout << "Distancia total: "
         << resultado.distanciaTotal
         << " km"
         << endl;


    // Mostrar tiempo

    cout << "Tiempo total: "
         << minutosATiempo(
                resultado.tiempoTotal
            )
         << endl;


    // Mostrar estadísticas de Dijkstra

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


    // ==========================================
    // RUTAS QUE VAMOS A PROBAR
    // ==========================================

    vector<string> origenes = {
        "Madrid",
        "Lisboa",
        "Barcelona",
        "Sevilla",
        "Madrid"
    };

    vector<string> destinos = {
        "Dubrovnik",
        "Helsinki",
        "Sevilla",
        "Barcelona",
        "Reykjavik"
    };


    // ==========================================
    // PROBAR TODAS LAS RUTAS
    // ==========================================

    for (int i = 0;
         i < origenes.size();
         i++) {

        string origen =
            origenes[i];

        string destino =
            destinos[i];


        cout << endl;
        cout << endl;

        cout
            << "======================================"
            << endl;

        cout
            << "DIJKSTRA: "
            << origen
            << " -> "
            << destino
            << endl;

        cout
            << "======================================"
            << endl;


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


        imprimirResultado(
            "TREN - MENOR DISTANCIA",
            trenDistancia
        );


        imprimirResultado(
            "TREN - MENOR TIEMPO",
            trenTiempo
        );


        imprimirResultado(
            "CARRO - MENOR DISTANCIA",
            carroDistancia
        );


        imprimirResultado(
            "CARRO - MENOR TIEMPO",
            carroTiempo
        );
    }


    return 0;
}