#ifndef ARCHIVO_MEJORAS_H
#define ARCHIVO_MEJORAS_H

#include "Jugador.h"

#include <cstdio>
#include <vector>

class ArchivoMejoras
{
public:
    bool guardarCatalogo(const std::vector<Mejora>& catalogo) const;
    std::vector<Mejora> leerCatalogo() const;

private:
    bool obtenerRuta(char* ruta, int capacidad) const;
    bool textoTerminado(const char* texto, int capacidad) const;
    bool esMejoraValida(const Mejora& mejora) const;
    Mejora crearMejora(int id, const char* nombre, int nivelActual,
                       int nivelMaximo, const char* descripcion) const;
    std::vector<Mejora> crearCatalogoInicial() const;
};

#endif
