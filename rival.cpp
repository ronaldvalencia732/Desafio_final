#include "rival.h"
#include <QImage>
#include <QColor>
#include <cmath>
#include <stdexcept>

rival::rival(QString tipoRol, float x, float y, float limSup, float limInf, QGraphicsItem *parent)
    : QObject(), QGraphicsPixmapItem(parent),
    EntidadJuego(x, y, (tipoRol == "Arquero") ? 1.6f : 1.2f),
    rol(tipoRol), limiteSuperior(limSup), limiteInferior(limInf) {

    currentFrame = 0;
    centroGuardiaY = (limSup + limInf) / 2.0f;

    rangoVision = 380.0f;
    factorReaccion = 1.2f;

    balonPercibidoX = 400.0f;
    balonPercibidoY = 300.0f;
    balonVelX = 0.0f;
    balonVelY = 0.0f;

    objetivoY = centroGuardiaY;
    accionDecidida = 0;

    golesRecibidosArriba = 0;
    golesRecibidosAbajo = 0;

    if (!spriteSheet.load(":/spritesJuego/jugador_rival.jpeg")) {
        throw std::runtime_error("Excepcion de recurso: No se pudo cargar jugador_rival.jpeg");
    }

    int filaInicial = (rol == "Arquero") ? 3 : 5;
    recortarSprite(filaInicial, 1);
    setPos(posX, posY);
}

void rival::configurarTacticaAgente(float vision, float reaccion) {
    rangoVision = vision;
    factorReaccion = reaccion;
}

void rival::recortarSprite(int row, int col) {
    if (spriteSheet.isNull()) return;

    int frameWidth = spriteSheet.width() / 8;
    int frameHeight = spriteSheet.height() / 7;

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

void rival::percibir(float bx, float by, float bvx, float bvy) {
    balonPercibidoX = bx;
    balonPercibidoY = by;
    balonVelX = bvx;
    balonVelY = bvy;
}

void rival::razonar() {
    float distanciaX = posX - balonPercibidoX;

    if (balonVelX > 0.5f && distanciaX > 0.0f && distanciaX < rangoVision) {
        accionDecidida = 1;
        float pasosEstimados = distanciaX / std::max(balonVelX, 1.0f);
        float yPredicha = balonPercibidoY + (balonVelY * pasosEstimados * 0.65f);
        objetivoY = std::max(limiteSuperior, std::min(limiteInferior, yPredicha));
    } else {
        accionDecidida = 2;
        objetivoY = centroGuardiaY;
    }
}

void rival::actuar() {
    float diferencia = objetivoY - posY;

    if (std::abs(diferencia) > 2.0f) {
        float paso = (diferencia > 0) ? velocidadBase : -velocidadBase;
        if (accionDecidida == 1) paso *= factorReaccion;

        posY += paso;
        if (posY < limiteSuperior) posY = limiteSuperior;
        if (posY > limiteInferior) posY = limiteInferior;
    }

    setPos(posX, posY);

    int fila = (rol == "Arquero") ? 3 : 5;
    currentFrame = 1 + ((currentFrame + 1) % 5);
    recortarSprite(fila, currentFrame);
}

void rival::aprender(float yGol) {
    if (yGol < 300.0f) {
        golesRecibidosArriba++;
    } else {
        golesRecibidosAbajo++;
    }

    if (golesRecibidosArriba > golesRecibidosAbajo) {
        centroGuardiaY = std::max(limiteSuperior + 15.0f, centroGuardiaY - 18.0f);
    } else if (golesRecibidosAbajo > golesRecibidosArriba) {
        centroGuardiaY = std::min(limiteInferior - 15.0f, centroGuardiaY + 18.0f);
    }
}

void rival::actualizar(float factorExterno) {
    Q_UNUSED(factorExterno);
    actuar();
}

void rival::cicloAgente(float bx, float by, float bvx, float bvy) {
    percibir(bx, by, bvx, bvy);
    razonar();
    actuar();
}