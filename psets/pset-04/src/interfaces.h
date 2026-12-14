#pragma once

#include "grilla.h"
#include "vector2d.h"

// Dos interfaces: solo funciones virtuales puras y destructor virtual, sin
// atributos.

// Lo que se puede dibujar en la pantalla.
class Dibujable {
public:
    virtual ~Dibujable() {}
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
};

// Lo que ocupa una celda y puede recibir un impacto.
class Colisionable {
public:
    virtual ~Colisionable() {}
    virtual Vector2D getPosicion() const = 0;
    virtual void recibirImpacto() = 0;
};
