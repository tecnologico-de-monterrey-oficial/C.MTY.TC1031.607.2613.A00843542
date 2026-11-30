#include <iostream>
#include <vector>

using namespace std;

#include "Heap.h"
#include "MinHeap.h"

void heapSortAscendente(vector<int> list) {
    MinHeap<int> heap(list);

    cout << "Orden ascendente: ";

    while (!heap.empty()) {
        cout << heap.pop() << " ";
    }

    cout << endl;
}

void heapSortDescendente(vector<int> list) {
    Heap<int> heap(list);

    cout << "Orden descendente: ";

    while (!heap.empty()) {
        cout << heap.pop() << " ";
    }

    cout << endl;
}

int main() {

    Heap<int> maxHeap;
    MinHeap<int> minHeap;

    int opcion;
    int tipoHeap;
    int valor;

    do {
        cout << "\n===== FILA PRIORIZADA - HEAP =====" << endl;
        cout << "1. Insertar valor" << endl;
        cout << "2. Eliminar tope" << endl;
        cout << "3. Consultar tope" << endl;
        cout << "4. Verificar si esta vacio" << endl;
        cout << "5. Obtener tamano" << endl;
        cout << "6. Heap Sort" << endl;
        cout << "7. Mostrar Heap" << endl;
        cout << "8. Salir" << endl;
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        if (opcion >= 1 && opcion <= 5) {
            cout << "\n1. MaxHeap" << endl;
            cout << "2. MinHeap" << endl;
            cout << "Selecciona el Heap: ";
            cin >> tipoHeap;
        }

        switch (opcion) {

            case 1:
                cout << "Ingresa el valor: ";
                cin >> valor;

                if (tipoHeap == 1) {
                    maxHeap.push(valor);
                    cout << "Valor agregado al MaxHeap." << endl;
                }
                else if (tipoHeap == 2) {
                    minHeap.push(valor);
                    cout << "Valor agregado al MinHeap." << endl;
                }
                else {
                    cout << "Opcion invalida." << endl;
                }

                break;

            case 2:
                if (tipoHeap == 1) {
                    if (!maxHeap.empty()) {
                        cout << "Elemento eliminado: "
                             << maxHeap.pop() << endl;
                    } else {
                        cout << "El MaxHeap esta vacio." << endl;
                    }
                }
                else if (tipoHeap == 2) {
                    if (!minHeap.empty()) {
                        cout << "Elemento eliminado: "
                             << minHeap.pop() << endl;
                    } else {
                        cout << "El MinHeap esta vacio." << endl;
                    }
                }

                break;

            case 3:
                if (tipoHeap == 1) {
                    if (!maxHeap.empty()) {
                        cout << "Tope del MaxHeap: "
                             << maxHeap.top() << endl;
                    } else {
                        cout << "El MaxHeap esta vacio." << endl;
                    }
                }
                else if (tipoHeap == 2) {
                    if (!minHeap.empty()) {
                        cout << "Tope del MinHeap: "
                             << minHeap.top() << endl;
                    } else {
                        cout << "El MinHeap esta vacio." << endl;
                    }
                }

                break;

            case 4:
                if (tipoHeap == 1) {
                    if (maxHeap.empty()) {
                        cout << "El MaxHeap esta vacio." << endl;
                    } else {
                        cout << "El MaxHeap tiene datos." << endl;
                    }
                }
                else if (tipoHeap == 2) {
                    if (minHeap.empty()) {
                        cout << "El MinHeap esta vacio." << endl;
                    } else {
                        cout << "El MinHeap tiene datos." << endl;
                    }
                }

                break;

            case 5:
                if (tipoHeap == 1) {
                    cout << "Tamano del MaxHeap: "
                         << maxHeap.size() << endl;
                }
                else if (tipoHeap == 2) {
                    cout << "Tamano del MinHeap: "
                         << minHeap.size() << endl;
                }

                break;

            case 6: {
                int cantidad;

                cout << "Cantidad de valores: ";
                cin >> cantidad;

                vector<int> lista;

                cout << "Ingresa los valores:" << endl;

                for (int i = 0; i < cantidad; i++) {
                    cin >> valor;
                    lista.push_back(valor);
                }

                heapSortAscendente(lista);
                heapSortDescendente(lista);

                break;
            }

            case 7:
                cout << "\nMaxHeap: ";
                maxHeap.print();

                cout << "MinHeap: ";
                minHeap.print();

                break;

            case 8:
                cout << "Programa terminado." << endl;
                break;

            default:
                cout << "Opcion invalida." << endl;
        }

    } while (opcion != 8);

    return 0;
}