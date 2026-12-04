#include "ArchivoJugadores.h"

#include "CarpetaDatos.h"

#include <climits>
#include <cstdio>

const char NOMBRE_ARCHIVO_JUGADORES[] = "Jugadores.dat";
const int CAPACIDAD_RUTA_JUGADORES = 512;

RegistroJugador::RegistroJugador(int nivelMaximo, int puntajeMaximo, int chatarraTotal)
{
    _nivelMaximo = nivelMaximo;
    _puntajeMaximo = puntajeMaximo;
    _chatarraTotal = chatarraTotal;
}

int RegistroJugador::obtenerNivelMaximo() const
{
    return _nivelMaximo;
}

int RegistroJugador::obtenerPuntajeMaximo() const
{
    return _puntajeMaximo;
}

int RegistroJugador::obtenerChatarraTotal() const
{
    return _chatarraTotal;
}

void RegistroJugador::establecerNivelMaximo(int nivelMaximo)
{
    _nivelMaximo = nivelMaximo;
}

void RegistroJugador::establecerPuntajeMaximo(int puntajeMaximo)
{
    _puntajeMaximo = puntajeMaximo;
}

void RegistroJugador::establecerChatarraTotal(int chatarraTotal)
{
    _chatarraTotal = chatarraTotal;
}

bool RegistroJugador::esValido() const
{
    const int nivelTope = (INT_MAX - 100) / 50;
    return _nivelMaximo >= 1 && _nivelMaximo <= nivelTope &&
           _puntajeMaximo >= 0 && _chatarraTotal >= 0;
}

bool ArchivoJugadores::obtenerRuta(char* ruta, int capacidad) const
{
    const int cantidad = std::snprintf(ruta, capacidad, "%s/%s",
                                       obtenerCarpetaDatos(), NOMBRE_ARCHIVO_JUGADORES);
    return cantidad >= 0 && cantidad < capacidad;
}

bool ArchivoJugadores::guardar(const RegistroJugador& registro) const
{
    if (!registro.esValido())
    {
        return false;
    }

    char ruta[CAPACIDAD_RUTA_JUGADORES];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_JUGADORES))
    {
        return false;
    }

    asegurarCarpetaDatos();
    FILE* archivo = fopen(ruta, "wb");
    if (archivo == NULL)
    {
        return false;
    }

    const bool escrito = fwrite(&registro, sizeof(RegistroJugador), 1, archivo) == 1;
    const bool cerrado = fclose(archivo) == 0;
    return escrito && cerrado;
}

RegistroJugador ArchivoJugadores::leer() const
{
    const RegistroJugador inicial(1, 0, 0);

    char ruta[CAPACIDAD_RUTA_JUGADORES];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_JUGADORES))
    {
        return inicial;
    }

    FILE* archivo = fopen(ruta, "rb");
    if (archivo == NULL)
    {
        return inicial;
    }

    RegistroJugador registro;
    const bool leido = fread(&registro, sizeof(RegistroJugador), 1, archivo) == 1;
    const bool finDeArchivo = fgetc(archivo) == EOF && !ferror(archivo);
    fclose(archivo);

    if (leido && finDeArchivo && registro.esValido())
    {
        return registro;
    }
    return inicial;
}
