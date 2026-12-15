#include "Partida.h"
#include "ArchivoPartidaEnCurso.h"

const int Partida::PUNTOS_POR_ENEMIGO = 10;
const int Partida::PUNTOS_POR_CHATARRA = 2;
const int Partida::PUNTOS_POR_VICTORIA = 5000;

Partida::Partida(int idJugador)
{
    _idPartida = 0; // Lo asigna ArchivoPartidas al guardar
    _idJugador = idJugador;
    _puntaje = 0;
    _nivelAlcanzado = 1;
    _enemigosEliminados = 0;
    _chatarraObtenida = 0;
    _duracionSegundos = 0.0f;
    _resultado = ResultadoPartida::EnCurso;
}

void Partida::actualizar(float dt)
{
    if (_resultado != ResultadoPartida::EnCurso)
    {
        return;
    }
    if (dt > 0.0f)
    {
        _duracionSegundos += dt;
    }
}

void Partida::registrarEliminados(int cantidad)
{
    if (cantidad <= 0)
    {
        return;
    }
    _enemigosEliminados += cantidad;
    recalcularPuntaje();
}

void Partida::registrarChatarra(int cantidad)
{
    if (cantidad <= 0)
    {
        return;
    }
    _chatarraObtenida += cantidad;
    recalcularPuntaje();
}

void Partida::registrarNivel(int nivel)
{
    if (nivel > _nivelAlcanzado)
    {
        _nivelAlcanzado = nivel;
        recalcularPuntaje();
    }
}

void Partida::marcarVictoria()
{
    if (_resultado == ResultadoPartida::EnCurso)
    {
        _resultado = ResultadoPartida::Victoria;
        recalcularPuntaje();
    }
}

void Partida::marcarDerrota()
{
    if (_resultado == ResultadoPartida::EnCurso)
    {
        _resultado = ResultadoPartida::Derrota;
    }
}

bool Partida::estaEnCurso() const
{
    return _resultado == ResultadoPartida::EnCurso;
}

ResultadoPartida Partida::obtenerResultado() const
{
    return _resultado;
}

bool Partida::fueVictoria() const
{
    return _resultado == ResultadoPartida::Victoria;
}

int Partida::obtenerIdPartida() const
{
    return _idPartida;
}

int Partida::obtenerIdJugador() const
{
    return _idJugador;
}

int Partida::obtenerPuntaje() const
{
    return _puntaje;
}

int Partida::obtenerNivelAlcanzado() const
{
    return _nivelAlcanzado;
}

int Partida::obtenerEnemigosEliminados() const
{
    return _enemigosEliminados;
}

int Partida::obtenerChatarraObtenida() const
{
    return _chatarraObtenida;
}

int Partida::obtenerDuracionSegundos() const
{
    return (int)_duracionSegundos;
}

void Partida::asignarIdPartida(int id)
{
    if (id > 0)
    {
        _idPartida = id;
    }
}

void Partida::recalcularPuntaje()
{
    long long total = 0;
    total += (long long)_enemigosEliminados * PUNTOS_POR_ENEMIGO;
    total += (long long)_chatarraObtenida * PUNTOS_POR_CHATARRA;

    if (_resultado == ResultadoPartida::Victoria)
    {
        total += PUNTOS_POR_VICTORIA;
    }

    const long long MAXIMO = 2147483647LL; // Mayor entero que entra en Partidas.dat
    if (total > MAXIMO)
    {
        total = MAXIMO;
    }
    _puntaje = (int)total;
}

bool Partida::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    if (!archivo(_idPartida, _idJugador, _nivelAlcanzado, _enemigosEliminados,
                 _chatarraObtenida, _duracionSegundos, _resultado) ||
        _idPartida < 0 || _idJugador < 1 || _nivelAlcanzado < 1 || _enemigosEliminados < 0 ||
        _chatarraObtenida < 0 || _duracionSegundos < 0.0f || _duracionSegundos >= 1.0e9f ||
        (_resultado != ResultadoPartida::EnCurso && _resultado != ResultadoPartida::Victoria))
    {
        return false;
    }
    if (archivo.leyendo())
    {
        recalcularPuntaje();
    }
    return true;
}
