#ifndef ASPECTO_ENEMIGOS_H
#define ASPECTO_ENEMIGOS_H

#include "Enemigo.h"
#include "TiposCompartidos.h"

#include <SFML/Graphics.hpp>
#include <vector>

const int CANTIDAD_TIPOS_ENEMIGO = 4;
const int CANTIDAD_DIRECCIONES = 8;
const int MAX_ESTADOS_ENEMIGOS = 65;

class AspectoEnemigos
{
public:
    AspectoEnemigos(const char* carpeta = "recursos/enemigos/mordaza_atlas",
                    const char* carpetaZancudo = "recursos/enemigos/zancudo_atlas",
                    const char* carpetaYunque = "recursos/enemigos/yunque_atlas",
                    const char* carpetaDesguazador = "recursos/enemigos/desguazador_atlas");

    void actualizar(const std::vector<Enemigo>& enemigos,
                    FormaColision jugador, float segundos);
    void reiniciar();
    bool dibujar(sf::RenderTarget& destino, const Enemigo& enemigo) const;
    bool animacionDisponible(int idEnemigo = 1) const;

private:
    struct EstadoVisual
    {
        int idInstancia;
        Posicion anterior;
        float fase;
        float tiempoContacto;
        int direccion;
        bool enMovimiento;
        bool enContacto;
        bool presente;
    };

    struct PaqueteAtlas
    {
        sf::Texture texturas[CANTIDAD_DIRECCIONES];
        int celda;
        sf::Vector2f origen;
        float escala;
        float zancada;
        float proyeccion;
        bool disponible;
    };

    PaqueteAtlas _paquetes[CANTIDAD_TIPOS_ENEMIGO];
    EstadoVisual _estados[MAX_ESTADOS_ENEMIGOS];
    int _cantidadEstados;

    bool cargarPaquete(int indice, const char* carpeta, const char* formatoEsperado);
    bool cargarDesde(int indice, const char* carpeta, const char* formatoEsperado);
    bool formaValida(FormaColision forma) const;
    EstadoVisual crearEstadoInicial() const;
    int buscarIndiceEstado(int idInstancia) const;
    void eliminarEstado(int indice);
    int obtenerDireccion(float x, float y, int anterior) const;
    int obtenerCuadro(const EstadoVisual& estado) const;
};

#endif // ASPECTO_ENEMIGOS_H
