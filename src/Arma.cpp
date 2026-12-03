#include "Arma.h"
#include "ArchivoPartidaEnCurso.h"

#include <cfloat>
#include <climits>
#include <cmath>

Arma::Arma(int id, const char* nombre, int dano, float velocidadAtaque,
           float alcance, int nivelMaximo, int cantidadProyectiles,
           float dispersion, int maximoImpactos)
    : _id(id),
      _nombre{},
      _dano(dano),
      _velocidadAtaque(velocidadAtaque),
      _alcance(alcance),
      _nivelActual(0),
      _nivelMaximo(nivelMaximo),
      _tiempoRestante(0.0f),
      _cantidadProyectiles(cantidadProyectiles),
      _dispersion(dispersion),
      _maximoImpactos(maximoImpactos)
{
    if (_id < 0)
    {
        _id = 0;
    }
    if (_dano < 0)
    {
        _dano = 0;
    }
    if (!(_velocidadAtaque > 0.0f && _velocidadAtaque <= FLT_MAX))
    {
        _velocidadAtaque = 0.0f;
    }
    if (!(_alcance > 0.0f && _alcance <= FLT_MAX))
    {
        _alcance = 0.0f;
    }
    if (_nivelMaximo > 0)
    {
        _nivelActual = 1;
    }
    else
    {
        _nivelMaximo = 0;
    }
    if (_cantidadProyectiles < 1)
    {
        _cantidadProyectiles = 1;
    }
    else if (_cantidadProyectiles > 9)
    {
        _cantidadProyectiles = 9;
    }
    if (!(_dispersion >= 0.0f && _dispersion <= 3.14159265f))
    {
        _dispersion = 0.0f;
    }
    if (_maximoImpactos < 1)
    {
        _maximoImpactos = 1;
    }
    else if (_maximoImpactos > 6)
    {
        _maximoImpactos = 6;
    }

    if (nombre != nullptr)
    {
        for (std::size_t i = 0; i < sizeof(_nombre) - 1 && nombre[i] != '\0'; ++i)
        {
            _nombre[i] = nombre[i];
        }
    }
}

void Arma::actualizar(float segundos)
{
    if (!(segundos > 0.0f && segundos <= FLT_MAX))
    {
        return;
    }

    if (segundos >= _tiempoRestante)
    {
        _tiempoRestante = 0.0f;
    }
    else
    {
        _tiempoRestante -= segundos;
    }
}

bool Arma::intentarDisparar(Proyectil& proyectil, Posicion origen,
                            Posicion objetivo, float velocidadProyectil,
                            float anchoProyectil, float altoProyectil)
{
    if (!puedeDisparar() || proyectil.estaActivo() ||
        !(velocidadProyectil > 0.0f && velocidadProyectil <= FLT_MAX))
    {
        return false;
    }

    const float diferenciaX = objetivo.obtenerX() - origen.obtenerX();
    const float diferenciaY = objetivo.obtenerY() - origen.obtenerY();
    const double x = diferenciaX;
    const double y = diferenciaY;
    const float distancia = std::sqrt(x * x + y * y);
    if (!(distancia > 0.0f && distancia <= _alcance))
    {
        return false;
    }

    const float velocidadX = diferenciaX / distancia * velocidadProyectil;
    const float velocidadY = diferenciaY / distancia * velocidadProyectil;
    const Posicion posicionInicial{
        origen.obtenerX() - anchoProyectil / 2.0f,
        origen.obtenerY() - altoProyectil / 2.0f
    };

    Proyectil nuevoProyectil(posicionInicial, velocidadX, velocidadY,
                             anchoProyectil, altoProyectil, obtenerDano(), _id, obtenerMaximoImpactos());
    nuevoProyectil.limitarAlcance(_alcance);
    if (!nuevoProyectil.estaActivo())
    {
        return false;
    }

    proyectil = nuevoProyectil;
    _tiempoRestante = 1.0f / obtenerVelocidadAtaque();
    return true;
}

bool Arma::intentarDispararRafaga(std::vector<Proyectil>& proyectiles, Posicion origen,
                                Posicion objetivo, float velocidadProyectil,
                                float anchoProyectil, float altoProyectil)
{
    Proyectil central({0.0f, 0.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    if (!intentarDisparar(central, origen, objetivo, velocidadProyectil,
                         anchoProyectil, altoProyectil))
    {
        return false;
    }
    // El disparo central valida toda la descarga y consume una sola recarga.
    const int cantidad = obtenerCantidadProyectiles();
    float dispersion = 0.1745329f;
    if (_dispersion > 0.0f)
    {
        dispersion = _dispersion;
    }
    for (int indice = 0; indice < cantidad; ++indice)
    {
        Proyectil perdigon = central;
        if (cantidad > 1)
        {
            const float angulo = -dispersion / 2.0f +
                dispersion * indice / (cantidad - 1);
            perdigon.desviar(angulo);
        }
        proyectiles.push_back(perdigon);
    }
    return true;
}

void Arma::reiniciar() {
    _tiempoRestante = 0.0f;
}

int Arma::obtenerId() const {
    return _id;
}

const char* Arma::obtenerNombre() const {
    return _nombre;
}

int Arma::obtenerDano() const
{
    const double dano = _dano * (100.0 + _porcentajeDano);
    if (dano >= INT_MAX * 100.0)
    {
        return INT_MAX;
    }

    const int parteEntera = dano / 100.0;
    if (parteEntera * 100.0 < dano)
    {
        return parteEntera + 1;
    }
    return parteEntera;
}

float Arma::obtenerVelocidadAtaque() const {
    return _velocidadAtaque * (1.0f + 0.01f * _porcentajeCadencia);
}

void Arma::configurarMejoras(int porcentajeDano, int porcentajeCadencia, int especiales)
{
    const float anterior = obtenerVelocidadAtaque();
    _porcentajeDano = porcentajeDano;
    if (_porcentajeDano < 0)
    {
        _porcentajeDano = 0;
    }
    _porcentajeCadencia = porcentajeCadencia;
    if (_porcentajeCadencia < 0)
    {
        _porcentajeCadencia = 0;
    }

    int maximoEspeciales = 4;
    if (_id == 4)
    {
        maximoEspeciales = 3;
    }
    _especiales = especiales;
    if (_especiales < 0)
    {
        _especiales = 0;
    }
    else if (_especiales > maximoEspeciales)
    {
        _especiales = maximoEspeciales;
    }

    const float actual = obtenerVelocidadAtaque();
    if (anterior > 0.0f && actual > 0.0f)
    {
        _tiempoRestante *= anterior / actual;
    }
}

float Arma::obtenerAlcance() const {
    return _alcance;
}

int Arma::obtenerCantidadProyectiles() const
{
    if (_id == 4)
    {
        return _cantidadProyectiles;
    }
    int maximo = 9;
    if (_id == 1 || _id == 2)
    {
        maximo = 5;
    }
    const int cantidad = _cantidadProyectiles + _especiales;
    if (cantidad > maximo)
    {
        return maximo;
    }
    return cantidad;
}

int Arma::obtenerMaximoImpactos() const
{
    int impactos = _maximoImpactos;
    if (_id == 4)
    {
        impactos += _especiales;
    }
    if (impactos > 6)
    {
        return 6;
    }
    return impactos;
}

int Arma::obtenerNivelActual() const {
    return _nivelActual;
}

int Arma::obtenerNivelMaximo() const {
    return _nivelMaximo;
}

bool Arma::puedeDisparar() const {
    return _dano > 0 && _velocidadAtaque > 0.0f && _tiempoRestante <= 0.0f;
}

bool Arma::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    return archivo(_tiempoRestante, _nivelActual, _porcentajeDano, _porcentajeCadencia, _especiales) &&
        _tiempoRestante >= 0.0f && _nivelActual >= 0 && _nivelActual <= _nivelMaximo &&
        _porcentajeDano >= 0 && _porcentajeCadencia >= 0 && _especiales >= 0 && _especiales <= 4;
}
