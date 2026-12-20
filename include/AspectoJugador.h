#pragma once

#include "TiposCompartidos.h"
#include <SFML/Graphics.hpp>
#include <cstdio>

class AspectoJugador
{
public:
    AspectoJugador(const char* carpeta = "recursos/personajes");
    void actualizar(Posicion posicion);
    void orientarHacia(Posicion origen, Posicion objetivo);
    Posicion obtenerDireccionVista() const;
    void reiniciar(Posicion posicion);
    void dibujar(sf::RenderTarget& destino, Posicion posicion,
                 bool vivo, bool herido = false) const;
    bool texturaDisponible() const;
    bool animacionDisponible() const;
    Posicion obtenerMano(Posicion posicion, int slot, bool vivo = true) const;
    void dibujarAgarre(sf::RenderTarget& destino, Posicion posicion, int slot,
                      bool vivo, bool herido = false) const;

private:
    bool esFinito(float valor) const;

    sf::Texture _cuerposAtlas[8];
    sf::Texture _dedosAtlas[8];
    // Indices en el mismo orden que animacion.txt: direccion, clip, cuadro y mano.
    Posicion _palmasAtlas[8][2][24][2];
    sf::Vector2i _recortesDedos[8][2][24][2]{};
    sf::Vector2f _origenAtlas{};
    float _escalaAtlas = 1.0f;
    float _largoPasoAtlas = 1.0f;
    int _direccionAtlas = 1;
    bool _usaAtlas = false;
    bool _enMovimiento = false;
    Posicion _ultimoMovimiento{};
    float _avanceUltimo = 0.0f;

    sf::Texture _textura;
    sf::IntRect _recorte{};
    Posicion _posicionAnterior{};
    bool _disponible = false;
    bool _tienePosicion = false;
    bool _miraIzquierda = false;
    float _distanciaCiclo = 0.0f;
    float _amplitudMovimiento = 0.0f;

    bool cargar(const char* carpeta);
    bool cargarAtlas(const char* carpeta);
    bool cargarAtlasDesde(const char* carpeta);
    bool leerAtlas(FILE* archivo);
    bool leerManos(FILE* archivo, int direccion, int clip, int cuadro);
    bool cargarTexturaAtlas(sf::Texture& textura, const char* carpeta,
                            const char* nombre, sf::Vector2u medidas);
    int calcularDireccion(float x, float y) const;
    void dibujarPieza(sf::RenderTarget& destino, const sf::Transform& transformacion,
                      sf::Color color, const sf::Vector2f contorno[], int cantidad) const;
    sf::Transform girarPieza(sf::Transform padre, sf::Vector2f pivote, float grados) const;
    void avanzarCiclo(float avance, float largoPaso);
    float obtenerSentido() const;
    sf::Color obtenerColor(bool vivo, bool herido) const;
    void actualizarAtlas(Posicion posicion);
    int obtenerCuadroAtlas(bool vivo) const;
    int obtenerClipAtlas(bool vivo) const;
    void dibujarAtlas(sf::RenderTarget& destino, Posicion posicion,
                      bool vivo, sf::Color color) const;
    float obtenerPaso(bool vivo) const;
    sf::Transform obtenerTransformacionCuerpo(Posicion posicion, bool vivo) const;
    sf::Transform obtenerTransformacionBrazo(Posicion posicion, int slot,
                                             bool antebrazo, bool vivo) const;
    void dibujarArticulado(sf::RenderTarget& destino, Posicion posicion,
                          sf::Color color) const;
};
