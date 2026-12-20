#pragma once

#include "TiposCompartidos.h"

class SistemaColisiones
{
public:
    // Los bordes que solo se tocan no cuentan como impacto.
    bool hayInterseccion(const FormaColision& primera, const FormaColision& segunda) const;
    bool estaDentroDe(const FormaColision& forma, const FormaColision& limites) const;
    bool estaDentroDeRadio(Posicion primera, Posicion segunda, float radio) const;

private:
    bool esValida(const FormaColision& forma) const;
    bool esFinito(float valor) const;
};
