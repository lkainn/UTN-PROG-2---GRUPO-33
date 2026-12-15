#include "InventarioArmas.h"

#include "ArchivoPartidaEnCurso.h"

#include <climits>

OfertaArma::OfertaArma(int idArma, RarezaMejora rareza, bool especial)
{
    _idArma = idArma;
    _rareza = rareza;
    _especial = especial;
}

int OfertaArma::obtenerIdArma() const
{
    return _idArma;
}

RarezaMejora OfertaArma::obtenerRareza() const
{
    return _rareza;
}

const char* OfertaArma::obtenerNombreRareza() const
{
    switch (_rareza)
    {
    case RarezaMejora::Comun:
        return "Comun";
    case RarezaMejora::Rara:
        return "Rara";
    case RarezaMejora::Epica:
        return "Epica";
    case RarezaMejora::Legendaria:
        return "Legendaria";
    default:
        return "Invalida";
    }
}

bool OfertaArma::esEspecial() const
{
    return _especial;
}

int OfertaArma::obtenerIndiceRareza() const
{
    switch (_rareza)
    {
    case RarezaMejora::Comun:
        return 0;
    case RarezaMejora::Rara:
        return 1;
    case RarezaMejora::Epica:
        return 2;
    case RarezaMejora::Legendaria:
        return 3;
    default:
        return -1;
    }
}

bool OfertaArma::esValida() const
{
    if (_idArma < 1 || _idArma > CANTIDAD_ARMAS_INVENTARIO || obtenerIndiceRareza() < 0)
    {
        return false;
    }
    if (_rareza == RarezaMejora::Comun)
    {
        return !_especial;
    }
    if (_rareza == RarezaMejora::Legendaria)
    {
        return _especial;
    }
    return true;
}

int OfertaArma::obtenerPorcentajeDano() const
{
    const int PORCENTAJES[] = {5, 10, 18, 25};
    if (!esValida())
    {
        return 0;
    }
    return PORCENTAJES[obtenerIndiceRareza()];
}

int OfertaArma::obtenerPorcentajeCadencia() const
{
    const int PORCENTAJES[] = {4, 8, 12, 18};
    if (!esValida() || (_especial && _rareza != RarezaMejora::Legendaria))
    {
        return 0;
    }
    return PORCENTAJES[obtenerIndiceRareza()];
}

bool OfertaArma::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    OfertaArma oferta = *this;
    if (!archivo(oferta._idArma, oferta._rareza, oferta._especial))
    {
        return false;
    }

    const bool vacia = oferta._idArma == 0 && oferta._rareza == RarezaMejora::Comun && !oferta._especial;
    if (!vacia && !oferta.esValida())
    {
        return false;
    }
    if (archivo.leyendo())
    {
        *this = oferta;
    }
    return true;
}

BonificacionesArma::BonificacionesArma()
{
    _porcentajeDano = 0;
    _porcentajeCadencia = 0;
    _especiales = 0;
}

int BonificacionesArma::obtenerPorcentajeDano() const
{
    return _porcentajeDano;
}

int BonificacionesArma::obtenerPorcentajeCadencia() const
{
    return _porcentajeCadencia;
}

int BonificacionesArma::obtenerEspeciales() const
{
    return _especiales;
}

bool BonificacionesArma::puedeMejorarEspecial(int idArma) const
{
    if (idArma < 1 || idArma > CANTIDAD_ARMAS_INVENTARIO)
    {
        return false;
    }
    if (idArma == 4)
    {
        return _especiales < 3;
    }
    return _especiales < 4;
}

int BonificacionesArma::sumarPorcentajes(int anterior, int aumento) const
{
    if (anterior > INT_MAX - aumento)
    {
        return INT_MAX;
    }
    return anterior + aumento;
}

bool BonificacionesArma::aplicarOferta(const OfertaArma& oferta)
{
    if (!oferta.esValida() ||
        (oferta.esEspecial() && !puedeMejorarEspecial(oferta.obtenerIdArma())))
    {
        return false;
    }

    _porcentajeDano = sumarPorcentajes(_porcentajeDano, oferta.obtenerPorcentajeDano());
    _porcentajeCadencia = sumarPorcentajes(_porcentajeCadencia, oferta.obtenerPorcentajeCadencia());
    if (oferta.esEspecial())
    {
        ++_especiales;
    }
    return true;
}

bool BonificacionesArma::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    BonificacionesArma bonos = *this;
    if (!archivo(bonos._porcentajeDano, bonos._porcentajeCadencia, bonos._especiales) ||
        bonos._porcentajeDano < 0 || bonos._porcentajeCadencia < 0 ||
        bonos._especiales < 0 || bonos._especiales > 4)
    {
        return false;
    }

    if (archivo.leyendo())
    {
        *this = bonos;
    }
    return true;
}

InventarioArmas::InventarioArmas()
{
    _disponibles[0] = true;
    _disponibles[1] = true;
    _disponibles[2] = true;
    _disponibles[3] = true;
    reiniciar();
}

InventarioArmas::InventarioArmas(bool metralletaDisponible, bool escopetaDisponible, bool canonDisponible)
{
    _disponibles[0] = true;
    _disponibles[1] = metralletaDisponible;
    _disponibles[2] = escopetaDisponible;
    _disponibles[3] = canonDisponible;
    reiniciar();
}

void InventarioArmas::reiniciar()
{
    _slots[0] = 1;
    _slots[1] = 0;
    for (int i = 0; i < CANTIDAD_ARMAS_INVENTARIO; ++i)
    {
        _bonificaciones[i] = BonificacionesArma();
    }
}

int InventarioArmas::obtenerIdSlot(int slot) const
{
    if (slot < 0 || slot >= CANTIDAD_SLOTS_INVENTARIO)
    {
        return 0;
    }
    return _slots[slot];
}

bool InventarioArmas::poseeArma(int idArma) const
{
    if (idArma < 1 || idArma > CANTIDAD_ARMAS_INVENTARIO)
    {
        return false;
    }
    for (int i = 0; i < CANTIDAD_SLOTS_INVENTARIO; ++i)
    {
        if (_slots[i] == idArma)
        {
            return true;
        }
    }
    return false;
}

bool InventarioArmas::puedeRecibirArma(int idArma) const
{
    if (idArma < 1 || idArma > CANTIDAD_ARMAS_INVENTARIO || !_disponibles[idArma - 1])
    {
        return false;
    }
    if (poseeArma(idArma))
    {
        return true;
    }
    return idArma != 1 && (_slots[1] == 0 || _slots[0] == 1);
}

bool InventarioArmas::reemplazaPistola(int idArma) const
{
    return puedeRecibirArma(idArma) && !poseeArma(idArma) &&
        _slots[1] != 0 && _slots[0] == 1;
}

bool InventarioArmas::puedeMejorarEspecial(int idArma) const
{
    return puedeRecibirArma(idArma) && _bonificaciones[idArma - 1].puedeMejorarEspecial(idArma);
}

bool InventarioArmas::puedeAplicarOferta(const OfertaArma& oferta) const
{
    const int idArma = oferta.obtenerIdArma();
    return oferta.esValida() && puedeRecibirArma(idArma) &&
        (!oferta.esEspecial() || _bonificaciones[idArma - 1].puedeMejorarEspecial(idArma));
}

bool InventarioArmas::aplicarOferta(const OfertaArma& oferta, bool confirmarReemplazo)
{
    const int idArma = oferta.obtenerIdArma();
    if (!puedeRecibirArma(idArma) ||
        (reemplazaPistola(idArma) && !confirmarReemplazo))
    {
        return false;
    }
    if (!_bonificaciones[idArma - 1].aplicarOferta(oferta))
    {
        return false;
    }

    if (!poseeArma(idArma))
    {
        if (_slots[1] == 0)
        {
            _slots[1] = idArma;
        }
        else
        {
            _slots[0] = idArma;
            _bonificaciones[0] = BonificacionesArma();
        }
    }
    return true;
}

BonificacionesArma InventarioArmas::obtenerBonificaciones(int idArma) const
{
    if (idArma < 1 || idArma > CANTIDAD_ARMAS_INVENTARIO)
    {
        return BonificacionesArma();
    }
    return _bonificaciones[idArma - 1];
}

bool InventarioArmas::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    int primero = _slots[0];
    int segundo = _slots[1];
    if (!archivo(primero, segundo))
    {
        return false;
    }

    BonificacionesArma bonificaciones[CANTIDAD_ARMAS_INVENTARIO];
    for (int i = 0; i < CANTIDAD_ARMAS_INVENTARIO; ++i)
    {
        bonificaciones[i] = _bonificaciones[i];
        if (!bonificaciones[i].transferirEstado(archivo))
        {
            return false;
        }
    }
    if (primero < 1 || primero > CANTIDAD_ARMAS_INVENTARIO || !_disponibles[primero - 1] ||
        segundo < 0 || segundo > CANTIDAD_ARMAS_INVENTARIO || segundo == 1 || primero == segundo)
    {
        return false;
    }
    if (segundo == 0 && primero != 1)
    {
        return false;
    }
    if (segundo != 0 && !_disponibles[segundo - 1])
    {
        return false;
    }

    if (archivo.leyendo())
    {
        _slots[0] = primero;
        _slots[1] = segundo;
        for (int i = 0; i < CANTIDAD_ARMAS_INVENTARIO; ++i)
        {
            _bonificaciones[i] = bonificaciones[i];
        }
    }
    return true;
}
