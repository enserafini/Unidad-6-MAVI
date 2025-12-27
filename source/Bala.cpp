#include "Bala.h"
#include <cmath>

Bala::Bala()
{
    tex = LoadTexture("Imagenes/balarda.png");
    SetTextureFilter(tex, TEXTURE_FILTER_POINT);

    escala = 1.0f;

    activa = false;
    posCentro = { 0, 0 };
    vel = { 0, 0 };

    gravedad = 1200.0f;
    radioCol = (tex.width * escala) * 0.35f;
}

Bala::~Bala()
{
    UnloadTexture(tex);
}

void Bala::Disparar(Vector2 origenCentro, float anguloGrados, float potencia)
{
    float a;

    activa = true;
    posCentro = origenCentro;

    a = anguloGrados * DEG2RAD;

    vel.x = cosf(a) * potencia;
    vel.y = -sinf(a) * potencia;
}

void Bala::Actualizar(float dt)
{
    if (activa == false)
    {
        return;
    }

    vel.y += gravedad * dt;

    posCentro.x += vel.x * dt;
    posCentro.y += vel.y * dt;
}

void Bala::Dibujar()
{
    Vector2 posDraw;

    if (activa == false)
    {
        return;
    }

    posDraw.x = posCentro.x - (tex.width * escala) * 0.5f;
    posDraw.y = posCentro.y - (tex.height * escala) * 0.5f;

    DrawTextureEx(tex, posDraw, 0.0f, escala, WHITE);
}

bool Bala::EstaActiva()
{
    return activa;
}

void Bala::Desactivar()
{
    activa = false;
}

Vector2 Bala::GetCentro()
{
    return posCentro;
}

float Bala::GetRadio()
{
    return radioCol;
}
