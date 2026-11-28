#include "balon.h"
#include <QPixmap>
#include <QPainter>
#include <QBrush>
#include <QPen>
#include <cmath>

balon::balon(QGraphicsItem *parent) : QObject(), QGraphicsPixmapItem(parent) {
    posX = 400.0f;
    posY = 300.0f;
    posZ = 0.0f;
    velX = 0.0f;
    velY = 0.0f;
    velZ = 0.0f;

    minX = 42.0f;
    maxX = 742.0f;
    minY = 35.0f;
    maxY = 550.0f;
    arcoYMin = 235.0f;
    arcoYMax = 365.0f;

    coeficienteFriccion = 0.96f;
    gravedad = 0.45f;
    vientoActivo = false;
    amplitudViento = 0.25f;
    tiempoVuelo = 0.0f;

    QPixmap pix(16, 16);
    pix.fill(Qt::transparent);
    QPainter painter(&pix);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(Qt::white));
    painter.setPen(QPen(Qt::black, 2));
    painter.drawEllipse(1, 1, 14, 14);
    painter.setBrush(QBrush(Qt::black));
    painter.drawEllipse(5, 5, 6, 6);
    painter.end();

    setPixmap(pix);
    setTransformOriginPoint(8, 8);
    setPos(posX, posY);

    timerFisica = new QTimer(this);
    connect(timerFisica, &QTimer::timeout, this, &balon::actualizarFisica);
    timerFisica->start(20);
}

void balon::configurarLimitesCampo(float xMin, float xMax, float yMin, float yMax, float golYMin, float golYMax) {
    minX = xMin;
    maxX = xMax;
    minY = yMin;
    maxY = yMax;
    arcoYMin = golYMin;
    arcoYMax = golYMax;
}

void balon::configurarViento(bool activo, float amplitud) {
    vientoActivo = activo;
    amplitudViento = amplitud;
}

void balon::patear(float vx, float vy, float vz) {
    velX = vx;
    velY = vy;
    if (vz > 0.0f) {
        velZ = vz;
    }
    tiempoVuelo = 0.0f;
}

void balon::reiniciarPosicion(float x, float y) {
    posX = x;
    posY = y;
    posZ = 0.0f;
    velX = 0.0f;
    velY = 0.0f;
    velZ = 0.0f;
    setScale(1.0f);
    setPos(posX, posY);
}

void balon::actualizarFisica() {
    if (posZ > 0.0f || velZ != 0.0f) {
        posZ += velZ;
        velZ -= gravedad;

        if (posZ <= 0.0f) {
            posZ = 0.0f;
            if (std::abs(velZ) > 1.8f) {
                velZ = -velZ * 0.55f;
            } else {
                velZ = 0.0f;
            }
        }
        setScale(1.0f + (posZ * 0.015f));
    } else {
        setScale(1.0f);
    }

    if (std::abs(velX) < 0.05f && std::abs(velY) < 0.05f && posZ == 0.0f) {
        velX = 0.0f;
        velY = 0.0f;
        return;
    }

    if (vientoActivo && (std::abs(velX) > 0.5f || std::abs(velY) > 0.5f)) {
        tiempoVuelo += 0.25f;
        velY += amplitudViento * std::sin(tiempoVuelo);
    }

    posX += velX;
    posY += velY;

    float friccionActual = (posZ > 2.0f) ? 0.985f : coeficienteFriccion;
    velX *= friccionActual;
    velY *= friccionActual;

    // Rebotes en líneas laterales del césped
    if (posY <= minY) {
        posY = minY;
        velY = -velY * 0.8f;
    } else if (posY >= maxY) {
        posY = maxY;
        velY = -velY * 0.8f;
    }

    // Rebotes en líneas de fondo (fuera del área de portería)
    if (posX <= minX && (posY < arcoYMin || posY > arcoYMax)) {
        posX = minX;
        velX = -velX * 0.8f;
    } else if (posX >= maxX && (posY < arcoYMin || posY > arcoYMax)) {
        posX = maxX;
        velX = -velX * 0.8f;
    }

    setPos(posX, posY);
}