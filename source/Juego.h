#pragma once
#include "raylib.h"

#include "Canon.h"
#include "Bala.h"
#include "EnemigoNave.h"
#include "EnemigoFuego.h"

class Juego
{
private:
    int W;
    int H;
    float sueloY;

    Texture2D fondo;

    Canon canon;

    Bala balas[60];
    EnemigoNave naves[25];
    EnemigoFuego fuegos[25];

    int puntaje;
    int vidas;
    float spawnTimer;

    void SpawnEnemigo();

public:
    Juego();
    ~Juego();

    void Update(float dt);
    void Draw();
};
