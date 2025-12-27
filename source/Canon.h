#pragma once
#include "raylib.h"

class Canon
{
private:
    Texture2D tex;

    Vector2 pos;
    float escala;

    Vector2 origenLocal;

    float anguloGrados;
    float potencia;

    float anguloMin;
    float anguloMax;

    float velAngulo;
    float velPotencia;

public:
    Canon();
    ~Canon();

    void SetPos(Vector2 p);

    void Actualizar(float dt);
    void Dibujar();

    float GetAngulo();
    float GetPotencia();

    Vector2 GetBoca();
};
