#ifndef NodoDijkstra_h
#define NodoDijkstra_h

class NodoDijkstra {
public:
    int vertice;
    int costo;

    NodoDijkstra() {
        vertice = -1;
        costo = 0;
    }

    NodoDijkstra(int vertice, int costo) {
        this->vertice = vertice;
        this->costo = costo;
    }

    bool operator<(const NodoDijkstra& otro) const {
        return costo < otro.costo;
    }
};

#endif