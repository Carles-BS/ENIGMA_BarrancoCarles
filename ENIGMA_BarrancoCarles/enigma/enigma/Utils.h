#pragma once

#include <iostream>
#include <cctype>
#include <fstream>
#include <limits>
#include <algorithm>
using namespace std;

/*
    FUNCIONES AUXILIARES
*/

// Pre: 'A' <= c && c <= 'Z'
// Post: Retorna el índice entre 0...25 de c
int charToIndex(char c);

// Pre: 0 <= index <= 25
// Post: Te devuelve el caracter entre 'A'...'Z' correspondiente al índice
char indexToChar(int index);

// Funcion necesaria para la gestión de la entrada con getline, usada en otras funciones del programa
void rstripCR(string& s);

/*
    FUNCIONES GENÉRICAS
*/

// Pre: -
// Post: Se devuelve el subíndice en orden alfabético empezando por a=0, y asi succesivamente hasta la z, si c no es válido devuelve -1
int letraAIndice(char c);

// Pre: msg es un string válido sin espacios
// Post: Devuelve un string que contiene todos los 'a'<c<'z' y 'A'<x<'Z' originales de msg en mayusculas
string prepararMensaje(const string& msg);

// Pre: -
// Post: Se actualizan los valores de pos1, pos2 y pos3 con las 3 letras de posicion inicial de los rotores. Sale del programa si las letras introducidas no son validas
void pedirPosicionesIniciales(int& pos1, int& pos2, int& pos3);

// Pre: -
// Post: Saca por el canal estandar de salida la "interfaz gráfica" de programa
void mostrarMenu();

// Pre: content y filename no son strings vacios
// Post: Retorna true si se ha creado el fichero con el contenido de "content" y nombre "filename" correctamente. False si ha habido error
bool saveTextFile(const string& filename, const string& content);