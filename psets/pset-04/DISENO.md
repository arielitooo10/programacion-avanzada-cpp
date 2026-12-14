# Decisiones de diseño

## 1. Contenedores de enemigos y proyectiles, y cómo se retiran los destruidos

**Elegí:** `std::vector<std::unique_ptr<Enemigo>>` y `std::vector<std::unique_ptr<Proyectil>>`. Los destruidos no se borran mientras se recorre: las colisiones solo los marcan (vidas en 0) y después, en el paso 6 del cuadro, `std::erase_if` los retira de una vez.

**Descarté:** `std::list`, y borrar con `erase` dentro del `for`. Los elementos se recorren en orden cada cuadro y casi nunca se borra en el medio, así que la localidad de memoria del `vector` pesa más que el borrado barato de la lista. Borrar dentro del ciclo invalida los iteradores y obliga a manejar el índice a mano; marcar primero y retirar después separa "quién murió" de "sacarlo", y mantiene el orden del enunciado.

## 2. Qué protege el mutex de `ColaDeComandos`

**Elegí:** un `std::mutex` con `std::lock_guard` en cada operación (`agregar`, `sacar`, `tamano`). Protege la `std::queue<char>`: `agregar` la modifica desde el hilo del teclado y `sacar` es una secuencia de pasos (¿está vacía?, leer el frente, quitarlo) desde el hilo del juego.

**Sin el mutex:** dos hilos tocarían la misma `std::queue` a la vez, que es una carrera de datos (comportamiento indefinido): teclas perdidas o duplicadas, o un `pop` sobre una cola que otro hilo acaba de vaciar. ThreadSanitizer lo reporta.

**Descarté:** una cola sin candado con `std::atomic` para los índices, porque `std::queue` no es un buffer circular de tamaño fijo y sería más difícil de justificar y de probar.

## 3. Por qué cada dueño de memoria es `unique_ptr`

**Elegí:** `unique_ptr` para enemigos y proyectiles dentro de `Juego`: cada objeto tiene exactamente un dueño (el `vector` de `Juego`), nace y muere con él, y los objetos se usan por referencia o puntero sin dueño. El polimorfismo exige guardarlos por puntero a la base (`Enemigo`, `Proyectil`), y `unique_ptr` libera automáticamente, también al limpiar una oleada. La fábrica devuelve `unique_ptr` y `Juego` lo mueve a su vector.

**Descarté:** `shared_ptr`. Nadie comparte la propiedad de un enemigo ni de un proyectil; usarlo costaría un contador atómico por objeto y ocultaría quién es el dueño. No usé `shared_ptr` en ningún lugar. El único `new[]`/`delete[]` del proyecto está dentro de `Grilla<T>`, que lo envuelve con RAII y movimiento.
