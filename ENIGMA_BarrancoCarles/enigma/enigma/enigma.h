#pragma once

#include "Rotor.h"
#include "Utils.h"
using namespace std;

extern string reflector;

// Pre: -
// Post: Devuelve true si el wiring es una permutacion válida, false si no lo es
bool isValidPermutation(const string& wiring);

// Pre: filename, wiring y notch no son strings vacios. filename es un string válido
// Post: Guardamos el wiring y el notch en un fichero con nombre válido
bool saveRotorToFile(const string& filename, const string& wiring, char notch);

// Pre: 'A' <= c && c <= 'Z'
// Post: Devolvemos el caracter ubicado en el indice de c como subindex de reflextor
char reflejar(char c);

// Pre: notch es una letra mayúscula entre 'A' y 'Z' y position está en el rango [0, 25] 
// Post: True si corresponde el indice del notch con position, false si no es asi
bool rotorNotchTriggered(char notch, int position);

// Pre: mensaje != null y validad previamente con prepararMensaje(), r1, r2 y r3 son rotores correctamente inicializados
// Post: Devuelve un string con la codificacion del texto de mensaje
string encodeMessage(const string& missatge, Rotor& r1, Rotor& r2, Rotor& r3);

// Pre: mensaje está en mayúsculas A–Z y los 3 rotores tienen cableado válido y posición inicial definida 
// Post: Devuelve el texto descifrado aplicando el avance de rotores y el recorrido inverso (r3→r2→r1), y deja los rotores avanzados tras procesar el mensaje.
string decodeMessage(const string& missatge, Rotor& r1, Rotor& r2, Rotor& r3);

// Pre: missatge es un string que solamente contiene letras mayusculas
// Post: Devuelve una nueva cadena igual a missatge pero insertando un espacio después de cada 5 caracteres (por ejemplo, tras 5, 10, 15…), manteniendo el orden original
string prepareMessageToSaveOnFile(const string& missatge);

// Pre: nombreArchivo y mensaje son strings no nulos. nombreArchivo hace referencia a un archivo .txt existente cuyo nombre es su contenido
// Post: Se imprime por el canal de salida estandar el contenido de mensaje referenciando a nombreArchivo, también impreso por el mismo canal
void mostrarMensaje(const string& nombreArchivo, const string& mensaje);

// Pre: filename corresponde con un archivo .txt cuyo contenido hace referencia a la informacion de un rotor
// Post: Devuelve el rotor con todos los parámetros cargados del archivo cuyo nombre es "filename".txt
Rotor loadRotorFromFile(const string& filename);

// Pre: Existen dos nombres de archivo posibles para el rotor (uno preferido y otro alternativo) y se espera que al menos uno contenga un cableado válido.
// Post: Devuelve un Rotor cargado del archivo preferido si es válido; si no, lo carga del archivo alternativo.
Rotor loadRotorSmart(const string& preferredName, const string& fallbackName);
