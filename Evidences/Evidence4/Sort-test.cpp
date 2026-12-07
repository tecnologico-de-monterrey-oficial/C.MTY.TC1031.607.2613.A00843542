#include <iostream>
#include <vector>
#include <string>
#include "Sort.h"

using namespace std;

int main() {

    vector<string> ciudades = {
        "Zagreb",
        "Málaga",
        "Amsterdam",
        "Östersund",
        "Barcelona",
        "Athens",
        "Madrid"
    };

    Sort sort;

    sort.ordenar(ciudades);

    cout << "CIUDADES ORDENADAS:" << endl;

    for (int i = 0; i < ciudades.size(); i++) {
        cout << ciudades[i] << endl;
    }

    cout << endl;
    cout << "Comparaciones: "
         << sort.getComparaciones()
         << endl;

    return 0;
}