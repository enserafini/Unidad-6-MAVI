#include "EnemigoNave.h"

EnemigoNave::EnemigoNave()
{
    tex = LoadTexture("Imagenes/avion.png");
    SetTextureFilter(tex, TEXTURE_FILTER_POINT); 

    escala = 1.5f;

    vivo = false;
    posCentro = { 0, 0 };
    vel = { 0, 0 };

    radioCol = (tex.width * escala) * 0.35f;
}

EnemigoNave::~EnemigoNave()
{
    UnloadTexture(tex);
}

void EnemigoNave::Crear(Vector2 start, float speed)
{
    vivo = true;
    posCentro = start;

    vel.x = -speed;
    vel.y = 0.0f;

    radioCol = (tex.width * escala) * 0.35f;
}

void EnemigoNave::Actualizar(float dt)
{
    if (vivo == false)
    {
        return;
    }

    posCentro.x += vel.x * dt;
}

void EnemigoNave::Dibujar()
{
    Vector2 posDraw;

    if (vivo == false)
    {
        return;
    }

    posDraw.x = posCentro.x - (tex.width * escala) * 0.5f;
    posDraw.y = posCentro.y - (tex.height * escala) * 0.5f;

    DrawTextureEx(tex, posDraw, 0.0f, escala, WHITE);
}

bool EnemigoNave::EstaVivo()
{
    return vivo;
}

void EnemigoNave::Matar()
{
    vivo = false;
}

bool EnemigoNave::Colisiona(Vector2 c, float r)
{
    float dx;
    float dy;
    float rr;

    if (vivo == false)
    {
        return false;
    }

    dx = c.x - posCentro.x;
    dy = c.y - posCentro.y;

    rr = r + radioCol;

    if ((dx * dx + dy * dy) <= rr * rr)
    {
        return true;
    }

    return false;
}

bool EnemigoNave::EscapoPantalla(int W)
{
    float derecha;

    if (vivo == false)
    {
        return false;
    }

    derecha = posCentro.x + tex.width * escala;

    if (derecha < 0.0f)
    {
        return true;
    }

    return false;
}
