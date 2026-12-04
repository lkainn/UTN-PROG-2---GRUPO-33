#include "ArchivoPartidas.h"

#include "CarpetaDatos.h"

#include <cstdio>

const char* ArchivoPartidas::RUTA = "datos/Partidas.dat";

const char NOMBRE_ARCHIVO_PARTIDAS[] = "Partidas.dat";
const int CAPACIDAD_RUTA_PARTIDAS = 512;
const int TAMANIO_REGISTRO_PARTIDA = 32;

RegistroPartida::RegistroPartida(int idPartida, int idJugador, int puntaje,
                                 int nivelAlcanzado, int enemigosEliminados,
                                 int chatarraObtenida, int duracionSegundos,
                                 bool victoria)
{
    _idPartida = idPartida;
    _idJugador = idJugador;
    _puntaje = puntaje;
    _nivelAlcanzado = nivelAlcanzado;
    _enemigosEliminados = enemigosEliminados;
    _chatarraObtenida = chatarraObtenida;
    _duracionSegundos = duracionSegundos;
    _victoria = victoria;
}

int RegistroPartida::obtenerIdPartida() const
{
    return _idPartida;
}

int RegistroPartida::obtenerIdJugador() const
{
    return _idJugador;
}

int RegistroPartida::obtenerPuntaje() const
{
    return _puntaje;
}

int RegistroPartida::obtenerNivelAlcanzado() const
{
    return _nivelAlcanzado;
}

int RegistroPartida::obtenerEnemigosEliminados() const
{
    return _enemigosEliminados;
}

int RegistroPartida::obtenerChatarraObtenida() const
{
    return _chatarraObtenida;
}

int RegistroPartida::obtenerDuracionSegundos() const
{
    return _duracionSegundos;
}

bool RegistroPartida::fueVictoria() const
{
    return _victoria;
}

bool RegistroPartida::esValido() const
{
    return _idPartida > 0 && _idJugador > 0 && _puntaje >= 0 &&
           _nivelAlcanzado >= 1 && _enemigosEliminados >= 0 &&
           _chatarraObtenida >= 0 && _duracionSegundos >= 0;
}

bool ArchivoPartidas::obtenerRuta(char* ruta, int capacidad) const
{
    const int cantidad = std::snprintf(ruta, capacidad, "%s/%s",
                                       obtenerCarpetaDatos(), NOMBRE_ARCHIVO_PARTIDAS);
    return cantidad >= 0 && cantidad < capacidad;
}

bool ArchivoPartidas::leerRegistro(FILE* archivo, RegistroPartida& registro) const
{
    int idPartida = 0;
    int idJugador = 0;
    int puntaje = 0;
    int nivelAlcanzado = 0;
    int enemigosEliminados = 0;
    int chatarraObtenida = 0;
    int duracionSegundos = 0;
    char estadoVictoria[4] = {0, 0, 0, 0};

    // Cada registro ocupa 32 bytes: 7 enteros (28 bytes) + 1 byte booleano + 3 de relleno.
    if (fread(&idPartida, sizeof(int), 1, archivo) != 1 ||
        fread(&idJugador, sizeof(int), 1, archivo) != 1 ||
        fread(&puntaje, sizeof(int), 1, archivo) != 1 ||
        fread(&nivelAlcanzado, sizeof(int), 1, archivo) != 1 ||
        fread(&enemigosEliminados, sizeof(int), 1, archivo) != 1 ||
        fread(&chatarraObtenida, sizeof(int), 1, archivo) != 1 ||
        fread(&duracionSegundos, sizeof(int), 1, archivo) != 1 ||
        fread(estadoVictoria, sizeof(estadoVictoria), 1, archivo) != 1)
    {
        return false;
    }

    if (estadoVictoria[0] != 0 && estadoVictoria[0] != 1)
    {
        return false;
    }

    RegistroPartida leido(idPartida, idJugador, puntaje, nivelAlcanzado,
                          enemigosEliminados, chatarraObtenida,
                          duracionSegundos, estadoVictoria[0] == 1);
    if (!leido.esValido())
    {
        return false;
    }

    registro = leido;
    return true;
}

bool ArchivoPartidas::escribirRegistro(FILE* archivo, const RegistroPartida& registro) const
{
    const int idPartida = registro.obtenerIdPartida();
    const int idJugador = registro.obtenerIdJugador();
    const int puntaje = registro.obtenerPuntaje();
    const int nivelAlcanzado = registro.obtenerNivelAlcanzado();
    const int enemigosEliminados = registro.obtenerEnemigosEliminados();
    const int chatarraObtenida = registro.obtenerChatarraObtenida();
    const int duracionSegundos = registro.obtenerDuracionSegundos();
    char estadoVictoria[4] = {0, 0, 0, 0};
    if (registro.fueVictoria())
    {
        estadoVictoria[0] = 1;
    }

    return fwrite(&idPartida, sizeof(int), 1, archivo) == 1 &&
           fwrite(&idJugador, sizeof(int), 1, archivo) == 1 &&
           fwrite(&puntaje, sizeof(int), 1, archivo) == 1 &&
           fwrite(&nivelAlcanzado, sizeof(int), 1, archivo) == 1 &&
           fwrite(&enemigosEliminados, sizeof(int), 1, archivo) == 1 &&
           fwrite(&chatarraObtenida, sizeof(int), 1, archivo) == 1 &&
           fwrite(&duracionSegundos, sizeof(int), 1, archivo) == 1 &&
           fwrite(estadoVictoria, sizeof(estadoVictoria), 1, archivo) == 1;
}

int ArchivoPartidas::cantidadRegistros() const
{
    char ruta[CAPACIDAD_RUTA_PARTIDAS];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_PARTIDAS))
    {
        return -1;
    }

    FILE* archivo = fopen(ruta, "rb");
    if (archivo == NULL)
    {
        return 0;
    }

    if (fseek(archivo, 0, SEEK_END) != 0)
    {
        fclose(archivo);
        return -1;
    }
    const long bytes = ftell(archivo);
    fclose(archivo);

    if (bytes < 0 || bytes % TAMANIO_REGISTRO_PARTIDA != 0)
    {
        return -1;
    }
    return (int)(bytes / TAMANIO_REGISTRO_PARTIDA);
}

bool ArchivoPartidas::leer(int pos, RegistroPartida& registro) const
{
    if (pos < 0)
    {
        return false;
    }

    char ruta[CAPACIDAD_RUTA_PARTIDAS];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_PARTIDAS))
    {
        return false;
    }

    FILE* archivo = fopen(ruta, "rb");
    if (archivo == NULL)
    {
        return false;
    }

    const long desplazamiento = (long)pos * TAMANIO_REGISTRO_PARTIDA;
    bool leido = false;
    if (fseek(archivo, desplazamiento, SEEK_SET) == 0)
    {
        leido = leerRegistro(archivo, registro);
    }
    fclose(archivo);
    return leido;
}

bool ArchivoPartidas::agregar(Partida& partida) const
{
    // Solo se guardan partidas terminadas y que todavia no tengan ID asignado.
    if (partida.estaEnCurso() || partida.obtenerIdPartida() > 0)
    {
        return false;
    }

    const int cantidad = cantidadRegistros();
    if (cantidad < 0)
    {
        return false;
    }

    RegistroPartida registro(
        cantidad + 1,
        partida.obtenerIdJugador(),
        partida.obtenerPuntaje(),
        partida.obtenerNivelAlcanzado(),
        partida.obtenerEnemigosEliminados(),
        partida.obtenerChatarraObtenida(),
        partida.obtenerDuracionSegundos(),
        partida.fueVictoria()
    );
    if (!registro.esValido())
    {
        return false;
    }

    char ruta[CAPACIDAD_RUTA_PARTIDAS];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_PARTIDAS))
    {
        return false;
    }

    asegurarCarpetaDatos();

    // "ab" agrega al final sin pisar el historial anterior.
    FILE* archivo = fopen(ruta, "ab");
    if (archivo == NULL)
    {
        return false;
    }

    const bool escrito = escribirRegistro(archivo, registro);
    const bool cerrado = fclose(archivo) == 0;

    if (escrito && cerrado)
    {
        partida.asignarIdPartida(registro.obtenerIdPartida());
    }
    return escrito && cerrado;
}

int ArchivoPartidas::leerTodos(RegistroPartida* registros, int capacidad) const
{
    if (registros == NULL || capacidad <= 0)
    {
        return 0;
    }

    char ruta[CAPACIDAD_RUTA_PARTIDAS];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_PARTIDAS))
    {
        return 0;
    }

    FILE* archivo = fopen(ruta, "rb");
    if (archivo == NULL)
    {
        return 0;
    }

    int cantidadLeida = 0;
    RegistroPartida registro;
    while (cantidadLeida < capacidad && leerRegistro(archivo, registro))
    {
        registros[cantidadLeida] = registro;
        cantidadLeida++;
    }
    fclose(archivo);
    return cantidadLeida;
}

std::vector<RegistroPartida> ArchivoPartidas::leerTodas() const
{
    std::vector<RegistroPartida> historial;

    char ruta[CAPACIDAD_RUTA_PARTIDAS];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_PARTIDAS))
    {
        return historial;
    }

    FILE* archivo = fopen(ruta, "rb");
    if (archivo == NULL)
    {
        return historial;
    }

    // Lee de a un registro y descarta los corruptos o incompletos al final.
    while (!feof(archivo))
    {
        const long inicio = ftell(archivo);
        RegistroPartida registro;
        if (leerRegistro(archivo, registro))
        {
            historial.push_back(registro);
        }
        else
        {
            if (feof(archivo) || inicio < 0)
            {
                break;
            }
            if (fseek(archivo, inicio + TAMANIO_REGISTRO_PARTIDA, SEEK_SET) != 0)
            {
                break;
            }
        }
    }
    fclose(archivo);
    return historial;
}

int ArchivoPartidas::mejorPuntaje() const
{
    const int cantidad = cantidadRegistros();
    if (cantidad <= 0)
    {
        return 0;
    }

    // Memoria dinamica: se reserva espacio exacto segun los registros del archivo.
    RegistroPartida* historial = new RegistroPartida[cantidad];
    if (historial == NULL)
    {
        return 0;
    }

    const int leidos = leerTodos(historial, cantidad);
    int mejor = 0;
    for (int i = 0; i < leidos; i++)
    {
        if (historial[i].obtenerPuntaje() > mejor)
        {
            mejor = historial[i].obtenerPuntaje();
        }
    }

    delete[] historial;
    return mejor;
}

bool ArchivoPartidas::vaciar() const
{
    char ruta[CAPACIDAD_RUTA_PARTIDAS];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_PARTIDAS))
    {
        return false;
    }

    asegurarCarpetaDatos();
    FILE* archivo = fopen(ruta, "wb");
    if (archivo == NULL)
    {
        return false;
    }
    return fclose(archivo) == 0;
}
