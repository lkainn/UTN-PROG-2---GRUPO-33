#include "EstacionMejoras.h"

#include "SistemaColisiones.h"

#include <cfloat>
#include <climits>
#include <cmath>
#include <cstdlib>

const float RADIO_ESTACION = 100.0f;
const double TAMANIO_ZONA_ESTACION = 1200.0;
const int LIMITE_COMUN = 60;
const int LIMITE_RARA = 85;
const int LIMITE_EPICA = 97;

OfertasZonaEstacion::OfertasZonaEstacion(int zonaX, int zonaY)
{
    _zonaX = zonaX;
    _zonaY = zonaY;
    for (int i = 0; i < CANTIDAD_OFERTAS_ESTACION; i++)
    {
        _ofertas[i] = OfertaArma();
    }
}

bool OfertasZonaEstacion::correspondeA(int zonaX, int zonaY) const
{
    return _zonaX == zonaX && _zonaY == zonaY;
}

bool OfertasZonaEstacion::estaAntesDe(int zonaX, int zonaY) const
{
    return _zonaX < zonaX || (_zonaX == zonaX && _zonaY < zonaY);
}

bool OfertasZonaEstacion::estaAntesDe(const OfertasZonaEstacion& otra) const
{
    return estaAntesDe(otra._zonaX, otra._zonaY);
}

OfertaArma OfertasZonaEstacion::obtenerOferta(int indice) const
{
    if (indice < 0 || indice >= CANTIDAD_OFERTAS_ESTACION)
    {
        return OfertaArma();
    }
    return _ofertas[indice];
}

void OfertasZonaEstacion::establecerOferta(int indice, const OfertaArma& oferta)
{
    if (indice >= 0 && indice < CANTIDAD_OFERTAS_ESTACION && oferta.esValida())
    {
        _ofertas[indice] = oferta;
    }
}

EstacionMejoras::EstacionMejoras()
{
    _posicion = Posicion(1100.0f, 540.0f);
    _costo = 10;
    _menuAbierto = false;
    for (int i = 0; i < CANTIDAD_OFERTAS_ESTACION; i++)
    {
        _ofertas[i] = OfertaArma();
    }
}

Posicion EstacionMejoras::obtenerPosicion() const
{
    return _posicion;
}

void EstacionMejoras::establecerPosicion(Posicion posicion)
{
    const float x = posicion.obtenerX();
    const float y = posicion.obtenerY();
    if (!_menuAbierto && x >= -FLT_MAX && x <= FLT_MAX && y >= -FLT_MAX && y <= FLT_MAX)
    {
        _posicion = posicion;
    }
}

int EstacionMejoras::obtenerCosto() const
{
    return _costo;
}

bool EstacionMejoras::estaCerca(Posicion posicion) const
{
    SistemaColisiones colisiones;
    return colisiones.estaDentroDeRadio(_posicion, posicion, RADIO_ESTACION);
}

bool EstacionMejoras::puedeComprar(Posicion posicion, int chatarra) const
{
    return !_menuAbierto && estaCerca(posicion) && chatarra >= _costo;
}

bool EstacionMejoras::menuAbierto() const
{
    return _menuAbierto;
}

OfertaArma EstacionMejoras::generarOferta(int idArma, const InventarioArmas& inventario) const
{
    const bool permiteEspecial = inventario.puedeMejorarEspecial(idArma);
    int rangoSorteo = LIMITE_EPICA;
    if (permiteEspecial)
    {
        rangoSorteo = 100;
    }

    const int sorteo = rand() % rangoSorteo;
    RarezaMejora rareza = RarezaMejora::Legendaria;
    if (sorteo < LIMITE_COMUN)
    {
        rareza = RarezaMejora::Comun;
    }
    else if (sorteo < LIMITE_RARA)
    {
        rareza = RarezaMejora::Rara;
    }
    else if (sorteo < LIMITE_EPICA)
    {
        rareza = RarezaMejora::Epica;
    }

    bool especial = false;
    if (permiteEspecial)
    {
        if (rareza == RarezaMejora::Rara)
        {
            especial = (rand() % 100) < 15;
        }
        else if (rareza == RarezaMejora::Epica)
        {
            especial = (rand() % 100) < 50;
        }
        else
        {
            especial = (rareza == RarezaMejora::Legendaria);
        }
    }

    return OfertaArma(idArma, rareza, especial);
}

void EstacionMejoras::abrirMenu(const InventarioArmas& inventario)
{
    if (_menuAbierto)
    {
        return;
    }

    const double coordenadaX = floor(_posicion.obtenerX() / TAMANIO_ZONA_ESTACION);
    const double coordenadaY = floor(_posicion.obtenerY() / TAMANIO_ZONA_ESTACION);
    if (coordenadaX < INT_MIN || coordenadaX > INT_MAX ||
        coordenadaY < INT_MIN || coordenadaY > INT_MAX)
    {
        return;
    }

    int candidatos[CANTIDAD_ARMAS_INVENTARIO];
    int cantidadCandidatos = 0;
    for (int idArma = 1; idArma <= CANTIDAD_ARMAS_INVENTARIO; idArma++)
    {
        if (inventario.puedeRecibirArma(idArma))
        {
            candidatos[cantidadCandidatos] = idArma;
            cantidadCandidatos++;
        }
    }
    if (cantidadCandidatos == 0)
    {
        return;
    }

    const int zonaX = coordenadaX;
    const int zonaY = coordenadaY;
    std::size_t indiceZona = 0;
    const std::size_t cantidadZonas = _ofertasGuardadas.size();

    // Se conserva el orden por X e Y que tenia el guardado anterior.
    while (indiceZona < cantidadZonas &&
           _ofertasGuardadas[indiceZona].estaAntesDe(zonaX, zonaY))
    {
        indiceZona++;
    }

    if (indiceZona == cantidadZonas ||
        !_ofertasGuardadas[indiceZona].correspondeA(zonaX, zonaY))
    {
        OfertasZonaEstacion nuevaZona(zonaX, zonaY);
        _ofertasGuardadas.push_back(nuevaZona);
        for (std::size_t i = cantidadZonas; i > indiceZona; i--)
        {
            _ofertasGuardadas[i] = _ofertasGuardadas[i - 1];
        }
        _ofertasGuardadas[indiceZona] = nuevaZona;
    }

    OfertasZonaEstacion& zona = _ofertasGuardadas[indiceZona];
    bool candidatosMezclados = false;

    for (int indice = 0; indice < CANTIDAD_OFERTAS_ESTACION; indice++)
    {
        OfertaArma oferta = zona.obtenerOferta(indice);
        if (!inventario.puedeAplicarOferta(oferta))
        {
            if (!candidatosMezclados)
            {
                for (int i = cantidadCandidatos - 1; i > 0; i--)
                {
                    int j = rand() % (i + 1);
                    int auxiliar = candidatos[i];
                    candidatos[i] = candidatos[j];
                    candidatos[j] = auxiliar;
                }
                candidatosMezclados = true;
            }
            oferta = generarOferta(candidatos[indice % cantidadCandidatos], inventario);
            zona.establecerOferta(indice, oferta);
        }
        _ofertas[indice] = oferta;
    }
    _menuAbierto = true;
}

void EstacionMejoras::cancelarCompra()
{
    _menuAbierto = false;
}

bool EstacionMejoras::confirmarEleccion(int indice, InventarioArmas& inventario,
                                        bool confirmarReemplazo)
{
    if (!_menuAbierto || indice < 0 || indice >= CANTIDAD_OFERTAS_ESTACION ||
        !inventario.aplicarOferta(_ofertas[indice], confirmarReemplazo))
    {
        return false;
    }

    const double siguienteCosto = (_costo * 8.0 + 4.0) / 5.0;
    if (siguienteCosto >= INT_MAX)
    {
        _costo = INT_MAX;
    }
    else
    {
        _costo = siguienteCosto;
    }

    _menuAbierto = false;
    return true;
}

OfertaArma EstacionMejoras::obtenerOferta(int indice) const
{
    if (indice < 0 || indice >= CANTIDAD_OFERTAS_ESTACION)
    {
        return OfertaArma();
    }
    return _ofertas[indice];
}

bool EstacionMejoras::agregarTexto(char* texto, int capacidad, int& longitud,
                                   const char* fragmento) const
{
    if (fragmento == NULL)
    {
        return false;
    }

    for (int i = 0; fragmento[i] != '\0'; i++)
    {
        if (longitud >= capacidad - 1)
        {
            texto[0] = '\0';
            return false;
        }
        texto[longitud] = fragmento[i];
        longitud++;
    }
    texto[longitud] = '\0';
    return true;
}

bool EstacionMejoras::agregarPorcentaje(char* texto, int capacidad, int& longitud,
                                        int porcentaje, const char* detalle) const
{
    // El ultimo caracter queda en cero para terminar el texto.
    char digitos[12] = {};
    int inicio = sizeof(digitos) - 1;
    do
    {
        inicio--;
        digitos[inicio] = '0' + porcentaje % 10;
        porcentaje /= 10;
    } while (porcentaje > 0);

    return agregarTexto(texto, capacidad, longitud, " | +") &&
           agregarTexto(texto, capacidad, longitud, &digitos[inicio]) &&
           agregarTexto(texto, capacidad, longitud, detalle);
}

bool EstacionMejoras::describirOpcion(int indice, const char* nombreArma,
                                      char* texto, int capacidad) const
{
    if (texto == NULL || capacidad <= 0)
    {
        return false;
    }
    texto[0] = '\0';

    const OfertaArma oferta = obtenerOferta(indice);
    if (!oferta.esValida() || nombreArma == NULL)
    {
        return false;
    }

    int longitud = 0;
    if (!agregarTexto(texto, capacidad, longitud, nombreArma) ||
        !agregarTexto(texto, capacidad, longitud, " - ") ||
        !agregarTexto(texto, capacidad, longitud, oferta.obtenerNombreRareza()) ||
        !agregarPorcentaje(texto, capacidad, longitud, oferta.obtenerPorcentajeDano(), "% dano"))
    {
        return false;
    }

    const int cadencia = oferta.obtenerPorcentajeCadencia();
    if (cadencia > 0 && !agregarPorcentaje(texto, capacidad, longitud, cadencia, "% cadencia"))
    {
        return false;
    }

    const char* beneficioEspecial = "";
    if (oferta.esEspecial())
    {
        if (oferta.obtenerIdArma() == 4)
        {
            beneficioEspecial = " | +1 enemigo atravesado";
        }
        else if (oferta.obtenerIdArma() == 3)
        {
            beneficioEspecial = " | +1 perdigon";
        }
        else
        {
            beneficioEspecial = " | +1 proyectil";
        }
    }
    return agregarTexto(texto, capacidad, longitud, beneficioEspecial);
}
