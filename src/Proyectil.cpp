#include "Proyectil.h"

#include "ArchivoPartidaEnCurso.h"

#include <cfloat>
#include <cmath>

const int MAXIMO_ENEMIGOS_IMPACTADOS = 64;

ImpactoProyectil::ImpactoProyectil(int primeraParte, int segundaParte)
    : _primeraParte(primeraParte), _segundaParte(segundaParte)
{
}

bool ImpactoProyectil::coincideCon(int primeraParte, int segundaParte) const
{
    return _primeraParte == primeraParte && _segundaParte == segundaParte;
}

bool ImpactoProyectil::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    return archivo(_primeraParte, _segundaParte);
}

Proyectil::Proyectil(Posicion posicion, float velocidadX, float velocidadY,
                     float ancho, float alto, int dano, int idArma,
                     int maximoImpactos)
    : _posicion(posicion),
      _velocidadX(velocidadX),
      _velocidadY(velocidadY),
      _ancho(ancho),
      _alto(alto),
      _dano(dano),
      _activo(false),
      _idArma(idArma),
      _impactosRestantes(maximoImpactos)
{
    if (!esFinito(_ancho) || _ancho <= 0.0f)
    {
        _ancho = 0.0f;
    }
    if (!esFinito(_alto) || _alto <= 0.0f)
    {
        _alto = 0.0f;
    }
    if (_idArma < 0)
    {
        _idArma = 0;
    }
    if (_impactosRestantes < 1)
    {
        _impactosRestantes = 1;
    }
    else if (_impactosRestantes > 6)
    {
        _impactosRestantes = 6;
    }

    _activo = esFinito(_posicion.obtenerX()) && esFinito(_posicion.obtenerY()) &&
              esFinito(_velocidadX) && esFinito(_velocidadY) &&
              _ancho > 0.0f && _alto > 0.0f;
}

void Proyectil::actualizar(float segundos)
{
    if (!_activo || !esFinito(segundos) || segundos <= 0.0f)
    {
        return;
    }

    const float paso = obtenerVelocidad() * segundos;
    if (!esFinito(paso))
    {
        desactivar();
        return;
    }
    if (paso <= 0.0f)
    {
        return;
    }

    float fraccion = 1.0f;
    if (_alcanceLimitado)
    {
        if (paso >= _distanciaRestante)
        {
            fraccion = _distanciaRestante / paso;
            _distanciaRestante = 0.0f;
            desactivar();
        }
        else
        {
            _distanciaRestante -= paso;
        }
    }

    _posicion.desplazar(_velocidadX * segundos * fraccion, _velocidadY * segundos * fraccion);
}

void Proyectil::limitarAlcance(float alcance)
{
    if (!esFinito(alcance) || alcance <= 0.0f)
    {
        desactivar();
        return;
    }

    _alcanceLimitado = true;
    _distanciaRestante = alcance;
}

void Proyectil::desactivar()
{
    _activo = false;
}

void Proyectil::desviar(float angulo)
{
    if (!_activo || !esFinito(angulo))
    {
        return;
    }

    const float direccion = obtenerAngulo() + angulo;
    const float velocidad = obtenerVelocidad();
    _velocidadX = std::cos(direccion) * velocidad;
    _velocidadY = std::sin(direccion) * velocidad;
}

bool Proyectil::registrarImpacto(int primeraParte, int segundaParte)
{
    if (!_activo || (primeraParte == 0 && segundaParte == 0) || yaImpacto(primeraParte, segundaParte) ||
        _enemigosImpactados.size() == MAXIMO_ENEMIGOS_IMPACTADOS)
    {
        return false;
    }

    if (!_trayectoRebote)
    {
        --_impactosRestantes;
    }
    _trayectoRebote = false;
    if (!puedeRebotar())
    {
        terminarImpacto();
    }
    if (_activo)
    {
        _enemigosImpactados.push_back(ImpactoProyectil(primeraParte, segundaParte));
    }
    return true;
}

bool Proyectil::yaImpacto(int primeraParte, int segundaParte) const
{
    for (std::size_t i = 0; i < _enemigosImpactados.size(); ++i)
    {
        if (_enemigosImpactados[i].coincideCon(primeraParte, segundaParte))
        {
            return true;
        }
    }
    return false;
}

void Proyectil::configurarRebotes(int cantidad)
{
    if (cantidad < 0)
    {
        cantidad = 0;
    }
    else if (cantidad > 3)
    {
        cantidad = 3;
    }

    _rebotesRestantes = cantidad;
}

bool Proyectil::puedeRebotar() const
{
    return _activo && _rebotesRestantes > 0;
}

bool Proyectil::rebotarHacia(Posicion objetivo)
{
    const float dx = objetivo.obtenerX() - _posicion.obtenerX();
    const float dy = objetivo.obtenerY() - _posicion.obtenerY();
    const double x = dx;
    const double y = dy;
    const float distancia = std::sqrt(x * x + y * y);
    const float velocidad = obtenerVelocidad();
    if (!puedeRebotar() || !esFinito(distancia) || distancia <= 0.0f || velocidad <= 0.0f)
    {
        return false;
    }

    _velocidadX = dx / distancia * velocidad;
    _velocidadY = dy / distancia * velocidad;
    _dano = _dano * 0.70f;
    if (_dano < 1)
    {
        _dano = 1;
    }
    --_rebotesRestantes;
    _trayectoRebote = true;
    return true;
}

void Proyectil::terminarImpacto()
{
    if (!_trayectoRebote && _impactosRestantes == 0)
    {
        desactivar();
    }
}

bool Proyectil::tieneAlcanceLimitado() const
{
    return _alcanceLimitado;
}

float Proyectil::obtenerDistanciaRestante() const
{
    return _distanciaRestante;
}

float Proyectil::obtenerVelocidad() const
{
    const double x = _velocidadX;
    const double y = _velocidadY;
    return std::sqrt(x * x + y * y);
}

float Proyectil::obtenerAngulo() const
{
    return std::atan2(_velocidadY, _velocidadX);
}

int Proyectil::obtenerIdArma() const
{
    return _idArma;
}

Posicion Proyectil::obtenerPosicion() const
{
    return _posicion;
}

FormaColision Proyectil::obtenerFormaColision() const
{
    return {_posicion.obtenerX(), _posicion.obtenerY(), _ancho, _alto};
}

int Proyectil::obtenerDano() const
{
    return _dano;
}

bool Proyectil::estaActivo() const
{
    return _activo;
}

bool Proyectil::esFinito(float valor) const
{
    return valor >= -FLT_MAX && valor <= FLT_MAX;
}

bool Proyectil::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    if (!archivo(_posicion, _velocidadX, _velocidadY, _ancho, _alto, _dano, _activo,
                 _idArma, _impactosRestantes, _rebotesRestantes, _trayectoRebote,
                 _alcanceLimitado, _distanciaRestante) ||
        _ancho <= 0.0f || _alto <= 0.0f || _dano < 0 || _idArma < 0 || _idArma > 4 ||
        _impactosRestantes < 0 || _impactosRestantes > 6 || _rebotesRestantes < 0 ||
        _distanciaRestante < 0.0f)
    {
        return false;
    }

    if (sizeof(int) != 4 || !archivo.lista(_enemigosImpactados, MAXIMO_ENEMIGOS_IMPACTADOS))
    {
        return false;
    }

    if (!_alcanceLimitado)
    {
        _distanciaRestante = 0.0f;
    }
    return true;
}
