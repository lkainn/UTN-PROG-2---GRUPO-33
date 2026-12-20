#ifndef MINIMAPA_H
#define MINIMAPA_H

#include "Enemigo.h"
#include "TiposCompartidos.h"

#include <SFML/Graphics.hpp>

#include <vector>

const int CANTIDAD_ICONOS_ENEMIGOS = 4;
const int CANTIDAD_ICONOS_OBJETOS = 2;

// Radar del sector, dibujado en la esquina inferior derecha de la pantalla.
//
// Muestra un radio fijo alrededor del jugador (que siempre queda en el centro).
// Recibe las posiciones desde Juego para no depender del modulo de encuentros.
class Minimapa
{
public:
    // Lado del recuadro en pantalla, en pixeles.
    static const float LADO;

    // Radio del mundo que abarca desde el jugador hasta el borde del radar.
    static const float ALCANCE;

    // Separacion respecto de los bordes de la ventana.
    static const float MARGEN;

    // Tamanios de los simbolos/iconos dentro del radar.
    static const float ICONO;
    static const float ICONO_JEFE;
    static const float ICONO_OBJETO;

    // Carga los iconos de enemigos y objetos. Si falta alguna imagen, usa formas de respaldo.
    Minimapa();

    void dibujar(sf::RenderTarget& destino,
                 Posicion jugador,
                 const std::vector<Enemigo>& enemigos,
                 const std::vector<Posicion>& cofres,
                 const std::vector<Posicion>& estaciones) const;

private:
    // Un icono por variante de enemigo: indice = idEnemigo - 1.
    sf::Texture _iconos[CANTIDAD_ICONOS_ENEMIGOS];
    bool _iconoCargado[CANTIDAD_ICONOS_ENEMIGOS];

    // Cofre (indice 0) y estacion de mejoras (indice 1).
    sf::Texture _objetos[CANTIDAD_ICONOS_OBJETOS];
    bool _objetoCargado[CANTIDAD_ICONOS_OBJETOS];

    // Toma el primer cuadro del atlas de un enemigo como icono.
    bool cargarIcono(int indice, const char* carpeta, int celda);

    // Toma la mitad izquierda (estado cerrado) de un objeto y recorta el margen transparente.
    bool cargarObjeto(int indice, const char* ruta);

    // Dibuja el icono del enemigo, o devuelve false si no se pudo cargar su textura.
    bool dibujarIcono(sf::RenderTarget& destino, int idEnemigo,
                      sf::Vector2f centro, float lado) const;

    // Dibuja el icono de cofre (0) o estacion (1), o false si no esta disponible.
    bool dibujarObjeto(sf::RenderTarget& destino, int indice,
                       sf::Vector2f centro, float lado) const;

    // Convierte una posicion del mundo a coordenadas dentro del recuadro del radar.
    sf::Vector2f aPantalla(Posicion punto, Posicion jugador,
                           sf::Vector2f esquina) const;

    // Mantiene un valor entre un minimo y un maximo.
    float limitarValor(float valor, float minimo, float maximo) const;

    // Mantiene el icono completo dentro de los bordes del recuadro del radar.
    sf::Vector2f limitarIcono(sf::Vector2f punto, sf::Vector2f esquina, float lado) const;

    // Distancia al cuadrado entre dos puntos (evita calcular raices cuadradas en cada marca).
    float distanciaCuadrada(Posicion a, Posicion b) const;

    // Color de respaldo para cada variante de enemigo.
    sf::Color colorDeVariante(int idEnemigo) const;

    // Formas de respaldo si falta alguna textura: circulo (enemigo), cuadrado (cofre), rombo (estacion).
    void dibujarMarca(sf::RenderTarget& destino, sf::Vector2f centro,
                      float radio, sf::Color color) const;
    void dibujarCuadrado(sf::RenderTarget& destino, sf::Vector2f centro,
                         float lado, sf::Color color) const;
    void dibujarRombo(sf::RenderTarget& destino, sf::Vector2f centro,
                      float radio, sf::Color color) const;
};

#endif
