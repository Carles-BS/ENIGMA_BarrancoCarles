#include "Utils.h"

/*
    FUNCIONES AUXILIARES
*/

int charToIndex(char c) {
    return c - 'A';
}

char indexToChar(int index) {
    return 'A' + index;
}

void rstripCR(string& s) {
    // Handles Windows CRLF endings (\r before \n).
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
}

/*
    FUNCIONES GENÉRICAS
*/

int letraAIndice(char c) {
    if (c >= 'A' and c <= 'Z') return c - 'A';
    if (c >= 'a' and c <= 'z') return c - 'a';
    return -1;
}

string prepararMensaje(const string& msg) {
    string resultado;
    string aux = msg;
    for (int i = 0; i < msg.length(); ++i) {
        char c = toupper(aux[i]);
        if (c >= 'A' && c <= 'Z') resultado += c;
    }

    return resultado;
}

void pedirPosicionesIniciales(int& pos1, int& pos2, int& pos3) {
    string entrada;
    bool valido = false;

    while (!valido) {
        cout << "Introduce las 3 letras de posicion inicial de los rotores (Ejemplo, se aceptan minusculas: A C B): ";

        // Gestion de la entrada de las posiciones iniciales de los rotores, transformando todas las minusculas en mayusculas y comprovando que el input sea valido
        char auxp1, auxp2, auxp3;
        cin >> auxp1 >> auxp2 >> auxp3;
        if ((auxp1 >= 'A' and auxp1 <= 'Z') or (auxp1 >= 'a' and auxp1 <= 'z')) {
            if (auxp1 >= 'a' and auxp1 <= 'z') auxp1 = toupper(auxp1);
        }
        if ((auxp2 >= 'A' and auxp2 <= 'Z') or (auxp2 >= 'a' and auxp2 <= 'z')) {
            if (auxp2 >= 'a' and auxp2 <= 'z') auxp2 = toupper(auxp2);
        }
        if ((auxp3 >= 'A' and auxp3 <= 'Z') or (auxp3 >= 'a' and auxp3 <= 'z')) {
            if (auxp3 >= 'a' and auxp3 <= 'z') auxp3 = toupper(auxp3);
        }

        // Cogemos el índice de las letras para los rotores y los asignamos a pos1, pos2 y pos3
        pos1 = letraAIndice(auxp1);
        pos2 = letraAIndice(auxp2);
        pos3 = letraAIndice(auxp3);

        valido = true;
    }
}

void mostrarMenu() {
    cout << "\n==== MAQUINA ENIGMA ====\n";
    cout << "1. Cifrar mensaje\n";
    cout << "2. Descifrar mensaje\n";
    cout << "3. Editar rotors\n";
    cout << "4. Salir\n";
    cout << "Selecciona una opcion: ";
}

bool saveTextFile(const string& filename, const string& content) {
    ofstream out(filename, ios::trunc);
    if (!out.is_open()) return false;
    out << content;
    return true;
}
