#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "Reader.h"
#include "Graph.h"
#include "Sort.h"
#include "Utils.h"

using namespace std;

int buscarIndice(const vector<string>& ciudades, const string& ciudad) {

    string buscada = normalizarNombre(ciudad);

    for (int i = 0; i < ciudades.size(); i++) {

        if (normalizarNombre(ciudades[i]) == buscada) {
            return i;
        }
    }

    return -1;
}

int main() {

    Reader reader;
    reader.leerArchivo("EuropeCities2026.csv");

    vector<Ruta> rutas = reader.getRutas();

    Graph grafo;

    for (int i = 0; i < rutas.size(); i++) {
        grafo.agregarRuta(rutas[i]);
    }

    vector<string> ciudades = grafo.getCiudades();

    Sort sort;
    sort.ordenar(ciudades);

    ofstream archivo("output602-2.out");

    if (!archivo.is_open()) {
        cout << "No se pudo crear output602-2.out" << endl;
        return 1;
    }

    vector<string> ciudadesOriginales = grafo.getCiudades();

    for (int i = 0; i < ciudades.size(); i++) {

        int indice = buscarIndice(ciudadesOriginales, ciudades[i]);

        vector<Edge> adyacencias = grafo.getAdyacencias(indice);

        // Obtener nombres de vecinos.
        vector<string> vecinos;

        for (int j = 0; j < adyacencias.size(); j++) {
            vecinos.push_back(
                ciudadesOriginales[adyacencias[j].destino]
            );
        }

        // Orden alfabetico propio.
        Sort sortVecinos;
        sortVecinos.ordenar(vecinos);

        archivo << ciudades[i] << " -> ";

        if (vecinos.empty()) {
            archivo << "-";
        }

        for (int j = 0; j < vecinos.size(); j++) {

            int indiceVecino =
                buscarIndice(ciudadesOriginales, vecinos[j]);

            Edge arista;
            bool encontrada = false;

            for (int k = 0; k < adyacencias.size(); k++) {

                if (adyacencias[k].destino == indiceVecino) {
                    arista = adyacencias[k];
                    encontrada = true;
                    break;
                }
            }

            if (!encontrada) {
                continue;
            }

            archivo << vecinos[j] << " (tren ";

            if (arista.existeTren) {
                archivo
                    << minutosATiempo(arista.tiempoTren)
                    << " "
                    << arista.distanciaTren
                    << " km";
            }
            else {
                archivo << "-";
            }

            archivo << " | carro ";

            if (arista.existeCarro) {
                archivo
                    << minutosATiempo(arista.tiempoCarro)
                    << " "
                    << arista.distanciaCarro
                    << " km";
            }
            else {
                archivo << "-";
            }

            archivo << ")";

            if (j < vecinos.size() - 1) {
                archivo << ", ";
            }
        }

        archivo << endl;
    }

    archivo.close();

    cout << endl;
    cout << "Lista de adyacencias generada." << endl;
    cout << "Ciudades: " << ciudades.size() << endl;
    cout << "Archivo: output602-2.out" << endl;

    return 0;
}