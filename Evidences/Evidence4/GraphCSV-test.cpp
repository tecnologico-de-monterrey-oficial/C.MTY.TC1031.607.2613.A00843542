#include <iostream>
#include <vector>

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

    cout << endl;
    cout << "===== GRAFO CONSTRUIDO =====" << endl;

    cout << "Rutas agregadas: "
         << rutas.size()
         << endl;

    cout << "Ciudades en el grafo: "
         << grafo.getNumeroCiudades()
         << endl;

    grafo.imprimir();

    return 0;
}