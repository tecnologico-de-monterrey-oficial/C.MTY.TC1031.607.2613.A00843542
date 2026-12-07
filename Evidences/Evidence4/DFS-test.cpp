#include <iostream>
#include <vector>
#include <fstream>

#include "Reader.h"
#include "Graph.h"

using namespace std;

int main() {

    Reader reader;
    reader.leerArchivo("EuropeCities2026.csv");

    vector<Ruta> rutas = reader.getRutas();

    Graph grafo;

    for (int i = 0; i < rutas.size(); i++) {
        grafo.agregarRuta(rutas[i]);
    }

    string ciudadInicio = "Madrid";

    vector<string> recorrido =
        grafo.obtenerDFS(ciudadInicio);

    vector<string> noAlcanzables =
        grafo.obtenerNoAlcanzables(recorrido);

    cout << endl;
    cout << "===== DFS =====" << endl;

    for (int i = 0; i < recorrido.size(); i++) {
        cout << i + 1
             << ". "
             << recorrido[i]
             << endl;
    }

    ofstream archivo("output602-4.out");

    if (!archivo.is_open()) {
        cout << "No se pudo crear output602-4.out" << endl;
        return 1;
    }

    for (int i = 0; i < recorrido.size(); i++) {
        archivo << recorrido[i] << endl;
    }

    archivo << "No alcanzables: ";

    if (noAlcanzables.empty()) {
        archivo << "-";
    }
    else {

        for (int i = 0; i < noAlcanzables.size(); i++) {

            archivo << noAlcanzables[i];

            if (i < noAlcanzables.size() - 1) {
                archivo << ", ";
            }
        }
    }

    archivo << endl;
    archivo.close();

    cout << endl;
    cout << "Archivo output602-4.out generado correctamente."
         << endl;

    return 0;
}