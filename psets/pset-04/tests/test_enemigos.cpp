#include <gtest/gtest.h>

#include "enemigos.h"

TEST(EnemigoRasoTest, AvanzaCadaDiezCuadros) {
    EnemigoRaso raso(Vector2D(10, 5));
    raso.actualizar(9);
    EXPECT_EQ(raso.getPosicion(), Vector2D(10, 5));
    raso.actualizar(10);
    EXPECT_EQ(raso.getPosicion(), Vector2D(11, 5));
}

TEST(EnemigoRasoTest, EnElBordeBajaYCambiaDeDireccion) {
    EnemigoRaso raso(Vector2D(59, 5));
    raso.actualizar(10);
    EXPECT_EQ(raso.getPosicion(), Vector2D(59, 6));
    raso.actualizar(20);
    EXPECT_EQ(raso.getPosicion(), Vector2D(58, 6));
}

TEST(EnemigoRasoTest, DisparaSegunColumnaInicial) {
    EnemigoRaso raso(Vector2D(30, 5));
    EXPECT_TRUE(raso.dispara(30));
    EXPECT_FALSE(raso.dispara(31));
    EXPECT_EQ(raso.puntos(), 10);
}

TEST(EnemigoZigzagTest, DespuesDeCuatroAvancesBajaYCambia) {
    EnemigoZigzag zig(Vector2D(10, 5));
    for (int cuadro = 5; cuadro <= 20; cuadro += 5) {
        zig.actualizar(cuadro);
    }
    EXPECT_EQ(zig.getPosicion(), Vector2D(14, 5));
    zig.actualizar(25);
    EXPECT_EQ(zig.getPosicion(), Vector2D(14, 6));
    zig.actualizar(30);
    EXPECT_EQ(zig.getPosicion(), Vector2D(13, 6));
}

TEST(EnemigoZigzagTest, EnElBordeCambiaSinAvanzarNiBajar) {
    EnemigoZigzag zig(Vector2D(59, 5));
    zig.actualizar(5);
    EXPECT_EQ(zig.getPosicion(), Vector2D(59, 5));
    zig.actualizar(10);
    EXPECT_EQ(zig.getPosicion(), Vector2D(58, 5));
    EXPECT_FALSE(zig.dispara(15));
    EXPECT_EQ(zig.puntos(), 20);
}

TEST(NodrizaTest, RebotaEnElBordeYNuncaBaja) {
    Nodriza nodriza(Vector2D(58, 3));
    nodriza.actualizar(3);
    EXPECT_EQ(nodriza.getPosicion(), Vector2D(59, 3));
    nodriza.actualizar(6);
    EXPECT_EQ(nodriza.getPosicion(), Vector2D(58, 3));
    nodriza.actualizar(9);
    EXPECT_EQ(nodriza.getPosicion(), Vector2D(57, 3));
}

TEST(NodrizaTest, TresVidasYSeDibujaNyLuegon) {
    Nodriza nodriza(Vector2D(5, 3));
    Grilla<char> pantalla(60, 20);
    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(5, 3), 'N');
    nodriza.recibirImpacto();
    nodriza.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(5, 3), 'n');
    nodriza.recibirImpacto();
    EXPECT_FALSE(nodriza.estaDestruida());
    nodriza.recibirImpacto();
    EXPECT_TRUE(nodriza.estaDestruida());
    EXPECT_EQ(nodriza.puntos(), 100);
    EXPECT_TRUE(nodriza.dispara(15));
    EXPECT_FALSE(nodriza.dispara(16));
}

TEST(KamikazeTest, BajaCadaVeinteCuadros) {
    Kamikaze k(Vector2D(10, 4));
    k.actualizar(19);
    EXPECT_EQ(k.getPosicion(), Vector2D(10, 4));
    k.actualizar(20);
    EXPECT_EQ(k.getPosicion(), Vector2D(10, 5));
}
