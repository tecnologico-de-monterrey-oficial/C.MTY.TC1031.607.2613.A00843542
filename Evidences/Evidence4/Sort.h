#ifndef Sort_h
#define Sort_h

#include <vector>
#include <string>
#include "Utils.h"

using namespace std;

class Sort {
private:
    long comparaciones;

    void merge(vector<string>& lista, int inicio, int mitad, int fin) {
        vector<string> izquierda;
        vector<string> derecha;

        for (int i = inicio; i <= mitad; i++) {
            izquierda.push_back(lista[i]);
        }

        for (int i = mitad + 1; i <= fin; i++) {
            derecha.push_back(lista[i]);
        }

        int i = 0;
        int j = 0;
        int k = inicio;

        while (i < izquierda.size() && j < derecha.size()) {
            comparaciones++;

            string normalIzquierda = normalizarNombre(izquierda[i]);
            string normalDerecha = normalizarNombre(derecha[j]);

            if (normalIzquierda < normalDerecha) {
                lista[k] = izquierda[i];
                i++;
            }
            else if (normalIzquierda > normalDerecha) {
                lista[k] = derecha[j];
                j++;
            }
            else {
                // Desempate usando el nombre original.
                comparaciones++;

                if (izquierda[i] <= derecha[j]) {
                    lista[k] = izquierda[i];
                    i++;
                }
                else {
                    lista[k] = derecha[j];
                    j++;
                }
            }

            k++;
        }

        while (i < izquierda.size()) {
            lista[k] = izquierda[i];
            i++;
            k++;
        }

        while (j < derecha.size()) {
            lista[k] = derecha[j];
            j++;
            k++;
        }
    }

    void mergeSort(vector<string>& lista, int inicio, int fin) {
        if (inicio < fin) {
            int mitad = inicio + (fin - inicio) / 2;

            mergeSort(lista, inicio, mitad);
            mergeSort(lista, mitad + 1, fin);

            merge(lista, inicio, mitad, fin);
        }
    }

public:
    Sort() {
        comparaciones = 0;
    }

    void ordenar(vector<string>& lista) {
        comparaciones = 0;

        if (!lista.empty()) {
            mergeSort(lista, 0, lista.size() - 1);
        }
    }

    long getComparaciones() {
        return comparaciones;
    }
};

#endif