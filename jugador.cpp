#include "jugador.h"
#include <QImage>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QRandomGenerator>
#include <cmath>

jugador::jugador(QString nombreJugador, float startX, float startY, QGraphicsItem *parent)
    : QGraphicsPixmapItem(parent), nombre(nombreJugador) {

    posicionX = startX;
    posicionY = startY;
    velocidad = 2.4f; // Velocidad moderada para equilibrar el juego y fomentar los pases
    caracteristicaActiva = "Normal";
    resistencia = 100.0f;
    currentFrame = 0;

    autoVelX = 0.7f;
    autoVelY = 0.5f;
    contadorCambioDir = 0;

    // Aro amarillo debajo de los pies para identificar al jugador controlado
    indicadorActivo = new QGraphicsEllipseItem(10, 42, 34, 12, this);
    indicadorActivo->setPen(QPen(Qt::yellow, 2));
    indicadorActivo->setBrush(QBrush(QColor(255, 255, 0, 70)));
    indicadorActivo->setVisible(false);

    spriteSheet.load(":/spritesJuego/jugador_verdolaga.jpeg");
    recortarSprite(0, 0);
    setPos(posicionX, posicionY);
}

void jugador::setControlado(bool activo) {
    indicadorActivo->setVisible(activo);
    if (!activo) {
        recortarSprite(0, 0);
    }
}

void jugador::setPosicion(float x, float y) {
    posicionX = x;
    posicionY = y;
    setPos(posicionX, posicionY);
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
    setPixmap(transparente.scaled(55, 55, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void jugador::mover(float dx, float dy) {
    // Normalizar movimiento diagonal para que no corra más rápido en diagonal
    float magnitud = std::sqrt(dx * dx + dy * dy);
    if (magnitud > 0.0f) {
        dx /= magnitud;
        dy /= magnitud;
    }

    posicionX += dx * velocidad;
    posicionY += dy * velocidad;

    // Mantener dentro de los límites de la cancha
    if (posicionX < 35) posicionX = 35;
    if (posicionX > 715) posicionX = 715;
    if (posicionY < 20) posicionY = 20;
    if (posicionY > 525) posicionY = 525;

    setPos(posicionX, posicionY);

    if (dx != 0.0f || dy != 0.0f) {
        currentFrame = (currentFrame + 1) % 6;
        recortarSprite(1, currentFrame);
    } else {
        recortarSprite(0, 0);
    }
}

void jugador::moverAutonomo() {
    contadorCambioDir++;
    if (contadorCambioDir > 75) { // Cambia suavemente de rumbo cada ~1.5 segundos
        contadorCambioDir = 0;
        int rx = QRandomGenerator::global()->bounded(-1, 2); // -1, 0 o 1
        int ry = QRandomGenerator::global()->bounded(-1, 2);
        autoVelX = rx * 0.7f;
        autoVelY = ry * 0.7f;
    }

    posicionX += autoVelX;
    posicionY += autoVelY;

    // Mantener a los compañeros desplegados en campo rival/medio sin salirse
    if (posicionX < 180) { posicionX = 180; autoVelX = std::abs(autoVelX); }
    if (posicionX > 660) { posicionX = 660; autoVelX = -std::abs(autoVelX); }
    if (posicionY < 50)  { posicionY = 50;  autoVelY = std::abs(autoVelY); }
    if (posicionY > 500) { posicionY = 500; autoVelY = -std::abs(autoVelY); }

    setPos(posicionX, posicionY);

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
        velocidad = 3.6f; // Incremento moderado al activar modo Veloz
        recortarSprite(4, 0);
    } else if (habilidad == "Arriesgado") {
        recortarSprite(3, 0);
    }
}