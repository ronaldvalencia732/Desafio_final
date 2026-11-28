#include "jugador.h"
#include <QImage>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QRandomGenerator>
#include <cmath>
#include <stdexcept>

jugador::jugador(QString nombreJugador, float startX, float startY, QGraphicsItem *parent)
    : QGraphicsPixmapItem(parent), EntidadJuego(startX, startY, 2.4f), nombre(nombreJugador) {

    caracteristicaActiva = "Normal";
    resistencia = 100.0f;
    currentFrame = 0;

    // Límites por defecto (Niveles 1 y 2)
    minX = 35.0f;
    maxX = 715.0f;
    minY = 20.0f;
    maxY = 525.0f;

    autoVelX = 0.7f;
    autoVelY = 0.5f;
    contadorCambioDir = 0;

    indicadorActivo = new QGraphicsEllipseItem(10, 42, 34, 12, this);
    indicadorActivo->setPen(QPen(Qt::yellow, 2));
    indicadorActivo->setBrush(QBrush(QColor(255, 255, 0, 70)));
    indicadorActivo->setVisible(false);

    if (!spriteSheet.load(":/spritesJuego/jugador_verdolaga.jpeg")) {
        throw std::runtime_error("Excepcion de recurso: No se pudo cargar jugador_verdolaga.jpeg");
    }

    recortarSprite(0, 0);
    setPos(posX, posY);
}

void jugador::setLimitesCancha(float xMin, float xMax, float yMin, float yMax) {
    minX = xMin;
    maxX = xMax;
    minY = yMin;
    maxY = yMax;
}

void jugador::actualizar(float factorExterno) {
    Q_UNUSED(factorExterno);
    moverAutonomo();
}

void jugador::setControlado(bool activo) {
    indicadorActivo->setVisible(activo);
    if (!activo) {
        recortarSprite(0, 0);
    }
}

void jugador::setPosicion(float x, float y) {
    posX = x;
    posY = y;
    setPos(posX, posY);
}

void jugador::recortarSprite(int row, int col) {
    if (spriteSheet.isNull()) return;

    int frameWidth = spriteSheet.width() / 8;
    int frameHeight = spriteSheet.height() / 5;

    QPixmap cropped = spriteSheet.copy(col * frameWidth, row * frameHeight, frameWidth, frameHeight - 2);

    QImage img = cropped.toImage().convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); ++y) {
        for (int x = 0; x < img.width(); ++x) {
            QColor color = img.pixelColor(x, y);
            if (color.red() > 190 && color.green() > 190 && color.blue() > 190 &&
                std::abs(color.red() - color.green()) < 15 &&
                std::abs(color.green() - color.blue()) < 15) {
                img.setPixelColor(x, y, Qt::transparent);
            }
        }
    }

    QPixmap transparente = QPixmap::fromImage(img);
    setPixmap(transparente.scaled(52, 52, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void jugador::mover(float dx, float dy) {
    float magnitud = std::sqrt(dx * dx + dy * dy);
    if (magnitud > 0.0f) {
        dx /= magnitud;
        dy /= magnitud;
    }

    posX += dx * velocidadBase;
    posY += dy * velocidadBase;

    if (posX < minX) posX = minX;
    if (posX > maxX) posX = maxX;
    if (posY < minY) posY = minY;
    if (posY > maxY) posY = maxY;

    setPos(posX, posY);

    if (dx != 0.0f || dy != 0.0f) {
        currentFrame = (currentFrame + 1) % 6;
        recortarSprite(1, currentFrame);
    } else {
        recortarSprite(0, 0);
    }
}

void jugador::moverAutonomo() {
    contadorCambioDir++;
    if (contadorCambioDir > 75) {
        contadorCambioDir = 0;
        int rx = QRandomGenerator::global()->bounded(-1, 2);
        int ry = QRandomGenerator::global()->bounded(-1, 2);
        autoVelX = rx * 0.7f;
        autoVelY = ry * 0.7f;
    }

    posX += autoVelX;
    posY += autoVelY;

    float limiteAutoXMin = minX + 120.0f;
    float limiteAutoXMax = maxX - 50.0f;
    float limiteAutoYMin = minY + 15.0f;
    float limiteAutoYMax = maxY - 15.0f;

    if (posX < limiteAutoXMin) { posX = limiteAutoXMin; autoVelX = std::abs(autoVelX); }
    if (posX > limiteAutoXMax) { posX = limiteAutoXMax; autoVelX = -std::abs(autoVelX); }
    if (posY < limiteAutoYMin) { posY = limiteAutoYMin; autoVelY = std::abs(autoVelY); }
    if (posY > limiteAutoYMax) { posY = limiteAutoYMax; autoVelY = -std::abs(autoVelY); }

    setPos(posX, posY);

    if (autoVelX != 0.0f || autoVelY != 0.0f) {
        currentFrame = (currentFrame + 1) % 6;
        recortarSprite(1, currentFrame);
    } else {
        recortarSprite(0, 0);
    }
}

void jugador::activarHabilidadEspecial(QString habilidad) {
    caracteristicaActiva = habilidad;
    if (habilidad == "Veloz") {
        velocidadBase = 3.6f;
        recortarSprite(4, 0);
    } else if (habilidad == "Arriesgado") {
        recortarSprite(3, 0);
    }
}