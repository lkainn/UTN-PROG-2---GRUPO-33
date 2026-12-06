#pragma once

#include "Proyectil.h"
#include <SFML/Graphics.hpp>
#include <vector>

class AspectoProyectiles
{
public:
    AspectoProyectiles(const char* carpeta = "recursos/proyectiles");
    void dibujar(sf::RenderTarget& destino, const Proyectil& proyectil) const;
    bool texturaDisponible(bool metralleta) const;
    bool texturaDisponible(int idArma) const;

private:
    std::vector<sf::Texture> _texturas;
    std::vector<sf::IntRect> _recortes;
    void cargar(int indice, const char* carpeta, const char* nombre);
    bool cargarImagen(sf::Image& imagen, const char* prefijo,
                     const char* carpeta, const char* nombre) const;
};
