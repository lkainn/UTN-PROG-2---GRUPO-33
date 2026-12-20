#pragma once

#include "TiposCompartidos.h"
#include <SFML/Graphics.hpp>

class AspectoArmas
{
public:
    AspectoArmas(const char* carpeta = "recursos/armas");
    void dibujar(sf::RenderTarget& destino, Posicion centroJugador,
                 float angulo, bool metralleta) const;
    void dibujar(sf::RenderTarget& destino, Posicion centroJugador,
                 float angulo, int idArma) const;
    bool texturaDisponible(bool metralleta) const;
    bool texturaDisponible(int idArma) const;
    Posicion obtenerPunta(Posicion anclaje, float angulo, int idArma) const;
    void dibujarEnMano(sf::RenderTarget& destino, Posicion mano, float angulo,
                      int idArma, bool reflejada = false) const;
    Posicion obtenerPuntaEnMano(Posicion mano, float angulo,
                               int idArma, bool reflejada = false) const;
    float obtenerAnguloDesdeMano(Posicion mano, Posicion objetivo,
                                int idArma, bool reflejada) const;

private:
    bool esFinito(float valor) const;

    sf::Texture _texturas[4];
    sf::IntRect _recortes[4];
    bool _disponibles[4];
    bool cargar(int indice, const char* carpeta, const char* nombre);
    sf::RectangleShape crearFigura(Posicion anclaje, float angulo, int idArma,
                                  bool enMano = false, bool reflejada = false) const;
};
