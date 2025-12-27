#pragma once
#include "raylib.h"

class EnemigoNave
{
private:
    Texture2D tex;
    float escala;

    bool vivo;
    Vector2 posCentro;
    Vector2 vel;

    float radioCol;

public:
    EnemigoNave();
    ~EnemigoNave();

    void Crear(Vector2 start, float speed);
    void Actualizar(float dt);
    void Dibujar();

    bool EstaVivo();
    void Matar();

    bool Colisiona(Vector2 c, float r);
    bool EscapoPantalla(int W);
};
