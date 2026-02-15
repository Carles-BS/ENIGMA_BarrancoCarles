#pragma once

#include <string>
#include "Utils.h"
using namespace std;

struct Rotor {
    /*
        VARIABLES QUE FORMAN PARTE DE UN ROTOR
    */
    string wiring;
    int position;
    char notch;

    /*
        MÉTODOS ASOCIADOS A UN ROTOR
    */

    // Pre: -
    // Post: Te crea un elemento de tipo rotor con los valores wiring=wiring_ini, position=position_ini y notch=notch_ini
    Rotor(const string& wiring_ini, int position_ini = 0, char notch_ini = 'Z');
    
    // Pre: -
    // Post: Al terminar la funcion el atributo position se incrementa en 1 con vuelta circular en 26.
    void rotate();
    
    // Pre: 'A' <= c && c <= 'Z'
    // Post: retorna una letra 'A'..'Z' equivalente a aplicar el rotor (wiring) con desplazamiento position al carácter c, sin cambios en el rotor
    char encode(char c) const;

    // Pre: c es un carácter codificado por la funcion enconde donde estará entre 'A'...'Z'
    // Post: Devuelve una letra mayúscula A–Z correspondiente a aplicar el cableado inverso del rotor (según wiring) teniendo en cuenta el desplazamiento position
    char decode(char c) const;
};
