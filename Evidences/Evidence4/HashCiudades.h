#ifndef HASHCIUDADES_H
#define HASHCIUDADES_H

#include <iostream>
#include <string>
#include <vector>
#include <list>

using namespace std;


// ======================================================
// ELEMENTO GUARDADO EN LA TABLA HASH
// ======================================================

struct CiudadHash {

    string nombre;
    int indice;

    CiudadHash(string nombre, int indice) {
        this->nombre = nombre;
        this->indice = indice;
    }
};


// ======================================================
// TABLA HASH DE CIUDADES
// Encadenamiento separado
// ======================================================

class HashCiudades {

private:

    vector<list<CiudadHash>> tabla;

    int tamano;
    int numeroElementos;
    int numeroRehashes;
    bool usarHashSimple;


    // --------------------------------------------------
    // FUNCIÓN HASH
    // Horner base 31 aplicando mod m en cada paso
    // --------------------------------------------------

    int funcionHash(const string& ciudad) const {

        if (ciudad.empty()) {
            return 0;
        }

        if (usarHashSimple) {
            return (unsigned char) ciudad[0] % tamano;
        }

        unsigned long hash = 0;

        for (int i = 0; i < ciudad.length(); i++) {

            hash =
                (hash * 31 +
                (unsigned char) ciudad[i])
                % tamano;
        }

        return hash;
    }


    // --------------------------------------------------
    // VERIFICAR SI UN NÚMERO ES PRIMO
    // --------------------------------------------------

    bool esPrimo(int numero) const {

        if (numero < 2) {
            return false;
        }

        if (numero == 2) {
            return true;
        }

        if (numero % 2 == 0) {
            return false;
        }

        for (int i = 3;
             i * i <= numero;
             i += 2) {

            if (numero % i == 0) {
                return false;
            }
        }

        return true;
    }


    // --------------------------------------------------
    // OBTENER EL PRIMER PRIMO >= numero
    // --------------------------------------------------

    int siguientePrimo(int numero) const {

        while (!esPrimo(numero)) {
            numero++;
        }

        return numero;
    }


    // --------------------------------------------------
    // REHASH
    // Nuevo tamaño = primer primo >= 2m
    // --------------------------------------------------

    void rehash() {

        int tamanoAnterior =
            tamano;

        int nuevoTamano =
            siguientePrimo(
                2 * tamanoAnterior
            );

        vector<list<CiudadHash>>
            tablaAnterior = tabla;


        tamano =
            nuevoTamano;

        tabla.clear();

        tabla.resize(
            tamano
        );


        // Volvemos a insertar todos los elementos
        // utilizando el nuevo tamaño.

        for (int i = 0;
             i < tablaAnterior.size();
             i++) {

            for (const auto& elemento :
                 tablaAnterior[i]) {

                int posicion =
                    funcionHash(
                        elemento.nombre
                    );

                tabla[posicion]
                    .push_back(
                        elemento
                    );
            }
        }

        numeroRehashes++;
    }


public:

    // ==================================================
    // CONSTRUCTOR
    // m inicial = 11
    // ==================================================

    HashCiudades(int tamanoInicial = 11, bool hashSimple = false) {

        tamano =
            tamanoInicial;

        numeroElementos = 0;

        numeroRehashes = 0;

        usarHashSimple = hashSimple;

        tabla.resize(
            tamano
        );
    }


    // ==================================================
    // INSERTAR
    // ==================================================

    void insertar(
        const string& ciudad,
        int indice) {

        int posicion =
            funcionHash(
                ciudad
            );


        // Revisar si la ciudad ya existe.

        for (auto& elemento :
             tabla[posicion]) {

            if (elemento.nombre ==
                ciudad) {

                elemento.indice =
                    indice;

                return;
            }
        }


        // Insertar nueva ciudad.

        tabla[posicion]
            .push_back(
                CiudadHash(
                    ciudad,
                    indice
                )
            );

        numeroElementos++;


        // Revisar factor de carga.

        double alpha =
            (double) numeroElementos /
            tamano;


        // La consigna indica rehash cuando:
        // alpha > 0.75

        if (alpha > 0.75) {

            rehash();
        }
    }


    // ==================================================
    // BUSCAR
    // Devuelve el índice.
    // También permite obtener el número de comparaciones.
    // ==================================================

    int buscar(
        const string& ciudad,
        int& comparaciones) const {

        comparaciones = 0;

        int posicion =
            funcionHash(
                ciudad
            );

        for (const auto& elemento :
             tabla[posicion]) {

            comparaciones++;

            if (elemento.nombre ==
                ciudad) {

                return elemento.indice;
            }
        }

        return -1;
    }


    // ==================================================
    // BUSCAR
    // Versión sencilla para que Graph.h pueda seguir
    // usando tablaCiudades.buscar(ciudad)
    // ==================================================

    int buscar(
        const string& ciudad) const {

        int comparaciones = 0;

        return buscar(
            ciudad,
            comparaciones
        );
    }


    // ==================================================
    // FACTOR DE CARGA
    // ==================================================

    double getFactorCarga() const {

        return
            (double) numeroElementos /
            tamano;
    }


    // ==================================================
    // CASILLAS VACÍAS
    // ==================================================

    int getCasillasVacias() const {

        int vacias = 0;

        for (int i = 0;
             i < tabla.size();
             i++) {

            if (tabla[i].empty()) {
                vacias++;
            }
        }

        return vacias;
    }


    // ==================================================
    // LISTA MÁS LARGA
    // ==================================================

    int getListaMasLarga() const {

        int mayor = 0;

        for (int i = 0;
             i < tabla.size();
             i++) {

            int longitud =
                tabla[i].size();

            if (longitud > mayor) {

                mayor =
                    longitud;
            }
        }

        return mayor;
    }


    // ==================================================
    // GETTERS
    // ==================================================

    int getTamano() const {

        return tamano;
    }


    int getNumeroElementos() const {

        return numeroElementos;
    }


    int getNumeroRehashes() const {

        return numeroRehashes;
    }


    // ==================================================
    // PROMEDIO DE COMPARACIONES EN BUSQUEDAS EXITOSAS
    // ==================================================

    double promedioComparacionesExitosas() const {

        if (numeroElementos == 0) {
            return 0;
        }

        long totalComparaciones = 0;

        for (int i = 0; i < tabla.size(); i++) {

            for (const auto& elemento : tabla[i]) {

                int comparaciones = 0;

                buscar(
                    elemento.nombre,
                    comparaciones
                );

                totalComparaciones += comparaciones;
            }
        }

        return
            (double) totalComparaciones /
            numeroElementos;
    }


    // ==================================================
    // MOSTRAR ESTADÍSTICAS
    // ==================================================

    void mostrarEstadisticas() const {

        cout << endl;

        cout
            << "===== ESTADISTICAS TABLA HASH ====="
            << endl;

        cout
            << "m: "
            << tamano
            << endl;

        cout
            << "n: "
            << numeroElementos
            << endl;

        cout
            << "Factor de carga (alpha): "
            << getFactorCarga()
            << endl;

        cout
            << "Casillas vacias: "
            << getCasillasVacias()
            << endl;

        cout
            << "Lista mas larga: "
            << getListaMasLarga()
            << endl;

        cout
            << "Numero de rehashes: "
            << numeroRehashes
            << endl;
    }
};


#endif
