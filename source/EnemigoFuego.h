#pragma once
#include "raylib.h"

class EnemigoFuego
{
private:
    Texture2D tex;
    float escala;

    bool vivo;
    Vector2 posCentro;
    Vector2 vel;

    float gravedad;
    float restitucion;
    float radioCol;

public:
    EnemigoFuego();
    ~EnemigoFuego();

    void Crear(Vector2 start, Vector2 velInicial);
    void Actualizar(float dt, float sueloY);
    void Dibujar();

    bool EstaVivo();
    void Matar();

    bool Colisiona(Vector2 c, float r);
    bool SeFuePantalla(int W, int H);
};
