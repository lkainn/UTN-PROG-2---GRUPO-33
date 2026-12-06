#include "AspectoProyectiles.h"

#include <cstdio>
#include <cstring>

const int CANTIDAD_TEXTURAS_PROYECTILES = 4;
const int ALFA_MINIMO_PROYECTIL = 32;
const std::vector<sf::Color> COLORES_RESPALDO_PROYECTILES{
    sf::Color(255, 225, 70),
    sf::Color(255, 140, 50),
    sf::Color(255, 200, 110),
    sf::Color(70, 220, 255)
};

AspectoProyectiles::AspectoProyectiles(const char* carpeta)
    : _texturas(CANTIDAD_TEXTURAS_PROYECTILES),
      _recortes(CANTIDAD_TEXTURAS_PROYECTILES)
{
    if (carpeta == nullptr)
    {
        return;
    }

    cargar(0, carpeta, "pistola_v1.png");
    cargar(1, carpeta, "metralleta_v1.png");
    cargar(2, carpeta, "escopeta_v1.png");
    cargar(3, carpeta, "canon_energia_v1.png");
}

bool AspectoProyectiles::cargarImagen(sf::Image& imagen, const char* prefijo,
                                    const char* carpeta, const char* nombre) const
{
    // Se reserva un lugar para la barra y otro para el fin de la cadena.
    std::vector<char> caracteres(std::strlen(prefijo) + std::strlen(carpeta) + std::strlen(nombre) + 2);
    char* ruta = &caracteres[0];
    char* inicioCarpeta = ruta + std::strlen(prefijo);
    char* separador = inicioCarpeta + std::strlen(carpeta);
    std::strcpy(ruta, prefijo);
    std::strcpy(inicioCarpeta, carpeta);
    *separador = '/';
    std::strcpy(separador + 1, nombre);

    FILE* archivo = fopen(ruta, "rb");
    if (archivo == nullptr)
    {
        return false;
    }
    fclose(archivo);
    return imagen.loadFromFile(ruta);
}

void AspectoProyectiles::cargar(int indice, const char* carpeta, const char* nombre)
{
    sf::Image imagen;
    if (!cargarImagen(imagen, "", carpeta, nombre) &&
        !cargarImagen(imagen, "../../", carpeta, nombre))
    {
        return;
    }

    const sf::Vector2u tamanio = imagen.getSize();
    if (tamanio.x > sf::Texture::getMaximumSize() || tamanio.y > sf::Texture::getMaximumSize())
    {
        return;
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
            // Ignorar residuos casi transparentes mantiene el tamano visible de la bala.
            if (imagen.getPixel(pixel).a >= ALFA_MINIMO_PROYECTIL)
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
        return;
    }
    // Solo se selecciona la region visible; el PNG original se conserva intacto.
    _recortes[indice] = sf::IntRect(
        {izquierda, arriba},
        {derecha - izquierda + 1, abajo - arriba + 1});
    _texturas[indice].setSmooth(false);
}

void AspectoProyectiles::dibujar(sf::RenderTarget& destino, const Proyectil& proyectil) const
{
    if (!proyectil.estaActivo())
    {
        return;
    }
    const FormaColision forma = proyectil.obtenerFormaColision();
    const float ancho = forma.obtenerAncho();
    const float alto = forma.obtenerAlto();
    const int idArma = proyectil.obtenerIdArma();
    int indice = 0;
    if (idArma >= 1 && idArma <= CANTIDAD_TEXTURAS_PROYECTILES)
    {
        indice = idArma - 1;
    }
    else if (idArma == 0 && ancho == 14.0f && alto == 6.0f)
    {
        indice = 1;
    }

    sf::RectangleShape figura({ancho, alto});
    figura.setOrigin({ancho / 2.0f, alto / 2.0f});
    figura.setPosition({forma.obtenerX() + ancho / 2.0f, forma.obtenerY() + alto / 2.0f});
    figura.setRotation(sf::radians(proyectil.obtenerAngulo()));
    if (texturaDisponible(indice + 1))
    {
        figura.setTexture(&_texturas[indice]);
        figura.setTextureRect(_recortes[indice]);
    }
    else
    {
        figura.setFillColor(COLORES_RESPALDO_PROYECTILES[indice]);
    }
    destino.draw(figura);
}

bool AspectoProyectiles::texturaDisponible(bool metralleta) const
{
    if (metralleta)
    {
        return texturaDisponible(2);
    }
    return texturaDisponible(1);
}

bool AspectoProyectiles::texturaDisponible(int idArma) const
{
    // El recorte tiene ancho solo cuando se pudo cargar la textura.
    return idArma >= 1 && idArma <= CANTIDAD_TEXTURAS_PROYECTILES && _recortes[idArma - 1].size.x > 0;
}
