#include "EstacionMejoras.h"

#include "ArchivoPartidaEnCurso.h"
#include "SistemaColisiones.h"

#include <algorithm>
#include <cfloat>
#include <climits>
#include <cmath>

const float RADIO_ESTACION = 100.0f;
const double TAMANIO_ZONA_ESTACION = 1200.0;
const int LIMITE_COMUN = 60;
const int LIMITE_RARA = 85;
const int LIMITE_EPICA = 97;
const int MAXIMO_ZONAS_ESTACION = 100000;

OfertasZonaEstacion::OfertasZonaEstacion(int zonaX, int zonaY)
    : _zonaX(zonaX), _zonaY(zonaY), _ofertas{}
{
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

OfertaArma OfertasZonaEstacion::obtenerOferta(std::size_t indice) const
{
    if (indice >= CANTIDAD_OFERTAS_ESTACION)
    {
        return OfertaArma();
    }
    return _ofertas[indice];
}

void OfertasZonaEstacion::establecerOferta(std::size_t indice, const OfertaArma& oferta)
{
    if (indice < CANTIDAD_OFERTAS_ESTACION && oferta.esValida())
    {
        _ofertas[indice] = oferta;
    }
}

bool OfertasZonaEstacion::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    return archivo(_zonaX, _zonaY, _ofertas[0], _ofertas[1], _ofertas[2]);
}

EstacionMejoras::EstacionMejoras()
    : _posicion{1100.0f, 540.0f}, _costo(10), _menuAbierto(false),
      _ofertas(CANTIDAD_OFERTAS_ESTACION), _ofertasGuardadas{}
{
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
    const SistemaColisiones colisiones;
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

OfertaArma EstacionMejoras::generarOferta(int idArma, const InventarioArmas& inventario,
                                        std::mt19937& generador) const
{
    const bool permiteEspecial = inventario.puedeMejorarEspecial(idArma);
    int maximoSorteo = LIMITE_EPICA - 1;
    if (permiteEspecial)
    {
        maximoSorteo = 99;
    }
    std::uniform_int_distribution<int> sortearRareza(0, maximoSorteo);
    const int sorteo = sortearRareza(generador);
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
        std::uniform_int_distribution<int> sortearEspecial(0, 99);
        if (rareza == RarezaMejora::Rara)
        {
            especial = sortearEspecial(generador) < 15;
        }
        else if (rareza == RarezaMejora::Epica)
        {
            especial = sortearEspecial(generador) < 50;
        }
        else
        {
            especial = rareza == RarezaMejora::Legendaria;
        }
    }
    return {idArma, rareza, especial};
}

void EstacionMejoras::abrirMenu(const InventarioArmas& inventario, std::mt19937& generador)
{
    if (_menuAbierto)
    {
        return;
    }
    const double coordenadaX = std::floor(_posicion.obtenerX() / TAMANIO_ZONA_ESTACION);
    const double coordenadaY = std::floor(_posicion.obtenerY() / TAMANIO_ZONA_ESTACION);
    if (coordenadaX < INT_MIN || coordenadaX > INT_MAX || coordenadaY < INT_MIN || coordenadaY > INT_MAX)
    {
        return;
    }
    std::vector<int> candidatos;
    for (int idArma = 1; idArma <= CANTIDAD_ARMAS_INVENTARIO; ++idArma)
    {
        if (inventario.puedeRecibirArma(idArma))
        {
            candidatos.push_back(idArma);
        }
    }
    if (candidatos.empty())
    {
        return;
    }
    const int zonaX = coordenadaX;
    const int zonaY = coordenadaY;
    std::size_t indiceZona = 0;
    // Se conserva el orden por X e Y que tenia el guardado anterior.
    while (indiceZona < _ofertasGuardadas.size() && _ofertasGuardadas[indiceZona].estaAntesDe(zonaX, zonaY))
    {
        ++indiceZona;
    }
    if (indiceZona == _ofertasGuardadas.size() || !_ofertasGuardadas[indiceZona].correspondeA(zonaX, zonaY))
    {
        const OfertasZonaEstacion nuevaZona(zonaX, zonaY);
        _ofertasGuardadas.push_back(nuevaZona);
        for (std::size_t i = _ofertasGuardadas.size() - 1; i > indiceZona; --i)
        {
            _ofertasGuardadas[i] = _ofertasGuardadas[i - 1];
        }
        _ofertasGuardadas[indiceZona] = nuevaZona;
    }

    OfertasZonaEstacion& zona = _ofertasGuardadas[indiceZona];
    bool candidatosMezclados = false;
    for (std::size_t indice = 0; indice < _ofertas.size(); ++indice)
    {
        OfertaArma oferta = zona.obtenerOferta(indice);
        if (!inventario.puedeAplicarOferta(oferta))
        {
            if (!candidatosMezclados)
            {
                std::shuffle(candidatos.begin(), candidatos.end(), generador);
                candidatosMezclados = true;
            }
            oferta = generarOferta(candidatos[indice % candidatos.size()], inventario, generador);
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

bool EstacionMejoras::confirmarEleccion(std::size_t indice, InventarioArmas& inventario,
                                      bool confirmarReemplazo)
{
    if (!_menuAbierto || indice >= _ofertas.size() ||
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

OfertaArma EstacionMejoras::obtenerOferta(std::size_t indice) const
{
    if (indice >= _ofertas.size())
    {
        return OfertaArma();
    }
    return _ofertas[indice];
}

bool EstacionMejoras::agregarTexto(char* texto, std::size_t capacidad, std::size_t& longitud,
                                 const char* fragmento) const
{
    for (std::size_t i = 0; fragmento[i] != '\0'; ++i)
    {
        if (longitud == capacidad - 1)
        {
            texto[0] = '\0';
            return false;
        }
        texto[longitud] = fragmento[i];
        ++longitud;
    }
    texto[longitud] = '\0';
    return true;
}

bool EstacionMejoras::agregarPorcentaje(char* texto, std::size_t capacidad, std::size_t& longitud,
                                       int porcentaje, const char* detalle) const
{
    char digitos[sizeof(int) * CHAR_BIT + 1] = {};
    std::size_t inicio = sizeof(digitos) - 1;
    // El resto de dividir por diez da el ultimo digito. Se escribe de derecha a izquierda.
    do
    {
        --inicio;
        digitos[inicio] = '0' + porcentaje % 10;
        porcentaje /= 10;
    } while (porcentaje > 0);

    return agregarTexto(texto, capacidad, longitud, " | +") &&
        agregarTexto(texto, capacidad, longitud, digitos + inicio) &&
        agregarTexto(texto, capacidad, longitud, detalle);
}

bool EstacionMejoras::describirOpcion(std::size_t indice, const char* nombreArma,
                                     char* texto, std::size_t capacidad) const
{
    if (texto == nullptr || capacidad == 0)
    {
        return false;
    }
    texto[0] = '\0';
    const OfertaArma oferta = obtenerOferta(indice);
    if (!oferta.esValida() || nombreArma == nullptr)
    {
        return false;
    }
    std::size_t longitud = 0;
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

bool EstacionMejoras::transferirDatos(ArchivoPartidaEnCurso& archivo)
{
    // El formato siempre guarda tres ofertas por estacion y por zona.
    return archivo(_posicion, _costo, _menuAbierto, _ofertas[0], _ofertas[1], _ofertas[2]) &&
        _costo > 0 && archivo.lista(_ofertasGuardadas, MAXIMO_ZONAS_ESTACION);
}

bool EstacionMejoras::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    if (!archivo.leyendo())
    {
        return transferirDatos(archivo);
    }

    EstacionMejoras cargada;
    if (!cargada.transferirDatos(archivo))
    {
        return false;
    }
    for (std::size_t i = 1; i < cargada._ofertasGuardadas.size(); ++i)
    {
        if (!cargada._ofertasGuardadas[i - 1].estaAntesDe(cargada._ofertasGuardadas[i]))
        {
            return false;
        }
    }

    _posicion = cargada._posicion;
    _costo = cargada._costo;
    _menuAbierto = cargada._menuAbierto;
    _ofertas.swap(cargada._ofertas);
    _ofertasGuardadas.swap(cargada._ofertasGuardadas);
    return true;
}
