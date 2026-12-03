#include <iostream>
#include "Reader.h"

using namespace std;

int main() {
    Reader reader;

    reader.leerArchivo("EuropeCities2026.csv");

    cout << endl;
    cout << "Rutas guardadas: "
         << reader.getRutas().size()
         << endl;

    return 0;
}