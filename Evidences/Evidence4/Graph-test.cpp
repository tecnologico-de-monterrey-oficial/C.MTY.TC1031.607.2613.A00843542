#include <iostream>

#include "Graph.h"

using namespace std;

int main() {

    Graph grafo;

    Ruta ruta1;
    ruta1.ciudadOrigen = "Madrid";
    ruta1.ciudadDestino = "Barcelona";
    ruta1.existeTren = true;
    ruta1.tiempoTren = 150;
    ruta1.distanciaTren = 620;
    ruta1.existeCarro = true;
    ruta1.tiempoCarro = 380;
    ruta1.distanciaCarro = 625;

    Ruta ruta2;
    ruta2.ciudadOrigen = "Barcelona";
    ruta2.ciudadDestino = "Paris";
    ruta2.existeTren = true;
    ruta2.tiempoTren = 390;
    ruta2.distanciaTren = 1030;
    ruta2.existeCarro = true;
    ruta2.tiempoCarro = 570;
    ruta2.distanciaCarro = 1035;

    Ruta ruta3;
    ruta3.ciudadOrigen = "Madrid";
    ruta3.ciudadDestino = "Lisboa";
    ruta3.existeTren = false;
    ruta3.existeCarro = true;
    ruta3.tiempoCarro = 360;
    ruta3.distanciaCarro = 625;

    grafo.agregarRuta(ruta1);
    grafo.agregarRuta(ruta2);
    grafo.agregarRuta(ruta3);

    cout << "Numero de ciudades: "
         << grafo.getNumeroCiudades()
         << endl;

    grafo.imprimir();

    return 0;
}