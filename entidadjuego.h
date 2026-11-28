#ifndef ENTIDADJUEGO_H
#define ENTIDADJUEGO_H

class EntidadJuego {
protected:
    float posX;
    float posY;
    float velocidadBase;

public:
    EntidadJuego(float x, float y, float vel);
    virtual ~EntidadJuego() {}

    virtual void actualizar(float factorExterno = 1.0f) = 0;

    float getPosX() const { return posX; }
    float getPosY() const { return posY; }
    void setCoordenadas(float x, float y) { posX = x; posY = y; }
};

#endif // ENTIDADJUEGO_H