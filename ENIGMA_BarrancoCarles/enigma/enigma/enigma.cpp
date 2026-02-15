#include "enigma.h"

string reflector = "YRUHQSLDPXNGOKMIEBFZCWVJAT";

bool isValidPermutation(const string& wiring) {
    if (wiring.size() != 26) return false;
    bool seen[26];// = { false };
    for (int i = 0; i < 26; ++i) seen[i] = false;
    for (int i = 0; i < wiring.length(); ++i) { // char ch : wiring
        char ch = wiring[i];
        if (ch < 'A' or ch > 'Z') return false;
        int idx = ch - 'A';
        if (seen[idx]) return false;
        seen[idx] = true;
    }
    return true;
}

bool saveRotorToFile(const string& filename, const string& wiring, char notch) {
    ofstream out(filename, ios::trunc);
    if (!out.is_open()) return false;
    out << wiring << "\n" << notch << "\n";
    return true;
}

char reflejar(char c) {
    return reflector[charToIndex(c)];
}

bool rotorNotchTriggered(char notch, int position) {
    return position == charToIndex(notch);
}

string encodeMessage(const string& mensaje, Rotor& r1, Rotor& r2, Rotor& r3) {
    
    string resultado;

    for (char c : mensaje) {
        if (c < 'A' || c > 'Z') continue;

        // Rotación con notch:
        r1.rotate();

        bool rotor2Turn = rotorNotchTriggered(r1.notch, r1.position);
        if (rotor2Turn) {
            r2.rotate();
            bool rotor3Turn = rotorNotchTriggered(r2.notch, r2.position);
            if (rotor3Turn) {
                r3.rotate();
            }
        }

        // Paso hacia adelante
        char letra = r1.encode(c);
        letra = r2.encode(letra);
        letra = r3.encode(letra);

        resultado += letra;
    }

    return resultado;
}

string decodeMessage(const string& mensaje, Rotor& r1, Rotor& r2, Rotor& r3) {
    string resultado;

    for (char c : mensaje) {
        if (c < 'A' || c > 'Z') continue;

        // Exact same stepping as encryption
        r1.rotate();

        bool rotor2Turn = rotorNotchTriggered(r1.notch, r1.position);
        if (rotor2Turn) {
            r2.rotate();
            bool rotor3Turn = rotorNotchTriggered(r2.notch, r2.position);
            if (rotor3Turn) {
                r3.rotate();
            }
        }

        // Paso inverso, en orden inverso
        char letra = r3.decode(c);
        letra = r2.decode(letra);
        letra = r1.decode(letra);

        resultado += letra;
    }

    return resultado;
}

string prepareMessageToSaveOnFile(const string& missatge) {
    string finalWord;
    int cnt = 0;

    for (char c : missatge) {
        finalWord += c;
        cnt++;

        if (cnt % 5 == 0) {
            finalWord += ' ';
        }
    }

    return finalWord;
}

void mostrarMensaje(const string& nombreArchivo, const string& mensaje) {
    int cantidadLetras = 0;
    
    for (char c : mensaje) {
        if (c >= 'A' and c <= 'Z') cantidadLetras++;
    }

    int gruposDeCinco = cantidadLetras / 5 + (cantidadLetras % 5 != 0 ? 1 : 0);

    cout << "[OK] Missatge " << nombreArchivo << " (" << cantidadLetras
        << " lletres, " << gruposDeCinco << " grups de 5)" << endl;
}

Rotor loadRotorFromFile(const string& filename) {
    ifstream file(filename);
    string wiring;
    char notch = 'Z'; // default

    // No podemos abrir el archivo si ya esta abierto, por tanto nos da error
    if (!file.is_open()) {
        cerr << "[ERROR] No se pudo abrir " << filename << endl;
        return Rotor("ABCDEFGHIJKLMNOPQRSTUVWXYZ", 0, notch);
    }

    getline(file, wiring);
    rstripCR(wiring);
    // Normalize to uppercase
    for (int i = 0; i < wiring.length(); ++i) {
        char aux = wiring[i];
        wiring[i] = toupper(aux);
    }

    // Comprovamos que el wiring del archivo es correcto
    if (!isValidPermutation(wiring)) {
        cerr << "[ERROR] Wiring (permutacion) incorrecto en " << filename << endl;
        return Rotor("ABCDEFGHIJKLMNOPQRSTUVWXYZ", 0, notch);
    }

    // Aquí podemos ver si el archivo tiene también un notch guardado, si es así actualizamos el notch con el del archivo
    string notchLine;
    if (getline(file, notchLine)) {
        rstripCR(notchLine);
        if (!notchLine.empty()) {
            char n = toupper(notchLine[0]);
            if (n >= 'A' && n <= 'Z') notch = n;
        }
    }

    return Rotor(wiring, 0, notch);
}

Rotor loadRotorSmart(const string& preferredName, const string& fallbackName) {
    // Para evitar problemas por diferencias de mayúsculas/minúsculas según el SO
    Rotor r = loadRotorFromFile(preferredName);
    if (!isValidPermutation(r.wiring)) {
        r = loadRotorFromFile(fallbackName);
    }
    return r;
}