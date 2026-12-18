#ifndef ESTACION_MEJORAS_H
#define ESTACION_MEJORAS_H

#include "InventarioArmas.h"
#include "TiposCompartidos.h"

#include <vector>

const int CANTIDAD_OFERTAS_ESTACION = 3;

class OfertasZonaEstacion
{
public:
    OfertasZonaEstacion(int zonaX = 0, int zonaY = 0);
    bool correspondeA(int zonaX, int zonaY) const;
    bool estaAntesDe(int zonaX, int zonaY) const;
    bool estaAntesDe(const OfertasZonaEstacion& otra) const;
    OfertaArma obtenerOferta(int indice) const;
    void establecerOferta(int indice, const OfertaArma& oferta);

private:
    int _zonaX;
    int _zonaY;
    OfertaArma _ofertas[CANTIDAD_OFERTAS_ESTACION];
};

class EstacionMejoras
{
public:
    EstacionMejoras();
    Posicion obtenerPosicion() const;
    void establecerPosicion(Posicion posicion);
    int obtenerCosto() const;
    bool estaCerca(Posicion posicion) const;
    bool puedeComprar(Posicion posicion, int chatarra) const;
    bool menuAbierto() const;
    void abrirMenu(const InventarioArmas& inventario);
    void cancelarCompra();
    bool confirmarEleccion(int indice, InventarioArmas& inventario,
                           bool confirmarReemplazo = false);
    OfertaArma obtenerOferta(int indice) const;
    bool describirOpcion(int indice, const char* nombreArma,
                         char* texto, int capacidad) const;

private:
    Posicion _posicion;
    int _costo;
    bool _menuAbierto;
    OfertaArma _ofertas[CANTIDAD_OFERTAS_ESTACION];
    std::vector<OfertasZonaEstacion> _ofertasGuardadas;

    OfertaArma generarOferta(int idArma, const InventarioArmas& inventario) const;
    bool agregarTexto(char* texto, int capacidad, int& longitud,
                      const char* fragmento) const;
    bool agregarPorcentaje(char* texto, int capacidad, int& longitud,
                           int porcentaje, const char* detalle) const;
};

#endif // ESTACION_MEJORAS_H
