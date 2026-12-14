#pragma once

#include "entidad.h"

// Un disparo. El de la nave sube una fila por cuadro y se dibuja '|'; el de un
// enemigo baja una fila por cuadro y se dibuja '!'. Tiene una sola vida: el
// primer impacto lo destruye.
class Proyectil : public Entidad {
private:
    int direccion;
    char simbolo;

public:
    Proyectil(Vector2D origen, bool deLaNave) : Entidad(origen, 1) {
        if (deLaNave) {
            direccion = -1;
            simbolo = '|';
        } else {
            direccion = 1;
            simbolo = '!';
        }
    }

    bool esDeLaNave() const {
        return direccion < 0;
    }

    void actualizar(int) override {
        posicion = posicion + Vector2D(0, direccion);
    }

    void dibujar(Grilla<char>& pantalla) const override {
        ponerSimbolo(pantalla, simbolo);
    }
};
