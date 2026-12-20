#ifndef ARCHIVO_PARTIDAS_H
#define ARCHIVO_PARTIDAS_H

#include "Partida.h"

#include <cstdio>
#include <vector>

class RegistroPartida
{
public:
    RegistroPartida(int idPartida = 0, int idJugador = 0, int puntaje = 0,
                    int nivelAlcanzado = 1, int enemigosEliminados = 0,
                    int chatarraObtenida = 0, int duracionSegundos = 0,
                    bool victoria = false);

    int obtenerIdPartida() const;
    int obtenerIdJugador() const;
    int obtenerPuntaje() const;
    int obtenerNivelAlcanzado() const;
    int obtenerEnemigosEliminados() const;
    int obtenerChatarraObtenida() const;
    int obtenerDuracionSegundos() const;
    bool fueVictoria() const;

    bool esValido() const;

private:
    int _idPartida;
    int _idJugador;
    int _puntaje;
    int _nivelAlcanzado;
    int _enemigosEliminados;
    int _chatarraObtenida;
    int _duracionSegundos;
    bool _victoria;
};

// Historial de partidas jugadas, en datos/Partidas.dat.
class ArchivoPartidas
{
public:
    static const char* RUTA;

    // Agrega el resultado al final del historial y le asigna su numero de registro.
    bool agregar(Partida& partida) const;

    // Lee un registro puntual usando su posicion (empezando en 0) con fseek.
    bool leer(int pos, RegistroPartida& registro) const;

    // Carga hasta "capacidad" registros validos en un vector (estatico o dinamico).
    int leerTodos(RegistroPartida* registros, int capacidad) const;

    // Devuelve todos los registros validos del historial en un vector.
    std::vector<RegistroPartida> leerTodas() const;

    // Cantidad de registros guardados usando fseek al final y ftell.
    int cantidadRegistros() const;

    // Calcula el mejor puntaje del historial usando memoria dinamica (new[] / delete[]).
    int mejorPuntaje() const;

    // Borra el historial dejando el archivo en 0 bytes.
    bool vaciar() const;

private:
    bool obtenerRuta(char* ruta, int capacidad) const;
    bool leerRegistro(FILE* archivo, RegistroPartida& registro) const;
    bool escribirRegistro(FILE* archivo, const RegistroPartida& registro) const;
};

#endif
