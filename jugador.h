#ifndef JUGADOR_H
#define JUGADOR_H

#include <QGraphicsPixmapItem>
#include <QGraphicsEllipseItem>
#include <QPixmap>
#include <QString>

class jugador : public QGraphicsPixmapItem {
private:
    QString nombre;
    float posicionX;
    float posicionY;
    float velocidad;
    QString caracteristicaActiva;
    float resistencia;

    QPixmap spriteSheet;
    int currentFrame;

    // Variables para movimiento autónomo suave cuando no está controlado
    float autoVelX;
    float autoVelY;
    int contadorCambioDir;

    // Indicador visual de quién tiene el control
    QGraphicsEllipseItem *indicadorActivo;

    void recortarSprite(int row, int col);

public:
    jugador(QString nombreJugador, float startX = 250, float startY = 280, QGraphicsItem *parent = nullptr);

    void mover(float dx, float dy);
    void moverAutonomo();
    void setPosicion(float x, float y);
    void setControlado(bool activo);
    void activarHabilidadEspecial(QString habilidad);

    QString getNombre() const { return nombre; }
    float getPosX() const { return posicionX; }
    float getPosY() const { return posicionY; }
};

#endif // JUGADOR_H