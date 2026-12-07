#include <iostream>
#include "HashCiudades.h"

using namespace std;

int main() {

    HashCiudades tabla;

    tabla.insertar("Madrid", 0);
    tabla.insertar("Barcelona", 1);
    tabla.insertar("Paris", 2);
    tabla.insertar("Helsinki", 3);
    tabla.insertar("Lisboa", 4);
    tabla.insertar("Roma", 5);
    tabla.insertar("Berlin", 6);
    tabla.insertar("Vienna", 7);
    tabla.insertar("Prague", 8);

    cout << "===== PRUEBA HASH DE CIUDADES =====" << endl;

    cout << "Madrid: " << tabla.buscar("Madrid") << endl;
    cout << "Barcelona: " << tabla.buscar("Barcelona") << endl;
    cout << "Paris: " << tabla.buscar("Paris") << endl;
    cout << "Helsinki: " << tabla.buscar("Helsinki") << endl;
    cout << "Ciudad inexistente: "
         << tabla.buscar("Ciudad inexistente") << endl;



    cout << endl;
    tabla.mostrarEstadisticas();

    return 0;
}