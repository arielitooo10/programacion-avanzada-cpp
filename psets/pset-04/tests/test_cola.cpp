#include <gtest/gtest.h>

#include <thread>

#include "cola_de_comandos.h"

TEST(ColaDeComandosTest, SacarDeUnaColaVaciaDevuelveOptionalVacio) {
    ColaDeComandos cola;
    EXPECT_FALSE(cola.sacar().has_value());
}

TEST(ColaDeComandosTest, MantieneElOrden) {
    ColaDeComandos cola;
    cola.agregar('a');
    cola.agregar('d');
    EXPECT_EQ(cola.sacar(), 'a');
    EXPECT_EQ(cola.sacar(), 'd');
    EXPECT_FALSE(cola.sacar().has_value());
}

TEST(ColaDeComandosTest, DosHilosQueAgreganNoPierdenTeclas) {
    ColaDeComandos cola;
    const int porHilo = 5000;
    std::thread uno([&]() {
        for (int i = 0; i < porHilo; i++) cola.agregar('a');
    });
    std::thread dos([&]() {
        for (int i = 0; i < porHilo; i++) cola.agregar('d');
    });
    uno.join();
    dos.join();
    int a = 0;
    int d = 0;
    while (auto tecla = cola.sacar()) {
        if (*tecla == 'a') a++;
        if (*tecla == 'd') d++;
    }
    EXPECT_EQ(a, porHilo);
    EXPECT_EQ(d, porHilo);
}
