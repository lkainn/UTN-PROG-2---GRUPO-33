#ifndef ARCHIVO_JUGADORES_H
#define ARCHIVO_JUGADORES_H

#include <cstdio>

class RegistroJugador
{
public:
    RegistroJugador(int nivelMaximo = 1, int puntajeMaximo = 0, int chatarraTotal = 0);

    int obtenerNivelMaximo() const;
    int obtenerPuntajeMaximo() const;
    int obtenerChatarraTotal() const;

    void establecerNivelMaximo(int nivelMaximo);
    void establecerPuntajeMaximo(int puntajeMaximo);
    void establecerChatarraTotal(int chatarraTotal);

    bool esValido() const;

private:
    int _nivelMaximo;
    int _puntajeMaximo;
    int _chatarraTotal;
};

class ArchivoJugadores
{
public:
    bool guardar(const RegistroJugador& registro) const;
    RegistroJugador leer() const;

private:
    bool obtenerRuta(char* ruta, int capacidad) const;
};

#endif
