#pragma once

#include <SFML/Graphics.hpp>
#include "TiposCompartidos.h"

class Escenario
{
public:
    Escenario();

    void dibujar(sf::RenderTarget& destino) const;
    void actualizar(Posicion posicionJugador);
    const sf::View& obtenerVista() const;
    FormaColision obtenerAreaVisible() const;
    bool fondoDisponible() const;

private:
    sf::Texture _texturaSuelo;
    sf::View _vista;
    bool _fondoDisponible;

    bool cargarSuelo(const char* ruta);
    float calcularInicioBaldosa(float coordenada, float medida) const;
};
