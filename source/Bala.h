#pragma once
#include "raylib.h"

class Bala
{
private:
    Texture2D tex;
    float escala;

    bool activa;
    Vector2 posCentro;
    Vector2 vel;

    float gravedad;
    float radioCol;

public:
    Bala();
    ~Bala();

    void Disparar(Vector2 origenCentro, float anguloGrados, float potencia);
    void Actualizar(float dt);
    void Dibujar();

    bool EstaActiva();
    void Desactivar();

    Vector2 GetCentro();
    float GetRadio();
};
