#include "Canon.h"
#include <cmath>

Canon::Canon()
{
    tex = LoadTexture("Imagenes/cannon.png");
    SetTextureFilter(tex, TEXTURE_FILTER_POINT);

    pos = { 170.0f, 900.0f };
    escala = 0.6f;

    origenLocal = { 70.0f, 120.0f };

    anguloGrados = 35.0f;
    potencia = 700.0f;

    anguloMin = 5.0f;
    anguloMax = 85.0f;

    velAngulo = 90.0f;
    velPotencia = 700.0f;
}

Canon::~Canon()
{
    UnloadTexture(tex);
}

void Canon::SetPos(Vector2 p)
{
    pos = p;
}

void Canon::Actualizar(float dt)
{
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
    {
        anguloGrados += velAngulo * dt;
    }

    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
    {
        anguloGrados -= velAngulo * dt;
    }

    if (anguloGrados < anguloMin)
    {
        anguloGrados = anguloMin;
    }

    if (anguloGrados > anguloMax)
    {
        anguloGrados = anguloMax;
    }

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
    {
        potencia += velPotencia * dt;
    }

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
    {
        potencia -= velPotencia * dt;
    }

    if (potencia < 250.0f)
    {
        potencia = 250.0f;
    }

    if (potencia > 1200.0f)
    {
        potencia = 1200.0f;
    }
}

void Canon::Dibujar()
{
    Rectangle src;
    Rectangle dst;
    Vector2 origin;
    float rot;

    src.x = 0.0f;
    src.y = 0.0f;
    src.width = (float)tex.width;
    src.height = (float)tex.height;

    dst.x = pos.x;
    dst.y = pos.y;
    dst.width = tex.width * escala;
    dst.height = tex.height * escala;

    origin.x = origenLocal.x * escala;
    origin.y = origenLocal.y * escala;

    rot = 90.0f - anguloGrados;

    DrawTexturePro(tex, src, dst, origin, rot, WHITE);
}

float Canon::GetAngulo()
{
    return anguloGrados;
}

float Canon::GetPotencia()
{
    return potencia;
}

Vector2 Canon::GetBoca()
{
    float a;
    Vector2 dir;
    float largo;
    Vector2 boca;

    a = anguloGrados * DEG2RAD;

    dir.x = cosf(a);
    dir.y = -sinf(a);

    largo = (tex.height - origenLocal.y - 10.0f) * escala;

    boca.x = pos.x + dir.x * largo;
    boca.y = pos.y + dir.y * largo;

    return boca;
}
