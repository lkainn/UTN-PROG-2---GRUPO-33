#ifndef INVENTARIO_ARMAS_H
#define INVENTARIO_ARMAS_H

class ArchivoPartidaEnCurso;

const int CANTIDAD_ARMAS_INVENTARIO = 4;
const int CANTIDAD_SLOTS_INVENTARIO = 2;

enum class RarezaMejora
{
    Comun,
    Rara,
    Epica,
    Legendaria
};

class OfertaArma
{
public:
    OfertaArma(int idArma = 0, RarezaMejora rareza = RarezaMejora::Comun,
               bool especial = false);

    int obtenerIdArma() const;
    RarezaMejora obtenerRareza() const;
    const char* obtenerNombreRareza() const;
    bool esEspecial() const;
    int obtenerPorcentajeDano() const;
    int obtenerPorcentajeCadencia() const;
    bool esValida() const;
    bool transferirEstado(ArchivoPartidaEnCurso& archivo);

private:
    int obtenerIndiceRareza() const;

    int _idArma;
    RarezaMejora _rareza;
    bool _especial;
};

class BonificacionesArma
{
public:
    BonificacionesArma();

    int obtenerPorcentajeDano() const;
    int obtenerPorcentajeCadencia() const;
    int obtenerEspeciales() const;
    bool puedeMejorarEspecial(int idArma) const;
    bool aplicarOferta(const OfertaArma& oferta);
    bool transferirEstado(ArchivoPartidaEnCurso& archivo);

private:
    int sumarPorcentajes(int anterior, int aumento) const;

    int _porcentajeDano;
    int _porcentajeCadencia;
    int _especiales;
};

class InventarioArmas
{
public:
    bool transferirEstado(ArchivoPartidaEnCurso& archivo);
    InventarioArmas();
    InventarioArmas(bool metralletaDisponible, bool escopetaDisponible, bool canonDisponible);
    void reiniciar();
    int obtenerIdSlot(int slot) const;
    bool poseeArma(int idArma) const;
    bool puedeRecibirArma(int idArma) const;
    bool reemplazaPistola(int idArma) const;
    bool puedeMejorarEspecial(int idArma) const;
    bool puedeAplicarOferta(const OfertaArma& oferta) const;
    bool aplicarOferta(const OfertaArma& oferta, bool confirmarReemplazo = false);
    BonificacionesArma obtenerBonificaciones(int idArma) const;

private:
    int _slots[CANTIDAD_SLOTS_INVENTARIO];
    BonificacionesArma _bonificaciones[CANTIDAD_ARMAS_INVENTARIO];
    bool _disponibles[CANTIDAD_ARMAS_INVENTARIO];
};

#endif // INVENTARIO_ARMAS_H
