#include "Juego.h"

Juego::Juego()
{
    W = GetScreenWidth();
    H = GetScreenHeight();

    sueloY = (float)H - 60.0f;

    puntaje = 0;
    vidas = 7;
    spawnTimer = 0.0f;

    fondo = LoadTexture("Imagenes/background.png");
    SetTextureFilter(fondo, TEXTURE_FILTER_POINT);

    canon.SetPos({ 170.0f, sueloY });
}

Juego::~Juego()
{
    UnloadTexture(fondo);
}

void Juego::SpawnEnemigo()
{
    int tipo;

    tipo = GetRandomValue(0, 1);

    if (tipo == 0)
    {
        int i;

        for (i = 0; i < 25; i++)
        {
            if (naves[i].EstaVivo() == false)
            {
                float y;
                float speed;

                y = (float)GetRandomValue((int)(sueloY - 420), (int)(sueloY - 140));
                speed = (float)GetRandomValue(220, 520);

                naves[i].Crear({ (float)W + 100.0f, y }, speed);
                break;
            }
        }
    }
    else
    {
        int i;

        for (i = 0; i < 25; i++)
        {
            if (fuegos[i].EstaVivo() == false)
            {
                float x;
                float vx;
                float vy;

                x = (float)GetRandomValue(W / 2, W - 120);
                vx = (float)GetRandomValue(-180, -60);
                vy = (float)GetRandomValue(-40, 80);

                fuegos[i].Crear({ x, -60.0f }, { vx, vy });
                break;
            }
        }
    }
}

void Juego::Update(float dt)
{
    int i;
    int j;

    if (vidas <= 0)
    {
        return;
    }

    canon.Actualizar(dt);

    if (IsKeyPressed(KEY_SPACE))
    {
        for (i = 0; i < 60; i++)
        {
            if (balas[i].EstaActiva() == false)
            {
                balas[i].Disparar(canon.GetBoca(), canon.GetAngulo(), canon.GetPotencia());
                break;
            }
        }
    }


    for (i = 0; i < 60; i++)
    {
        if (balas[i].EstaActiva() == true)
        {
            Vector2 p;

            balas[i].Actualizar(dt);

            p = balas[i].GetCentro();

            if (p.x < -200 || p.x > W + 200 || p.y < -200 || p.y > H + 400)
            {
                balas[i].Desactivar();
            }
        }
    }

    spawnTimer += dt;

    if (spawnTimer >= 1.2f)
    {
        spawnTimer = 0.0f;
        SpawnEnemigo();
    }


    for (i = 0; i < 25; i++)
    {
        naves[i].Actualizar(dt);
    }

    for (i = 0; i < 25; i++)
    {
        fuegos[i].Actualizar(dt, sueloY);
    }

    //colisiones
    for (i = 0; i < 60; i++)
    {
        if (balas[i].EstaActiva() == false)
        {
            continue;
        }


        for (j = 0; j < 25; j++)
        {
            if (naves[j].EstaVivo() == true)
            {
                if (naves[j].Colisiona(balas[i].GetCentro(), balas[i].GetRadio()) == true)
                {
                    naves[j].Matar();
                    balas[i].Desactivar();
                    puntaje += 10;
                    break;
                }
            }
        }

        if (balas[i].EstaActiva() == false)
        {
            continue;
        }

 
        for (j = 0; j < 25; j++)
        {
            if (fuegos[j].EstaVivo() == true)
            {
                if (fuegos[j].Colisiona(balas[i].GetCentro(), balas[i].GetRadio()) == true)
                {
                    fuegos[j].Matar();
                    balas[i].Desactivar();
                    puntaje += 10;
                    break;
                }
            }
        }
    }


    for (i = 0; i < 25; i++)
    {
        if (naves[i].EstaVivo() == true)
        {
            if (naves[i].EscapoPantalla(W) == true)
            {
                naves[i].Matar();
                vidas--;
            }
        }
    }

    for (i = 0; i < 25; i++)
    {
        if (fuegos[i].EstaVivo() == true)
        {
            if (fuegos[i].SeFuePantalla(W, H) == true)
            {
                fuegos[i].Matar();
            }
        }
    }
}

void Juego::Draw()
{
    int i;

    BeginDrawing();
    ClearBackground(BLACK);

    // fondo
    DrawTexturePro(
        fondo,
        { 0, 0, (float)fondo.width, (float)fondo.height },
        { 0, 0, (float)W, (float)H },
        { 0, 0 },
        0.0f,
        WHITE
    );

    // suelo
    DrawRectangle(0, (int)sueloY, W, H, BLACK );
    DrawLine(0, (int)sueloY, W, (int)sueloY, DARKGRAY);

    // sprites
    canon.Dibujar();

    for (i = 0; i < 60; i++)
    {
        balas[i].Dibujar();
    }

    for (i = 0; i < 25; i++)
    {
        naves[i].Dibujar();
    }

    for (i = 0; i < 25; i++)
    {
        fuegos[i].Dibujar();
    }

    // hud
    {
        int x;
        int y;
        int font;

        x = 15;
        y = 15;
        font = 20;

        DrawText(TextFormat("Angulo: %d", (int)canon.GetAngulo()), x, y, font, RAYWHITE);
        DrawText(TextFormat("Potencia: %d", (int)canon.GetPotencia()), x, y + 24, font, RAYWHITE);
        DrawText(TextFormat("Puntaje: %d", puntaje), x, y + 48, font, RAYWHITE);
        DrawText(TextFormat("Vidas: %d", vidas), x, y + 72, font, RAYWHITE);

        DrawText("W/S o Arriba/Abajo = Angulo", x, y + 105, 18, RAYWHITE);
        DrawText("A/D o Izq/Der = Potencia", x, y + 127, 18, RAYWHITE);
        DrawText("SPACE = Disparar", x, y + 149, 18, RAYWHITE);
    }

    EndDrawing();
}
