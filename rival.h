#ifndef RIVAL_H
#define RIVAL_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QString>
#include "entidadjuego.h"

class rival : public QObject, public QGraphicsPixmapItem, public EntidadJuego {
    Q_OBJECT

private:
    QString rol;
    float limiteSuperior;
    float limiteInferior;
    float centroGuardiaY;

    // Parámetros tácticos configurables según dificultad (F1/F2/F3)
    float rangoVision;
    float factorReaccion;

    // 1. Percepción
    float balonPercibidoX;
    float balonPercibidoY;
    float balonVelX;
    float balonVelY;

    // 2. Razonamiento
    float objetivoY;
    int accionDecidida;

    // 4. Memoria de Aprendizaje
    int golesRecibidosArriba;
    int golesRecibidosAbajo;

    QPixmap spriteSheet;
    int currentFrame;

    void recortarSprite(int row, int col);

public:
    rival(QString tipoRol, float x, float y, float limSup, float limInf, QGraphicsItem *parent = nullptr);

    void actualizar(float factorExterno = 1.0f) override;
    void setMultiplicadorVelocidad(float factor) { velocidadBase *= factor; }
    void configurarTacticaAgente(float vision, float reaccion);

    void percibir(float bx, float by, float bvx, float bvy);
    void razonar();
    void actuar();
    void aprender(float yGol);
    void cicloAgente(float bx, float by, float bvx, float bvy);
};

#endif // RIVAL_H