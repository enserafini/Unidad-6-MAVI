#include "EnemigoFuego.h"
#include <cmath>

EnemigoFuego::EnemigoFuego()
{
    tex = LoadTexture("Imagenes/fire.png");
    SetTextureFilter(tex, TEXTURE_FILTER_POINT); //uso este filtro para no perder calidad de la imagen

    escala = 4.5f;

    vivo = false;
    posCentro = { 0, 0 };
    vel = { 0, 0 };

    gravedad = 900.0f;
    restitucion = 0.65f;

    radioCol = (tex.width * escala) * 0.35f;
}

EnemigoFuego::~EnemigoFuego()
{
    UnloadTexture(tex);
}

void EnemigoFuego::Crear(Vector2 start, Vector2 velInicial)
{
    vivo = true;
    posCentro = start;
    vel = velInicial;

    radioCol = (tex.width * escala) * 0.35f;
}

void EnemigoFuego::Actualizar(float dt, float sueloY)
{
    float bottom;

    if (vivo == false)
    {
        return;
    }

    vel.y += gravedad * dt;

    posCentro.x += vel.x * dt;
    posCentro.y += vel.y * dt;

    bottom = posCentro.y + radioCol;

    if (bottom >= sueloY)
    {
        posCentro.y = sueloY - radioCol;

        vel.y = -vel.y * restitucion;

        if (fabsf(vel.y) < 90.0f)
        {
            vel.y = 0.0f;
        }
    }
}

void EnemigoFuego::Dibujar()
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

bool EnemigoFuego::EstaVivo()
{
    return vivo;
}

void EnemigoFuego::Matar()
{
    vivo = false;
}

bool EnemigoFuego::Colisiona(Vector2 c, float r)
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

bool EnemigoFuego::SeFuePantalla(int W, int H)
{
    if (vivo == false)
    {
        return false;
    }

    if (posCentro.y > H + 300) return true;
    if (posCentro.x < -300) return true;
    if (posCentro.x > W + 300) return true;

    return false;
}
