#ifndef ASPECTO_ENCUENTROS_H
#define ASPECTO_ENCUENTROS_H

#include "EncuentroAleatorio.h"
#include <SFML/Graphics.hpp>


const int CANTIDAD_ENCUENTROS = 2;
const int CANTIDAD_ESTADOS_ENCUENTRO = 2;

class AspectoEncuentros
{
public:
    AspectoEncuentros(const char* carpeta = "recursos/encuentros");

    bool texturaDisponible(TipoEncuentro tipo) const;
    void dibujar(sf::RenderTarget& destino, const ObjetoEncuentro& objeto,
                 bool cerca = false, bool puedeInteractuar = false) const;

private:
    sf::Texture _texturas[CANTIDAD_ENCUENTROS];
    sf::IntRect _recortes[CANTIDAD_ENCUENTROS];
    int _anchosCelda[CANTIDAD_ENCUENTROS];
    sf::Vector2f _puntosApoyo[CANTIDAD_ENCUENTROS][CANTIDAD_ESTADOS_ENCUENTRO];
    bool _disponibles[CANTIDAD_ENCUENTROS];

    bool cargar(int indice, const char* carpeta, const char* nombre);
    void dibujarRespaldo(sf::RenderTarget& destino,
                         const ObjetoEncuentro& objeto) const;
};

#endif // ASPECTO_ENCUENTROS_H
