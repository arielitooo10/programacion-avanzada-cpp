#pragma once

#include "terminal.h"

// RAII del modo crudo: el constructor lo activa y el destructor restaura la
// terminal, tambien si una excepcion atraviesa el bloque donde vive. Solo lo
// incluye main.cpp. No se copia: dos dueños restaurarian dos veces.
class ModoTerminal {
public:
    ModoTerminal() {
        activarModoCrudo();
    }

    ~ModoTerminal() {
        restaurarTerminal();
    }

    ModoTerminal(const ModoTerminal&) = delete;
    ModoTerminal& operator=(const ModoTerminal&) = delete;
};
