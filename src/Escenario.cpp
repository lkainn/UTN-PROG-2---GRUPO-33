#include "Escenario.h"

#include "Configuracion.h"

#include <cfloat>
#include <climits>
#include <cstdio>

Escenario::Escenario()
    : _texturaSuelo{},
      _vista(sf::FloatRect({0.0f, 0.0f},
                          {Configuracion::ANCHO_VENTANA, Configuracion::ALTO_VENTANA})),
      _fondoDisponible(false)
{
    _fondoDisponible = cargarSuelo("recursos/entorno/suelo_chatarra_v1.png") ||
        cargarSuelo("../../recursos/entorno/suelo_chatarra_v1.png");
    if (_fondoDisponible)
    {
        _texturaSuelo.setSmooth(false);
    }
}

bool Escenario::cargarSuelo(const char* ruta)
{
    FILE* archivo = fopen(ruta, "rb");
    if (archivo == nullptr)
    {
        return false;
    }
    fclose(archivo);
    return _texturaSuelo.loadFromFile(ruta);
}

float Escenario::calcularInicioBaldosa(float coordenada, float medida) const
{
    const double indice = coordenada / medida;
    if (indice <= INT_MIN || indice >= INT_MAX)
    {
        // A esa magnitud, el resultado de la division en float ya es entero.
        return indice * medida;
    }

    int baldosa = indice;
    if (baldosa > indice)
    {
        --baldosa;
    }
    return baldosa * medida;
}

void Escenario::dibujar(sf::RenderTarget& destino) const
{
    const FormaColision area = obtenerAreaVisible();
    const sf::Vector2f tamanio = _vista.getSize();
    const float inicioX = calcularInicioBaldosa(area.obtenerX(), tamanio.x);
    const float inicioY = calcularInicioBaldosa(area.obtenerY(), tamanio.y);
    sf::RectangleShape baldosa(tamanio);
    if (_fondoDisponible)
    {
        baldosa.setTexture(&_texturaSuelo, true);
    }
    else
    {
        baldosa.setFillColor(sf::Color(28, 31, 36));
    }

    for (int fila = 0; fila < 2; ++fila)
    {
        for (int columna = 0; columna < 2; ++columna)
        {
            baldosa.setPosition({inicioX + columna * tamanio.x,
                                 inicioY + fila * tamanio.y});
            destino.draw(baldosa);
        }
    }
}

void Escenario::actualizar(Posicion posicionJugador)
{
    const float x = posicionJugador.obtenerX();
    const float y = posicionJugador.obtenerY();
    if (x >= -FLT_MAX && x <= FLT_MAX && y >= -FLT_MAX && y <= FLT_MAX)
    {
        _vista.setCenter({x, y});
    }
}

const sf::View& Escenario::obtenerVista() const
{
    return _vista;
}

FormaColision Escenario::obtenerAreaVisible() const
{
    const sf::Vector2f centro = _vista.getCenter();
    const sf::Vector2f tamanio = _vista.getSize();
    return {centro.x - tamanio.x / 2.0f, centro.y - tamanio.y / 2.0f,
            tamanio.x, tamanio.y};
}

bool Escenario::fondoDisponible() const
{
    return _fondoDisponible;
}
