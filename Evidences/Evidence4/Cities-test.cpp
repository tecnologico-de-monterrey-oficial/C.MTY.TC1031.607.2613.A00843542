#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "Reader.h"
#include "Sort.h"
#include "Utils.h"

using namespace std;

bool existeCiudad(const vector<string>& ciudades, const string& ciudad) {

    string buscada = normalizarNombre(ciudad);

    for (int i = 0; i < ciudades.size(); i++) {
        if (normalizarNombre(ciudades[i]) == buscada) {
            return true;
        }
    }

    return false;
}

int main() {

    Reader reader;

    reader.leerArchivo("EuropeCities2026.csv");

    vector<Ruta> rutas = reader.getRutas();
    vector<string> ciudades;

    // Obtener ciudades unicas de las rutas validas.
    for (int i = 0; i < rutas.size(); i++) {

        if (!existeCiudad(ciudades, rutas[i].ciudadOrigen)) {
            ciudades.push_back(rutas[i].ciudadOrigen);
        }

        if (!existeCiudad(ciudades, rutas[i].ciudadDestino)) {
            ciudades.push_back(rutas[i].ciudadDestino);
        }
    }

    cout << endl;
    cout << "Ciudades encontradas: "
         << ciudades.size()
         << endl;

    // Prediccion requerida antes del ordenamiento.
    cout << endl;
    cout << "PREDICCION:" << endl;
    cout << "Málaga debe ordenarse como malaga." << endl;
    cout << "Östersund debe ordenarse como ostersund." << endl;
    cout << "Si compararamos directamente los bytes de los strings, "
         << "los caracteres con acento podrian quedar en una posicion incorrecta."
         << endl;

    Sort sort;
    sort.ordenar(ciudades);

    cout << endl;
    cout << "Algoritmo utilizado: Merge Sort" << endl;
    cout << "Numero de ciudades: " << ciudades.size() << endl;
    cout << "Comparaciones: " << sort.getComparaciones() << endl;

    // Generar output602-1.out
    ofstream archivo("output602-1.out");

    if (!archivo.is_open()) {
        cout << "No se pudo crear output602-1.out" << endl;
        return 1;
    }

    for (int i = 0; i < ciudades.size(); i++) {
        archivo << ciudades[i] << endl;
    }

    archivo.close();

    cout << endl;
    cout << "Archivo output602-1.out generado correctamente." << endl;

    return 0;
}