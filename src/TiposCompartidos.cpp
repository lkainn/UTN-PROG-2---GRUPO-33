#include "TiposCompartidos.h"

Posicion::Posicion(float x, float y)
    : _x(x), _y(y)
{
}

float Posicion::obtenerX() const
{
    return _x;
}

float Posicion::obtenerY() const
{
    return _y;
}

void Posicion::establecerX(float x)
{
    _x = x;
}

void Posicion::establecerY(float y)
{
    _y = y;
}

void Posicion::desplazar(float diferenciaX, float diferenciaY)
{
    _x += diferenciaX;
    _y += diferenciaY;
}

FormaColision::FormaColision(float x, float y, float ancho, float alto)
    : _x(x), _y(y), _ancho(ancho), _alto(alto)
{
}

float FormaColision::obtenerX() const
{
    return _x;
}

float FormaColision::obtenerY() const
{
    return _y;
}

float FormaColision::obtenerAncho() const
{
    return _ancho;
}

float FormaColision::obtenerAlto() const
{
    return _alto;
}

Recompensa::Recompensa(int experiencia, int chatarra)
    : _experiencia(experiencia), _chatarra(chatarra)
{
}

int Recompensa::obtenerExperiencia() const
{
    return _experiencia;
}

int Recompensa::obtenerChatarra() const
{
    return _chatarra;
}
