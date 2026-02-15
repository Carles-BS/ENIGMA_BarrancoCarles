#include "Rotor.h"


Rotor::Rotor(const string& wiring_ini, int position_ini, char notch_ini)
    : wiring(wiring_ini), position(position_ini), notch(notch_ini) {
}

void Rotor::rotate() {
    position = (position + 1) % 26;
}

char Rotor::encode(char c) const {
    int idx = (charToIndex(c) + position) % 26;
    char wired = wiring[idx];
    int result = (charToIndex(wired) - position + 26) % 26;
    return 'A' + result;
}

char Rotor::decode(char c) const {
    int idx = (charToIndex(c) + position) % 26;
    for (int i = 0; i < 26; ++i) {
        if (wiring[i] == 'A' + idx) {
            int result = (i - position + 26) % 26;
            return 'A' + result;
        }
    }
    return c;
}
