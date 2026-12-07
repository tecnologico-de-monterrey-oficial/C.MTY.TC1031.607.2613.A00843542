#include <iostream>
#include "Utils.h"

using namespace std;

int main() {

    cout << "Málaga -> "
         << normalizarNombre("Málaga") << endl;

    cout << "MALAGA -> "
         << normalizarNombre("MALAGA") << endl;

    cout << "malaga -> "
         << normalizarNombre("malaga") << endl;

    cout << "Östersund -> "
         << normalizarNombre("Östersund") << endl;

    cout << "Santiago de Compostela -> "
         << normalizarNombre("Santiago de Compostela") << endl;

    return 0;
}