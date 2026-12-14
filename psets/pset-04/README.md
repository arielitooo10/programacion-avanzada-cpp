# Invasores

Juego de naves para la terminal, en C++20. La lógica (`Juego`) no depende de la terminal; solo `main.cpp` incluye `terminal.h`.

## Cómo compilar

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Con sanitizers (no se combinan entre sí):

```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCON_SANITIZERS=ON && cmake --build build-asan
cmake -S . -B build-tsan -DCMAKE_BUILD_TYPE=Debug -DCON_TSAN=ON && cmake --build build-tsan
```

## Cómo jugar

```bash
./build/invasores
```

| Tecla | Acción |
|---|---|
| `a` / `A` | Mover la nave a la izquierda |
| `d` / `D` | Mover la nave a la derecha |
| espacio | Disparar (cadencia de 5 cuadros) |
| `r` / `R` | Con la partida terminada, empezar otra |
| `q` / `Q` | Salir (imprime las estadísticas de tiempos y el mejor puntaje) |

Hay 3 oleadas (rasos; zigzags y rasos; nodrizas, zigzags y kamikazes) con búnkeres.

## Simulación

```bash
./build/simulacion
```

Un hilo deja 5400 teclas en la `ColaDeComandos` mientras el hilo principal juega 3000 cuadros sin pausa. Imprime `Cuadra` (salida 0) si las teclas enviadas y procesadas son iguales.

## Extensión: el Kamikaze (`K`)

Enemigo nuevo con su propio carácter:

- 2 vidas, 50 puntos, no dispara.
- Baja derecho, una fila cada 20 cuadros; si llega a la fila 19 destruye la nave.
- Se dibuja `K` con sus 2 vidas y `k` después del primer impacto.
- Aparece en la oleada 3.

Para agregarlo, `Juego` no cambió: solo se escribió la clase `Kamikaze` (en `src/enemigos.h`) y se agregó una línea al catálogo de `src/fabrica.h`, que es el único lugar donde un carácter del nivel se convierte en un enemigo. `Nivel` consulta ese mismo catálogo para validar los caracteres.

## Estructura

```
src/    cabeceras del juego, main.cpp, simulacion.cpp y terminal.h (dado)
tests/  pruebas de GoogleTest (37)
```
