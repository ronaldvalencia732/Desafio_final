#include "nivel.h"

nivel::nivel(QObject *parent) : QObject(parent) {
    cargarNivel(1);
}

void nivel::cargarNivel(int num) {
    numeroNivel = num;

    if (numeroNivel == 1) {
        // Nivel 1: 3 jugadores nuestros, 1 defensa rival y 1 portero lentos
        nombreFase = "NIVEL 1: CUARTOS DE FINAL (3-1)";
        rivalNombre = "ROSARIO";
        golesObjetivo = 3;
        tiempoLimite = 45;
        cantidadDefensores = 1;
        multiplicadorVelocidadRival = 1.0f;
        rutaFondo = ":/spritesJuego/cancha.jpeg";
    }
    else if (numeroNivel == 2) {
        // Nivel 2: 2 jugadores nuestros, 2 defensas rivales y 1 portero moderados
        nombreFase = "NIVEL 2: SEMIFINAL (2-1)";
        rivalNombre = "SAO PAULO";
        golesObjetivo = 2;
        tiempoLimite = 50;
        cantidadDefensores = 2;
        multiplicadorVelocidadRival = 1.45f;
        rutaFondo = ":/spritesJuego/cancha.jpeg";
    }
    else {
        // Nivel 3: 1 jugador nuestro solo, 2 defensas rivales y 1 portero veloces
        nombreFase = "NIVEL 3: GRAN FINAL (1-0)";
        rivalNombre = "IND. VALLE";
        golesObjetivo = 1;
        tiempoLimite = 60;
        cantidadDefensores = 2;
        multiplicadorVelocidadRival = 2.3f;
        rutaFondo = ":/spritesJuego/fondo_nivel1.jpeg";
    }
}