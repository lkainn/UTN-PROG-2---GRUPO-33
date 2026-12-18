#ifndef ARCHIVO_MEJORAS_H
#define ARCHIVO_MEJORAS_H

#include "Jugador.h"

const int CANTIDAD_MEJORAS = 3;

class ArchivoMejoras
{
public:
    int leerCatalogo(Mejora catalogo[]) const;
    bool guardarCatalogo(const Mejora catalogo[], int cantidad) const;
    void crearCatalogoInicial(Mejora catalogo[]) const;

private:
    bool textoTerminado(const char* texto, int capacidad) const;
    bool esMejoraValida(const Mejora& mejora) const;
};

#endif
