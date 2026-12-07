#include <iostream>

#include "MinHeap.h"
#include "NodoDijkstra.h"

using namespace std;

int main() {

    MinHeap<NodoDijkstra> heap;

    heap.push(NodoDijkstra(1, 625));
    heap.push(NodoDijkstra(2, 673));
    heap.push(NodoDijkstra(3, 160));
    heap.push(NodoDijkstra(4, 504));

    cout << "===== PRUEBA MINHEAP PARA DIJKSTRA =====" << endl;

    while (!heap.empty()) {

        NodoDijkstra actual = heap.pop();

        cout << "Vertice: "
             << actual.vertice
             << " | Costo: "
             << actual.costo
             << endl;
    }

    return 0;
}