#ifndef JUGADOR_H
#define JUGADOR_H

#include <QGraphicsPixmapItem>
#include <QGraphicsEllipseItem>
#include <QPixmap>
#include <QString>
#include "entidadjuego.h"

class jugador : public QGraphicsPixmapItem, public EntidadJuego {
private:
    QString nombre;
    QString caracteristicaActiva;
    float resistencia;

    // Límites dinámicos del césped
    float minX, maxX, minY, maxY;

    QPixmap spriteSheet;
    int currentFrame;

    float autoVelX;
    float autoVelY;
    int contadorCambioDir;

    QGraphicsEllipseItem *indicadorActivo;

    void recortarSprite(int row, int col);

public:
    jugador(QString nombreJugador, float startX = 250, float startY = 280, QGraphicsItem *parent = nullptr);

    void actualizar(float factorExterno = 1.0f) override;
    void setLimitesCancha(float xMin, float xMax, float yMin, float yMax);
    void mover(float dx, float dy);
    void moverAutonomo();
    void setPosicion(float x, float y);
    void setControlado(bool activo);
    void activarHabilidadEspecial(QString habilidad);

    QString getNombre() const { return nombre; }
};

#endif // JUGADOR_H