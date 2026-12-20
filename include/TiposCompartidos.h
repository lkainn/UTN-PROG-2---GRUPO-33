#pragma once

class Posicion
{
public:
    Posicion(float x = 0.0f, float y = 0.0f);

    float obtenerX() const;
    float obtenerY() const;
    void establecerX(float x);
    void establecerY(float y);
    void desplazar(float diferenciaX, float diferenciaY);

private:
    float _x;
    float _y;
};

class FormaColision
{
public:
    FormaColision(float x = 0.0f, float y = 0.0f,
                   float ancho = 0.0f, float alto = 0.0f);

    float obtenerX() const;
    float obtenerY() const;
    float obtenerAncho() const;
    float obtenerAlto() const;

private:
    float _x;
    float _y;
    float _ancho;
    float _alto;
};

class Recompensa
{
public:
    Recompensa(int experiencia = 0, int chatarra = 0);

    int obtenerExperiencia() const;
    int obtenerChatarra() const;

private:
    int _experiencia;
    int _chatarra;
};
