#pragma once

#include "constantes.h"
#include "enemigo.h"

// 'W': Raso. 1 vida, 10 puntos. Cada 10 cuadros avanza una columna; si esa
// columna queda fuera del campo, en vez de avanzar baja una fila y cambia de
// direccion. Empieza hacia la derecha. Dispara en cada cuadro en que
// (cuadro + columna inicial) es multiplo de 60.
class EnemigoRaso : public Enemigo {
private:
    int direccion;

public:
    explicit EnemigoRaso(Vector2D p) : Enemigo(p, 1) {
        direccion = 1;
    }

    void actualizar(int cuadro) override {
        if (cuadro % 10 != 0) {
            return;
        }
        int siguiente = posicion.x + direccion;
        if (siguiente < 0 || siguiente >= ANCHO_CAMPO) {
            posicion = posicion + Vector2D(0, 1);
            direccion = -direccion;
        } else {
            posicion = Vector2D(siguiente, posicion.y);
        }
    }

    int puntos() const override {
        return 10;
    }

    bool dispara(int cuadro) const override {
        return (cuadro + getColumnaInicial()) % 60 == 0;
    }

    void dibujar(Grilla<char>& pantalla) const override {
        ponerSimbolo(pantalla, 'W');
    }
};

// 'M': Zigzag. 1 vida, 20 puntos, no dispara. Cada 5 cuadros hace una accion:
//  - si ya dio 4 avances seguidos, cambia de direccion y baja una fila (y la
//    cuenta de avances vuelve a 0);
//  - si la columna siguiente queda fuera del campo, cambia de direccion sin
//    avanzar ni bajar (y la cuenta vuelve a 0);
//  - si no, avanza una columna y suma un avance.
class EnemigoZigzag : public Enemigo {
private:
    int direccion;
    int avances;

public:
    explicit EnemigoZigzag(Vector2D p) : Enemigo(p, 1) {
        direccion = 1;
        avances = 0;
    }

    void actualizar(int cuadro) override {
        if (cuadro % 5 != 0) {
            return;
        }
        if (avances == 4) {
            direccion = -direccion;
            posicion = posicion + Vector2D(0, 1);
            avances = 0;
            return;
        }
        int siguiente = posicion.x + direccion;
        if (siguiente < 0 || siguiente >= ANCHO_CAMPO) {
            direccion = -direccion;
            avances = 0;
            return;
        }
        posicion = Vector2D(siguiente, posicion.y);
        avances++;
    }

    int puntos() const override {
        return 20;
    }

    bool dispara(int) const override {
        return false;
    }

    void dibujar(Grilla<char>& pantalla) const override {
        ponerSimbolo(pantalla, 'M');
    }
};

// 'N': Nodriza. 3 vidas, 100 puntos. Cada 3 cuadros avanza una columna; en el
// borde rebota y avanza en la otra direccion. Nunca baja. Dispara cada 15
// cuadros. Se dibuja 'N' con sus 3 vidas y 'n' despues del primer impacto.
class Nodriza : public Enemigo {
private:
    int direccion;

public:
    explicit Nodriza(Vector2D p) : Enemigo(p, 3) {
        direccion = 1;
    }

    void actualizar(int cuadro) override {
        if (cuadro % 3 != 0) {
            return;
        }
        int siguiente = posicion.x + direccion;
        if (siguiente < 0 || siguiente >= ANCHO_CAMPO) {
            direccion = -direccion;
            siguiente = posicion.x + direccion;
        }
        posicion = Vector2D(siguiente, posicion.y);
    }

    int puntos() const override {
        return 100;
    }

    bool dispara(int cuadro) const override {
        return cuadro % 15 == 0;
    }

    void dibujar(Grilla<char>& pantalla) const override {
        if (vidas == 3) {
            ponerSimbolo(pantalla, 'N');
        } else {
            ponerSimbolo(pantalla, 'n');
        }
    }
};

// 'K': Kamikaze (la extension del proyecto). 2 vidas, 50 puntos, no dispara:
// baja derecho, una fila cada 20 cuadros, y si llega a la fila 19 destruye la
// nave. Se dibuja 'K' con sus 2 vidas y 'k' despues del primer impacto.
class Kamikaze : public Enemigo {
public:
    explicit Kamikaze(Vector2D p) : Enemigo(p, 2) {}

    void actualizar(int cuadro) override {
        if (cuadro % 20 == 0) {
            posicion = posicion + Vector2D(0, 1);
        }
    }

    int puntos() const override {
        return 50;
    }

    bool dispara(int) const override {
        return false;
    }

    void dibujar(Grilla<char>& pantalla) const override {
        if (vidas == 2) {
            ponerSimbolo(pantalla, 'K');
        } else {
            ponerSimbolo(pantalla, 'k');
        }
    }
};
