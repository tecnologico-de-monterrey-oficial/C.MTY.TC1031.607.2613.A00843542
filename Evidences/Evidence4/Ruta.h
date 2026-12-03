#ifndef Ruta_h
#define Ruta_h

#include <string>
using namespace std;

struct Ruta {
    string ciudadOrigen;
    string ciudadDestino;

    int tiempoTren;
    int distanciaTren;

    int tiempoCarro;
    int distanciaCarro;

    bool existeTren;
    bool existeCarro;

    Ruta() {
        ciudadOrigen = "";
        ciudadDestino = "";

        tiempoTren = 0;
        distanciaTren = 0;

        tiempoCarro = 0;
        distanciaCarro = 0;

        existeTren = false;
        existeCarro = false;
    }
};

#endif