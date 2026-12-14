#pragma once

#include "entidad.h"

// La base de los enemigos. Abstracta: cada enemigo decide con funciones
// virtuales como se mueve (actualizar), si dispara y cuantos puntos vale.
class Enemigo : public Entidad {
private:
    int columnaInicial;

public:
    Enemigo(Vector2D p, int v) : Entidad(p, v) {
        columnaInicial = p.x;
    }

    virtual ~Enemigo() {}

    int getColumnaInicial() const {
        return columnaInicial;
    }

    // Puntos que se suman cuando el enemigo pierde su ultima vida.
    virtual int puntos() const = 0;

    // true si en este cuadro el enemigo dispara.
    virtual bool dispara(int cuadro) const = 0;
};
