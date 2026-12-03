#ifndef Reader_h
#define Reader_h

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "Ruta.h"

using namespace std;

class Reader {
private:
    vector<Ruta> rutas;
    int filasLeidas;
    int filasValidas;
    int filasDescartadas;

    vector<string> separarCampos(string linea);
    bool esEnteroPositivo(string texto);
    bool tiempoValido(string tiempo);
    int tiempoAMinutos(string tiempo);

public:
    Reader();

    void leerArchivo(string nombreArchivo);

    vector<Ruta> getRutas();
    int getFilasLeidas();
    int getFilasValidas();
    int getFilasDescartadas();
};

Reader::Reader() {
    filasLeidas = 0;
    filasValidas = 0;
    filasDescartadas = 0;
}

vector<string> Reader::separarCampos(string linea) {
    vector<string> campos;
    string campo;
    stringstream ss(linea);

    while (getline(ss, campo, ',')) {
        campos.push_back(campo);
    }

    // getline no conserva automáticamente un último campo vacío.
    if (!linea.empty() && linea[linea.size() - 1] == ',') {
        campos.push_back("");
    }

    return campos;
}

bool Reader::esEnteroPositivo(string texto) {
    if (texto.empty()) {
        return false;
    }

    for (int i = 0; i < texto.size(); i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;
        }
    }

    return stoi(texto) > 0;
}

bool Reader::tiempoValido(string tiempo) {
    if (tiempo.empty()) {
        return false;
    }

    int posicion = tiempo.find(':');

    if (posicion == string::npos) {
        return false;
    }

    // Debe existir un solo :
    if (tiempo.find(':', posicion + 1) != string::npos) {
        return false;
    }

    string horas = tiempo.substr(0, posicion);
    string minutos = tiempo.substr(posicion + 1);

    if (horas.empty() || minutos.size() != 2) {
        return false;
    }

    for (int i = 0; i < horas.size(); i++) {
        if (horas[i] < '0' || horas[i] > '9') {
            return false;
        }
    }

    for (int i = 0; i < minutos.size(); i++) {
        if (minutos[i] < '0' || minutos[i] > '9') {
            return false;
        }
    }

    int min = stoi(minutos);

    return min >= 0 && min <= 59;
}

int Reader::tiempoAMinutos(string tiempo) {
    int posicion = tiempo.find(':');

    int horas = stoi(tiempo.substr(0, posicion));
    int minutos = stoi(tiempo.substr(posicion + 1));

    return horas * 60 + minutos;
}
void Reader::leerArchivo(string nombreArchivo) {
    ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo: " << nombreArchivo << endl;
        return;
    }

    rutas.clear();
    filasLeidas = 0;
    filasValidas = 0;
    filasDescartadas = 0;

    string linea;

    // La primera línea corresponde al encabezado.
    getline(archivo, linea);

    int numeroLinea = 1;

    while (getline(archivo, linea)) {
        numeroLinea++;
        filasLeidas++;

        vector<string> campos = separarCampos(linea);

        // Cada fila debe tener exactamente 6 campos.
        if (campos.size() != 6) {
            cout << "Linea " << numeroLinea
                 << " descartada: no contiene exactamente 6 campos."
                 << endl;
            filasDescartadas++;
            continue;
        }

        string origen = campos[0];
        string destino = campos[1];

        string tiempoTrenTexto = campos[2];
        string distanciaTrenTexto = campos[3];

        string tiempoCarroTexto = campos[4];
        string distanciaCarroTexto = campos[5];

        // El origen y destino deben existir.
        if (origen.empty() || destino.empty()) {
            cout << "Linea " << numeroLinea
                 << " descartada: ciudad de origen o destino vacia."
                 << endl;
            filasDescartadas++;
            continue;
        }

        // Una ciudad no puede tener una ruta hacia sí misma.
        if (origen == destino) {
            cout << "Linea " << numeroLinea
                 << " descartada: origen y destino son la misma ciudad."
                 << endl;
            filasDescartadas++;
            continue;
        }

        bool datosTrenVacios =
            tiempoTrenTexto.empty() && distanciaTrenTexto.empty();

        bool datosCarroVacios =
            tiempoCarroTexto.empty() && distanciaCarroTexto.empty();

        // Debe existir al menos un medio de transporte.
        if (datosTrenVacios && datosCarroVacios) {
            cout << "Linea " << numeroLinea
                 << " descartada: no existe informacion de tren ni de carro."
                 << endl;
            filasDescartadas++;
            continue;
        }

        bool trenValido = false;
        bool carroValido = false;

        // Si existe información de tren, ambos datos deben ser válidos.
        if (!datosTrenVacios) {
            if (tiempoTrenTexto.empty() ||
                distanciaTrenTexto.empty() ||
                !tiempoValido(tiempoTrenTexto) ||
                !esEnteroPositivo(distanciaTrenTexto)) {

                cout << "Linea " << numeroLinea
                     << " descartada: datos de tren invalidos."
                     << endl;
                filasDescartadas++;
                continue;
            }

            trenValido = true;
        }

        // Si existe información de carro, ambos datos deben ser válidos.
        if (!datosCarroVacios) {
            if (tiempoCarroTexto.empty() ||
                distanciaCarroTexto.empty() ||
                !tiempoValido(tiempoCarroTexto) ||
                !esEnteroPositivo(distanciaCarroTexto)) {

                cout << "Linea " << numeroLinea
                     << " descartada: datos de carro invalidos."
                     << endl;
                filasDescartadas++;
                continue;
            }

            carroValido = true;
        }

        // Revisamos si ya existe la misma conexión dirigida.
        bool repetida = false;

        for (int i = 0; i < rutas.size(); i++) {
            if (rutas[i].ciudadOrigen == origen &&
                rutas[i].ciudadDestino == destino) {
                repetida = true;
                break;
            }
        }

        if (repetida) {
            cout << "Linea " << numeroLinea
                 << " descartada: conexion repetida de "
                 << origen << " a " << destino << "."
                 << endl;
            filasDescartadas++;
            continue;
        }

        Ruta nuevaRuta;

        nuevaRuta.ciudadOrigen = origen;
        nuevaRuta.ciudadDestino = destino;

        nuevaRuta.existeTren = trenValido;
        nuevaRuta.existeCarro = carroValido;

        if (trenValido) {
            nuevaRuta.tiempoTren = tiempoAMinutos(tiempoTrenTexto);
            nuevaRuta.distanciaTren = stoi(distanciaTrenTexto);
        }

        if (carroValido) {
            nuevaRuta.tiempoCarro = tiempoAMinutos(tiempoCarroTexto);
            nuevaRuta.distanciaCarro = stoi(distanciaCarroTexto);
        }

        rutas.push_back(nuevaRuta);
        filasValidas++;
    }

    archivo.close();

    cout << endl;
    cout << "===== RESUMEN DE CARGA =====" << endl;
    cout << "Filas leidas: " << filasLeidas << endl;
    cout << "Filas validas: " << filasValidas << endl;
    cout << "Filas descartadas: " << filasDescartadas << endl;
}

vector<Ruta> Reader::getRutas() {
    return rutas;
}

int Reader::getFilasLeidas() {
    return filasLeidas;
}

int Reader::getFilasValidas() {
    return filasValidas;
}

int Reader::getFilasDescartadas() {
    return filasDescartadas;
}

#endif