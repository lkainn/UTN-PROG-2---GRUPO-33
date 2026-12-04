#pragma once

#include "InventarioArmas.h"
#include "TiposCompartidos.h"

#include <cstddef>
#include <random>
#include <vector>

class ArchivoPartidaEnCurso;

const int CANTIDAD_OFERTAS_ESTACION = 3;

class OfertasZonaEstacion
{
public:
    OfertasZonaEstacion(int zonaX = 0, int zonaY = 0);
    bool correspondeA(int zonaX, int zonaY) const;
    bool estaAntesDe(int zonaX, int zonaY) const;
    bool estaAntesDe(const OfertasZonaEstacion& otra) const;
    OfertaArma obtenerOferta(std::size_t indice) const;
    void establecerOferta(std::size_t indice, const OfertaArma& oferta);
    bool transferirEstado(ArchivoPartidaEnCurso& archivo);

private:
    int _zonaX;
    int _zonaY;
    OfertaArma _ofertas[CANTIDAD_OFERTAS_ESTACION];
};

class EstacionMejoras
{
public:
    bool transferirEstado(ArchivoPartidaEnCurso& archivo);
    EstacionMejoras();
    Posicion obtenerPosicion() const;
    void establecerPosicion(Posicion posicion);
    int obtenerCosto() const;
    bool estaCerca(Posicion posicion) const;
    bool puedeComprar(Posicion posicion, int chatarra) const;
    bool menuAbierto() const;
    void abrirMenu(const InventarioArmas& inventario, std::mt19937& generador);
    void cancelarCompra();
    bool confirmarEleccion(std::size_t indice, InventarioArmas& inventario,
                           bool confirmarReemplazo = false);
    OfertaArma obtenerOferta(std::size_t indice) const;
    bool describirOpcion(std::size_t indice, const char* nombreArma,
                         char* texto, std::size_t capacidad) const;

private:
    Posicion _posicion;
    int _costo;
    bool _menuAbierto;
    std::vector<OfertaArma> _ofertas;
    std::vector<OfertasZonaEstacion> _ofertasGuardadas;
    OfertaArma generarOferta(int idArma, const InventarioArmas& inventario,
                             std::mt19937& generador) const;
    bool agregarTexto(char* texto, std::size_t capacidad, std::size_t& longitud,
                      const char* fragmento) const;
    bool agregarPorcentaje(char* texto, std::size_t capacidad, std::size_t& longitud,
                           int porcentaje, const char* detalle) const;
    bool transferirDatos(ArchivoPartidaEnCurso& archivo);
};
