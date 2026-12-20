#include "SistemaColisiones.h"

#include <cfloat>

bool SistemaColisiones::hayInterseccion(const FormaColision& primera,
                                        const FormaColision& segunda) const
{
    if (!esValida(primera) || !esValida(segunda))
    {
        return false;
    }

    return primera.obtenerX() < segunda.obtenerX() + segunda.obtenerAncho() &&
           segunda.obtenerX() < primera.obtenerX() + primera.obtenerAncho() &&
           primera.obtenerY() < segunda.obtenerY() + segunda.obtenerAlto() &&
           segunda.obtenerY() < primera.obtenerY() + primera.obtenerAlto();
}

bool SistemaColisiones::estaDentroDe(const FormaColision& forma,
                                     const FormaColision& limites) const
{
    if (!esValida(forma) || !esValida(limites))
    {
        return false;
    }

    return forma.obtenerX() >= limites.obtenerX() && forma.obtenerY() >= limites.obtenerY() &&
           forma.obtenerX() + forma.obtenerAncho() <= limites.obtenerX() + limites.obtenerAncho() &&
           forma.obtenerY() + forma.obtenerAlto() <= limites.obtenerY() + limites.obtenerAlto();
}

bool SistemaColisiones::estaDentroDeRadio(Posicion primera, Posicion segunda, float radio) const
{
    if (!esFinito(primera.obtenerX()) || !esFinito(primera.obtenerY()) ||
        !esFinito(segunda.obtenerX()) || !esFinito(segunda.obtenerY()) ||
        !esFinito(radio) || radio < 0.0f)
    {
        return false;
    }

    const float diferenciaX = primera.obtenerX() - segunda.obtenerX();
    const float diferenciaY = primera.obtenerY() - segunda.obtenerY();
    return diferenciaX * diferenciaX + diferenciaY * diferenciaY <= radio * radio;
}

bool SistemaColisiones::esValida(const FormaColision& forma) const
{
    return esFinito(forma.obtenerX()) && esFinito(forma.obtenerY()) &&
           esFinito(forma.obtenerAncho()) && esFinito(forma.obtenerAlto()) &&
           forma.obtenerAncho() > 0.0f && forma.obtenerAlto() > 0.0f;
}

bool SistemaColisiones::esFinito(float valor) const
{
    return valor >= -FLT_MAX && valor <= FLT_MAX;
}
