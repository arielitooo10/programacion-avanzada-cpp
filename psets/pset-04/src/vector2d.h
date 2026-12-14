#pragma once

#include <ostream>

// Una posicion (columna x, fila y) o un desplazamiento en el campo.
class Vector2D {
public:
    int x;
    int y;

    Vector2D() {
        x = 0;
        y = 0;
    }

    Vector2D(int columna, int fila) {
        x = columna;
        y = fila;
    }

    Vector2D operator+(const Vector2D& otro) const {
        return Vector2D(x + otro.x, y + otro.y);
    }

    bool operator==(const Vector2D& otro) const {
        return x == otro.x && y == otro.y;
    }
};

inline std::ostream& operator<<(std::ostream& salida, const Vector2D& v) {
    salida << "(" << v.x << ", " << v.y << ")";
    return salida;
}
