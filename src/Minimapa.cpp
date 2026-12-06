#include "Minimapa.h"

#include <cstdio>

const float Minimapa::LADO = 280.0f;
const float Minimapa::ALCANCE = 1800.0f;
const float Minimapa::MARGEN = 18.0f;
const float Minimapa::ICONO = 20.0f;
const float Minimapa::ICONO_JEFE = 32.0f;
const float Minimapa::ICONO_OBJETO = 22.0f;

const int CAPACIDAD_RUTA_MINIMAPA = 256;

// Colores del radar y de las formas de respaldo.
const sf::Color COLOR_FONDO(8, 10, 14, 205);
const sf::Color COLOR_BORDE(110, 120, 135);
const sf::Color COLOR_RETICULA(60, 68, 80, 140);
const sf::Color COLOR_CONTORNO(10, 12, 16, 220);

const sf::Color COLOR_JUGADOR(80, 235, 110);
const sf::Color COLOR_COFRE(60, 215, 235);
const sf::Color COLOR_ESTACION(70, 140, 235);

const sf::Color COLOR_BASICO(200, 60, 60);
const sf::Color COLOR_RAPIDO(235, 190, 60);
const sf::Color COLOR_RESISTENTE(130, 115, 220);
const sf::Color COLOR_JEFE(240, 120, 20);

// Los iconos salen del primer cuadro de cada atlas de animacion.
// El jefe usa celdas de 256 px y las otras variantes de 192 px.
Minimapa::Minimapa()
{
    for (int i = 0; i < CANTIDAD_ICONOS_ENEMIGOS; i++)
    {
        _iconoCargado[i] = false;
    }
    for (int i = 0; i < CANTIDAD_ICONOS_OBJETOS; i++)
    {
        _objetoCargado[i] = false;
    }

    _iconoCargado[0] = cargarIcono(0, "recursos/enemigos/mordaza_atlas", 192);
    _iconoCargado[1] = cargarIcono(1, "recursos/enemigos/zancudo_atlas", 192);
    _iconoCargado[2] = cargarIcono(2, "recursos/enemigos/yunque_atlas", 192);
    _iconoCargado[3] = cargarIcono(3, "recursos/enemigos/desguazador_atlas", 256);

    _objetoCargado[0] = cargarObjeto(0, "recursos/encuentros/contenedor_suministros_v1.png");
    _objetoCargado[1] = cargarObjeto(1, "recursos/encuentros/estacion_mejoras_v1.png");
}

float Minimapa::limitarValor(float valor, float minimo, float maximo) const
{
    if (valor < minimo)
    {
        return minimo;
    }
    if (valor > maximo)
    {
        return maximo;
    }
    return valor;
}

sf::Vector2f Minimapa::limitarIcono(sf::Vector2f punto, sf::Vector2f esquina, float lado) const
{
    const float margen = lado / 2.0f;
    const float x = limitarValor(punto.x, esquina.x + margen, esquina.x + LADO - margen);
    const float y = limitarValor(punto.y, esquina.y + margen, esquina.y + LADO - margen);
    return sf::Vector2f(x, y);
}

sf::Color Minimapa::colorDeVariante(int idEnemigo) const
{
    switch (idEnemigo)
    {
        case 2:
            return COLOR_RAPIDO;
        case 3:
            return COLOR_RESISTENTE;
        case 4:
            return COLOR_JEFE;
        default:
            return COLOR_BASICO;
    }
}

// Las imagenes de los encuentros tienen dos estados lado a lado (cerrado y abierto).
// Se recorta la primera mitad eliminando el margen transparente para que el icono
// ocupe bien su espacio dentro del radar.
bool Minimapa::cargarObjeto(int indice, const char* ruta)
{
    if (indice < 0 || indice >= CANTIDAD_ICONOS_OBJETOS || ruta == NULL)
    {
        return false;
    }

    char rutaAlternativa[CAPACIDAD_RUTA_MINIMAPA];
    std::snprintf(rutaAlternativa, CAPACIDAD_RUTA_MINIMAPA, "../../%s", ruta);

    sf::Image imagen;
    if (!imagen.loadFromFile(ruta) && !imagen.loadFromFile(rutaAlternativa))
    {
        return false;
    }

    const sf::Vector2u tamanio = imagen.getSize();
    const unsigned int anchoCelda = tamanio.x / 2;
    if (anchoCelda == 0 || tamanio.y == 0)
    {
        return false;
    }

    unsigned int izquierda = anchoCelda;
    unsigned int derecha = 0;
    unsigned int arriba = tamanio.y;
    unsigned int abajo = 0;

    for (unsigned int y = 0; y < tamanio.y; y++)
    {
        for (unsigned int x = 0; x < anchoCelda; x++)
        {
            if (imagen.getPixel({x, y}).a <= 20)
            {
                continue; // Pixel transparente: no forma parte del dibujo.
            }
            if (x < izquierda)
            {
                izquierda = x;
            }
            if (x > derecha)
            {
                derecha = x;
            }
            if (y < arriba)
            {
                arriba = y;
            }
            if (y > abajo)
            {
                abajo = y;
            }
        }
    }

    if (derecha < izquierda || abajo < arriba)
    {
        return false; // La celda estaba vacia.
    }

    const sf::IntRect recorte(
        {(int)izquierda, (int)arriba},
        {(int)(derecha - izquierda + 1), (int)(abajo - arriba + 1)});

    if (!_objetos[indice].loadFromImage(imagen, false, recorte))
    {
        return false;
    }
    _objetos[indice].setSmooth(true);
    return true;
}

bool Minimapa::dibujarObjeto(sf::RenderTarget& destino, int indice,
                             sf::Vector2f centro, float lado) const
{
    if (indice < 0 || indice >= CANTIDAD_ICONOS_OBJETOS || !_objetoCargado[indice])
    {
        return false;
    }

    const sf::Vector2u tamanio = _objetos[indice].getSize();
    if (tamanio.x == 0 || tamanio.y == 0)
    {
        return false;
    }

    // Se toma el lado mas largo para escalar proporcionalmente sin deformar el icono.
    unsigned int ladoMayor = tamanio.x;
    if (tamanio.y > ladoMayor)
    {
        ladoMayor = tamanio.y;
    }

    const float escala = lado / (float)ladoMayor;
    sf::Sprite icono(_objetos[indice]);
    icono.setScale({escala, escala});
    icono.setPosition({centro.x - (float)tamanio.x * escala / 2.0f,
                       centro.y - (float)tamanio.y * escala / 2.0f});
    destino.draw(icono);
    return true;
}

bool Minimapa::cargarIcono(int indice, const char* carpeta, int celda)
{
    if (indice < 0 || indice >= CANTIDAD_ICONOS_ENEMIGOS || carpeta == NULL || celda <= 0)
    {
        return false;
    }

    char ruta[CAPACIDAD_RUTA_MINIMAPA];
    char rutaAlternativa[CAPACIDAD_RUTA_MINIMAPA];
    std::snprintf(ruta, CAPACIDAD_RUTA_MINIMAPA, "%s/cuerpo_0.png", carpeta);
    std::snprintf(rutaAlternativa, CAPACIDAD_RUTA_MINIMAPA, "../../%s/cuerpo_0.png", carpeta);

    // Solo el primer cuadro del atlas sirve como icono del radar.
    const sf::IntRect recorte({0, 0}, {celda, celda});
    if (!_iconos[indice].loadFromFile(ruta, false, recorte) &&
        !_iconos[indice].loadFromFile(rutaAlternativa, false, recorte))
    {
        return false;
    }
    _iconos[indice].setSmooth(true);
    return true;
}

bool Minimapa::dibujarIcono(sf::RenderTarget& destino, int idEnemigo,
                            sf::Vector2f centro, float lado) const
{
    const int indice = idEnemigo - 1;
    if (indice < 0 || indice >= CANTIDAD_ICONOS_ENEMIGOS || !_iconoCargado[indice])
    {
        return false;
    }

    const sf::Vector2u tamanio = _iconos[indice].getSize();
    if (tamanio.x == 0 || tamanio.y == 0)
    {
        return false;
    }

    sf::Sprite icono(_iconos[indice]);
    const float escala = lado / (float)tamanio.x;
    icono.setScale({escala, escala});
    icono.setPosition({centro.x - lado / 2.0f,
                       centro.y - (float)tamanio.y * escala / 2.0f});
    destino.draw(icono);
    return true;
}

float Minimapa::distanciaCuadrada(Posicion a, Posicion b) const
{
    const float dx = a.obtenerX() - b.obtenerX();
    const float dy = a.obtenerY() - b.obtenerY();
    return dx * dx + dy * dy;
}

// El jugador queda siempre en el centro del recuadro y el resto se posiciona a escala.
sf::Vector2f Minimapa::aPantalla(Posicion punto, Posicion jugador,
                                 sf::Vector2f esquina) const
{
    const float escala = (LADO / 2.0f) / ALCANCE;
    return sf::Vector2f(
        esquina.x + LADO / 2.0f + (punto.obtenerX() - jugador.obtenerX()) * escala,
        esquina.y + LADO / 2.0f + (punto.obtenerY() - jugador.obtenerY()) * escala);
}

void Minimapa::dibujarMarca(sf::RenderTarget& destino, sf::Vector2f centro,
                            float radio, sf::Color color) const
{
    sf::CircleShape marca(radio);
    marca.setFillColor(color);
    marca.setPosition({centro.x - radio, centro.y - radio});
    destino.draw(marca);
}

void Minimapa::dibujarCuadrado(sf::RenderTarget& destino, sf::Vector2f centro,
                               float lado, sf::Color color) const
{
    sf::RectangleShape marca({lado, lado});
    marca.setFillColor(color);
    marca.setOutlineColor(COLOR_CONTORNO);
    marca.setOutlineThickness(1.0f);
    marca.setPosition({centro.x - lado / 2.0f, centro.y - lado / 2.0f});
    destino.draw(marca);
}

// Un circulo de 4 lados en SFML se dibuja apoyado en una punta (forma de rombo).
void Minimapa::dibujarRombo(sf::RenderTarget& destino, sf::Vector2f centro,
                            float radio, sf::Color color) const
{
    sf::CircleShape marca(radio, 4);
    marca.setFillColor(color);
    marca.setOutlineColor(COLOR_CONTORNO);
    marca.setOutlineThickness(1.0f);
    marca.setPosition({centro.x - radio, centro.y - radio});
    destino.draw(marca);
}

void Minimapa::dibujar(sf::RenderTarget& destino,
                       Posicion jugador,
                       const std::vector<Enemigo>& enemigos,
                       const std::vector<Posicion>& cofres,
                       const std::vector<Posicion>& estaciones) const
{
    // Esquina inferior derecha: la parte superior ya la ocupa el HUD.
    const sf::Vector2f tamanio = destino.getView().getSize();
    const sf::Vector2f esquina(tamanio.x - LADO - MARGEN,
                               tamanio.y - LADO - MARGEN);

    sf::RectangleShape fondo({LADO, LADO});
    fondo.setPosition(esquina);
    fondo.setFillColor(COLOR_FONDO);
    fondo.setOutlineColor(COLOR_BORDE);
    fondo.setOutlineThickness(1.0f);
    destino.draw(fondo);

    // Dos ejes suaves al centro para dar referencia visual.
    sf::RectangleShape eje({LADO, 1.0f});
    eje.setFillColor(COLOR_RETICULA);
    eje.setPosition({esquina.x, esquina.y + LADO / 2.0f});
    destino.draw(eje);
    eje.setSize({1.0f, LADO});
    eje.setPosition({esquina.x + LADO / 2.0f, esquina.y});
    destino.draw(eje);

    // Lo que este mas lejos que ALCANCE no se muestra, excepto el jefe.
    const float alcanceCuadrado = ALCANCE * ALCANCE;

    for (int i = 0; i < (int)estaciones.size(); i++)
    {
        const Posicion& punto = estaciones[i];
        if (distanciaCuadrada(punto, jugador) > alcanceCuadrado)
        {
            continue;
        }
        const sf::Vector2f donde = limitarIcono(aPantalla(punto, jugador, esquina), esquina, ICONO_OBJETO);
        if (!dibujarObjeto(destino, 1, donde, ICONO_OBJETO))
        {
            dibujarRombo(destino, donde, 4.0f, COLOR_ESTACION);
        }
    }

    for (int i = 0; i < (int)cofres.size(); i++)
    {
        const Posicion& punto = cofres[i];
        if (distanciaCuadrada(punto, jugador) > alcanceCuadrado)
        {
            continue;
        }
        const sf::Vector2f donde = limitarIcono(aPantalla(punto, jugador, esquina), esquina, ICONO_OBJETO);
        if (!dibujarObjeto(destino, 0, donde, ICONO_OBJETO))
        {
            dibujarCuadrado(destino, donde, 6.0f, COLOR_COFRE);
        }
    }

    for (int i = 0; i < (int)enemigos.size(); i++)
    {
        const Enemigo& enemigo = enemigos[i];
        if (!enemigo.estaVivo())
        {
            continue;
        }

        const FormaColision forma = enemigo.obtenerFormaColision();
        const Posicion centro(forma.obtenerX() + forma.obtenerAncho() / 2.0f,
                              forma.obtenerY() + forma.obtenerAlto() / 2.0f);
        const int id = enemigo.obtenerIdEnemigo();
        const bool esJefe = (id == 4);
        const bool lejos = distanciaCuadrada(centro, jugador) > alcanceCuadrado;

        if (lejos && !esJefe)
        {
            continue;
        }

        float tamanioIcono = ICONO;
        float radioRespaldo = 2.5f;
        if (esJefe)
        {
            tamanioIcono = ICONO_JEFE;
            radioRespaldo = 5.0f;
        }

        sf::Vector2f punto = aPantalla(centro, jugador, esquina);
        // Mantiene el icono completo dentro del recuadro incluso cuando el jefe esta lejos.
        punto = limitarIcono(punto, esquina, tamanioIcono);

        if (!dibujarIcono(destino, id, punto, tamanioIcono))
        {
            dibujarMarca(destino, punto, radioRespaldo, colorDeVariante(id));
        }
    }

    // El jugador se dibuja al final para quedar siempre visible en el centro.
    const sf::Vector2f centro(esquina.x + LADO / 2.0f, esquina.y + LADO / 2.0f);
    sf::CircleShape marcadorJugador(4.0f);
    marcadorJugador.setFillColor(COLOR_JUGADOR);
    marcadorJugador.setOutlineColor(COLOR_CONTORNO);
    marcadorJugador.setOutlineThickness(1.5f);
    marcadorJugador.setPosition({centro.x - 4.0f, centro.y - 4.0f});
    destino.draw(marcadorJugador);
}
