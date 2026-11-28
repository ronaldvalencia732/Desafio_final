#include "nivel.h"
#include <stdexcept>

nivel::nivel(QObject *parent) : QObject(parent) {
    cargarNivel(1);
}

void nivel::cargarNivel(int num) {
    numeroNivel = num;

    if (num == 1) {
        nombreFase = "NIVEL 1: CUARTOS (VS ROSARIO)";
        rivalNombre = "ROS";
        rutaFondo = ":/spritesJuego/cancha.jpeg";
        golesObjetivo = 3;
        tiempoLimite = 90;
        cantidadDefensores = 1;
        multiplicadorVelocidad = 1.0f;
    } else if (num == 2) {
        nombreFase = "NIVEL 2: SEMIFINAL (VS SAO PAULO)";
        rivalNombre = "SAO";
        rutaFondo = ":/spritesJuego/cancha.jpeg";
        golesObjetivo = 2;
        tiempoLimite = 75;
        cantidadDefensores = 2;
        multiplicadorVelocidad = 1.25f;
    } else if (num == 3) {
        nombreFase = "NIVEL 3: GRAN FINAL (VS IDV)";
        rivalNombre = "IDV";
        rutaFondo = ":/spritesJuego/fondo_nivel3.jpg";
        golesObjetivo = 1;
        tiempoLimite = 60;
        cantidadDefensores = 2;
        multiplicadorVelocidad = 1.55f;
    } else {
        throw std::invalid_argument("Numero de nivel invalido: solo se permiten niveles 1, 2 o 3.");
    }
}