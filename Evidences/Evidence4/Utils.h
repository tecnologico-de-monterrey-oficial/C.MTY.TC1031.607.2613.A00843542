#ifndef Utils_h
#define Utils_h

#include <string>
#include <cctype>

using namespace std;

string normalizarNombre(string texto) {
    string resultado = "";

    for (int i = 0; i < texto.size(); i++) {

        unsigned char c = texto[i];

        // Caracteres UTF-8 que comienzan con 0xC3
        if (c == 0xC3 && i + 1 < texto.size()) {

            unsigned char siguiente = texto[i + 1];

            switch (siguiente) {

                // á Á
                case 0xA1:
                case 0x81:
                    resultado += 'a';
                    break;

                // é É
                case 0xA9:
                case 0x89:
                    resultado += 'e';
                    break;

                // í Í
                case 0xAD:
                case 0x8D:
                    resultado += 'i';
                    break;

                // ó Ó
                case 0xB3:
                case 0x93:
                    resultado += 'o';
                    break;

                // ú Ú
                case 0xBA:
                case 0x9A:
                    resultado += 'u';
                    break;

                // ü Ü
                case 0xBC:
                case 0x9C:
                    resultado += 'u';
                    break;

                // ö Ö
                case 0xB6:
                case 0x96:
                    resultado += 'o';
                    break;

                // ñ Ñ
                case 0xB1:
                case 0x91:
                    resultado += 'n';
                    break;

                default:
                    break;
            }

            i++;
        }
        else {
            resultado += tolower(c);
        }
    }

    return resultado;
}
string minutosATiempo(int minutos) {

    int horas = minutos / 60;
    int mins = minutos % 60;

    string resultado = to_string(horas) + ":";

    if (mins < 10) {
        resultado += "0";
    }

    resultado += to_string(mins);

    return resultado;
}

#endif