#ifndef BALON_H
#define BALON_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>

class balon : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT

private:
    float posX, posY, posZ;
    float velX, velY, velZ;

    // Límites del campo y porterías según nivel
    float minX, maxX, minY, maxY;
    float arcoYMin, arcoYMax;

    // Parámetros de los 3 modelos físicos
    float coeficienteFriccion;
    float gravedad;
    bool vientoActivo;
    float amplitudViento;
    float tiempoVuelo;

    QTimer *timerFisica;

public:
    balon(QGraphicsItem *parent = nullptr);

    void patear(float vx, float vy, float vz = 0.0f);
    void reiniciarPosicion(float x, float y);
    void configurarViento(bool activo, float amplitud = 0.25f);
    void configurarLimitesCampo(float xMin, float xMax, float yMin, float yMax, float golYMin, float golYMax);

    float getPosX() const { return posX; }
    float getPosY() const { return posY; }
    float getPosZ() const { return posZ; }
    float getVelX() const { return velX; }
    float getVelY() const { return velY; }

public slots:
    void actualizarFisica();
};

#endif // BALON_H