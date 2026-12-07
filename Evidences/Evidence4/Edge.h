#ifndef Edge_h
#define Edge_h

struct Edge {
    int destino;

    int tiempoTren;
    int distanciaTren;

    int tiempoCarro;
    int distanciaCarro;

    bool existeTren;
    bool existeCarro;

    Edge() {
        destino = -1;

        tiempoTren = 0;
        distanciaTren = 0;

        tiempoCarro = 0;
        distanciaCarro = 0;

        existeTren = false;
        existeCarro = false;
    }

    Edge(int destino,
         int tiempoTren,
         int distanciaTren,
         int tiempoCarro,
         int distanciaCarro,
         bool existeTren,
         bool existeCarro) {

        this->destino = destino;

        this->tiempoTren = tiempoTren;
        this->distanciaTren = distanciaTren;

        this->tiempoCarro = tiempoCarro;
        this->distanciaCarro = distanciaCarro;

        this->existeTren = existeTren;
        this->existeCarro = existeCarro;
    }
};

#endif