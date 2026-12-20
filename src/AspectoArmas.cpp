#include "AspectoArmas.h"

#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>

// Altura de la boca en cada silueta recortada, medida sobre los PNG.
const float ALTURAS_BOCA[4] = {0.21f, 0.28f, 0.25f, 0.43f};
const float ALTURAS_EMPUNADURA[4] = {0.75f, 0.70f, 0.72f, 0.70f};

bool AspectoArmas::esFinito(float valor) const
{
    return valor >= -FLT_MAX && valor <= FLT_MAX;
}

AspectoArmas::AspectoArmas(const char* carpeta)
    : _texturas{}, _recortes{}, _disponibles{}
{
    if (carpeta == nullptr)
    {
        return;
    }
    _disponibles[0] = cargar(0, carpeta, "pistola_concepto_v1.png");
    _disponibles[1] = cargar(1, carpeta, "metralleta_concepto_v1.png");
    _disponibles[2] = cargar(2, carpeta, "escopeta_concepto_v1.png");
    _disponibles[3] = cargar(3, carpeta, "canon_energia_concepto_v1.png");
}

bool AspectoArmas::cargar(int indice, const char* carpeta, const char* nombre)
{
    const char* prefijos[2] = {"", "../../"};
    char ruta[32768];
    sf::Image imagen;
    bool cargada = false;
    for (int i = 0; i < 2 && !cargada; i++)
    {
        // Reservar espacio para la barra y el terminador de la cadena.
        if (std::strlen(prefijos[i]) + std::strlen(carpeta) + std::strlen(nombre) + 2 > sizeof(ruta))
        {
            return false;
        }
        std::strcpy(ruta, prefijos[i]);
        std::strcpy(&ruta[std::strlen(ruta)], carpeta);
        std::strcpy(&ruta[std::strlen(ruta)], "/");
        std::strcpy(&ruta[std::strlen(ruta)], nombre);
        FILE* archivo = fopen(ruta, "rb");
        if (archivo != nullptr)
        {
            fclose(archivo);
            cargada = imagen.loadFromFile(ruta);
        }
    }
    if (!cargada)
    {
        return false;
    }
    const sf::Vector2u tamanio = imagen.getSize();
    if (tamanio.x > sf::Texture::getMaximumSize() || tamanio.y > sf::Texture::getMaximumSize())
    {
        return false;
    }

    const int ancho = tamanio.x;
    const int alto = tamanio.y;
    int izquierda = ancho;
    int arriba = alto;
    int derecha = 0;
    int abajo = 0;
    sf::Vector2u pixel;
    for (int y = 0; y < alto; ++y)
    {
        pixel.y = y;
        for (int x = 0; x < ancho; ++x)
        {
            pixel.x = x;
            // Ignorar residuos casi transparentes mantiene el tamano visible del dibujo.
            if (imagen.getPixel(pixel).a >= 32)
            {
                if (x < izquierda)
                {
                    izquierda = x;
                }
                if (y < arriba)
                {
                    arriba = y;
                }
                if (x > derecha)
                {
                    derecha = x;
                }
                if (y > abajo)
                {
                    abajo = y;
                }
            }
        }
    }
    if (izquierda == ancho || !_texturas[indice].loadFromImage(imagen))
    {
        return false;
    }
    // Solo se selecciona la region visible; el PNG original se conserva intacto.
    _recortes[indice] = sf::IntRect(
        {izquierda, arriba},
        {derecha - izquierda + 1, abajo - arriba + 1});
    _texturas[indice].setSmooth(false);
    return true;
}

void AspectoArmas::dibujar(sf::RenderTarget& destino, Posicion centroJugador,
                         float angulo, bool metralleta) const
{
    int idArma = 1;
    if (metralleta)
    {
        idArma = 2;
    }
    dibujar(destino, centroJugador, angulo, idArma);
}

void AspectoArmas::dibujar(sf::RenderTarget& destino, Posicion centroJugador,
                         float angulo, int idArma) const
{
    if (!esFinito(centroJugador.obtenerX()) || !esFinito(centroJugador.obtenerY()) ||
        !esFinito(angulo))
    {
        return;
    }
    if (idArma < 1 || idArma > 4)
    {
        return;
    }
    destino.draw(crearFigura(centroJugador, angulo, idArma));
}

sf::RectangleShape AspectoArmas::crearFigura(Posicion centroJugador, float angulo, int idArma,
                                            bool enMano, bool reflejada) const
{
    const int indice = idArma - 1;
    const float ANCHOS[4] = {48.0f, 72.0f, 60.0f, 76.0f};
    const float PIVOTES[4] = {0.23f, 0.38f, 0.30f, 0.25f};
    const float ancho = ANCHOS[indice];
    float alto = 18.0f;
    if (_disponibles[indice])
    {
        alto = ancho * _recortes[indice].size.y / _recortes[indice].size.x;
    }
    else if (idArma == 1)
    {
        alto = 24.0f;
    }

    sf::RectangleShape figura({ancho, alto});
    float alturaPivote = ALTURAS_BOCA[indice];
    float separacion = 8.0f;
    if (enMano)
    {
        alturaPivote = ALTURAS_EMPUNADURA[indice];
        separacion = 0.0f;
    }
    else
    {
        reflejada = std::cos(angulo) < 0.0f;
    }

    figura.setOrigin({ancho * PIVOTES[indice], alto * alturaPivote});
    figura.setPosition({centroJugador.obtenerX() + std::cos(angulo) * separacion,
                        centroJugador.obtenerY() + std::sin(angulo) * separacion});
    figura.setRotation(sf::radians(angulo));
    if (reflejada)
    {
        figura.setScale({1.0f, -1.0f});
    }
    if (_disponibles[indice])
    {
        figura.setTexture(&_texturas[indice]);
        figura.setTextureRect(_recortes[indice]);
    }
    else
    {
        const sf::Color COLORES[4] = {sf::Color(155, 160, 170),
            sf::Color(160, 95, 50), sf::Color(190, 130, 60), sf::Color(70, 220, 255)};
        figura.setFillColor(COLORES[indice]);
    }
    return figura;
}

Posicion AspectoArmas::obtenerPunta(Posicion anclaje, float angulo, int idArma) const
{
    if (idArma < 1 || idArma > 4 || !esFinito(angulo) ||
        !esFinito(anclaje.obtenerX()) || !esFinito(anclaje.obtenerY()))
    {
        return anclaje;
    }
    const sf::RectangleShape figura = crearFigura(anclaje, angulo, idArma);
    const sf::Vector2f tamanio = figura.getSize();
    const sf::Vector2f punta = figura.getTransform().transformPoint(
        {tamanio.x, tamanio.y * ALTURAS_BOCA[idArma - 1]});
    return {punta.x, punta.y};
}

void AspectoArmas::dibujarEnMano(sf::RenderTarget& destino, Posicion mano,
                                float angulo, int idArma, bool reflejada) const
{
    if (idArma < 1 || idArma > 4 || !esFinito(angulo) ||
        !esFinito(mano.obtenerX()) || !esFinito(mano.obtenerY()))
    {
        return;
    }
    destino.draw(crearFigura(mano, angulo, idArma, true, reflejada));
}

Posicion AspectoArmas::obtenerPuntaEnMano(Posicion mano, float angulo, int idArma, bool reflejada) const
{
    if (idArma < 1 || idArma > 4 || !esFinito(angulo) ||
        !esFinito(mano.obtenerX()) || !esFinito(mano.obtenerY()))
    {
        return mano;
    }
    const sf::RectangleShape figura = crearFigura(mano, angulo, idArma, true, reflejada);
    const sf::Vector2f punta = figura.getTransform().transformPoint(
        {figura.getSize().x, figura.getSize().y * ALTURAS_BOCA[idArma - 1]});
    return {punta.x, punta.y};
}

float AspectoArmas::obtenerAnguloDesdeMano(Posicion mano, Posicion objetivo,
                                         int idArma, bool reflejada) const
{
    const float diferenciaX = objetivo.obtenerX() - mano.obtenerX();
    const float diferenciaY = objetivo.obtenerY() - mano.obtenerY();
    const float distancia = std::hypot(diferenciaX, diferenciaY);
    if (idArma < 1 || idArma > 4 || !esFinito(distancia))
    {
        return 0.0f;
    }
    const float direccion = std::atan2(diferenciaY, diferenciaX);
    const sf::RectangleShape figura = crearFigura(mano, 0.0f, idArma, true, reflejada);
    float separacionBoca = figura.getSize().y *
        (ALTURAS_BOCA[idArma - 1] - ALTURAS_EMPUNADURA[idArma - 1]);
    if (reflejada)
    {
        separacionBoca = -separacionBoca;
    }
    float separacionAbsoluta = separacionBoca;
    if (separacionAbsoluta < 0.0f)
    {
        separacionAbsoluta = -separacionAbsoluta;
    }
    if (distancia <= separacionAbsoluta + 0.001f)
    {
        return direccion;
    }
    // La condicion anterior garantiza que el cociente este entre -1 y 1.
    return direccion - std::asin(separacionBoca / distancia);
}

bool AspectoArmas::texturaDisponible(bool metralleta) const
{
    if (metralleta)
    {
        return texturaDisponible(2);
    }
    return texturaDisponible(1);
}

bool AspectoArmas::texturaDisponible(int idArma) const
{
    return idArma >= 1 && idArma <= 4 && _disponibles[idArma - 1];
}
