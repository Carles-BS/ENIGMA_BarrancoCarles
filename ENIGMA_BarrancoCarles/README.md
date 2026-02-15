# ENIGMA-BarrancoCarles

Projecte en C++ que simula una **màquina ENIGMA simplificada** amb 3 rotors, seguint l’enunciat de la pràctica:
- Xifrat: pas **cap endavant** per Rotor1 → Rotor2 → Rotor3.
- Desxifrat: pas **invers** per Rotor3 → Rotor2 → Rotor1 (cablejat invers).
- Avanç (stepping) dels rotors tipus “odòmetre” amb **notch**.
- Gestió de fitxers d’entrada/sortida (`Missatge.txt`, `xifrat.txt`, `desxifrat.txt`) i edició dels rotors.

---

## Estructura del projecte

- `main.cpp`  
  Menú principal i interacció amb l’usuari. Gestiona lectura de finestra/posicions, missatge i escriptura de fitxers.

- `enigma.h / enigma.cpp`  
  Lògica principal de xifrat/desxifrat i utilitats específiques del sistema ENIGMA:
  - `encodeMessage(...)`
  - `decodeMessage(...)`
  - validació de permutacions
  - guardat de rotors
  - format de sortida en grups de 5
  - càrrega de rotors des de fitxer

- `Rotor.h / Rotor.cpp`  
  Implementació del rotor:
  - `rotate()`
  - `encode(char)`
  - `decode(char)`

- `Utils.h / Utils.cpp`  
  Funcions auxiliars:
  - conversió lletra ↔ índex
  - neteja/normalització de missatges
  - utilitats d’entrada/sortida (menú, etc.)

- Fitxers de rotor:
  - `Rotor1.txt`
  - `Rotor2.txt`
  - `Rotor3.txt`  
  Cada fitxer conté:
  1. Una permutació de 26 lletres `A-Z` (sense repetir).
  2. (Opcional) una lletra `A-Z` com a **notch**.

---

## Ús del programa

En iniciar apareix el menú:

1. **Xifrar missatge**  
   - Demana la finestra / posicions inicials (3 lletres).
   - Demana el missatge per consola.
   - Desa:
     - `Missatge.txt` → missatge normalitzat (només lletres `A-Z`).
     - `xifrat.txt` → missatge xifrat en grups de 5.

2. **Desxifrar missatge**  
   - Demana la mateixa finestra usada en el xifrat.
   - Demana el text xifrat (pot contenir espais).
   - Desa:
     - `desxifrat.txt` → només lletres `A-Z` (sense espais).

3. **Editar rotors**  
   - Selecciones el rotor (1/2/3).
   - Introdueixes una permutació vàlida de 26 lletres `A-Z`.
   - Es valida i es desa al fitxer del rotor corresponent.

4. **Sortir**  
   Finalitza el programa.

---

## Fitxers de sortida

- `Missatge.txt`  
  Missatge original normalitzat (només `A-Z`).

- `xifrat.txt`  
  Text xifrat agrupat en blocs de 5 caràcters (separats per espais).

- `desxifrat.txt`  
  Text desxifrat sense espais ni símbols (només `A-Z`).

---

## Notes tècniques

- La validació del rotor comprova que el cablejat sigui una **permutació** de `A-Z` sense repeticions.
- Qualsevol caràcter no alfabètic del missatge s’elimina (es treballa només amb lletres).
- Si el fitxer del rotor té salts de línia de Windows (`CRLF`), es gestiona correctament.

---
