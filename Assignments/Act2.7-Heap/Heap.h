#ifndef Heap_h
#define Heap_h
#include <iostream>
#include <vector>

using namespace std;

template <typename T>
class Heap {
private:
    vector<T> heap;
    void swap(int a, int b);

public:
    Heap() {}

    void push(T data);
    void print();
};

void swap(int a, int b){

}

// Funcion para agregar un elemento al heap
template <typename T>
void Heap<T>::push(T data) {

    // Agrego el elemento al final del vector
    heap.push_back(data);

    // Determino el indice del elemento agregado
    int index = heap.size() - 1;
    //encuentro el indice del padre
    int father=(index -1)/2;
    // Mientras el elemento sea menor que su padre, hago swap
    while (father >= 0) {
        //comparo si el valor del indice es 

        int parentIndex = (index - 1) / 2;

        if (heap[index] < heap[parentIndex]) {

            swap(heap[index], heap[parentIndex]);

            index = parentIndex;

        } else {

            break;
        }
    }
}



template <typename T>
void Heap<T>::print() {

    for (int i = 0; i < heap.size(); i++) {

        cout << heap[i] << " ";
    }

    cout << endl;
}




#endif