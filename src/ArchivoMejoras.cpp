#include "ArchivoMejoras.h"

#include "CarpetaDatos.h"

#include <cstdio>
#include <cstring>
#include <filesystem>

const char NOMBRE_ARCHIVO_MEJORAS[] = "Mejoras.dat";
const int CAPACIDAD_RUTA_MEJORAS = 512;
const int ID_MEJORA_REBOTE = 3;

bool ArchivoMejoras::obtenerRuta(char* ruta, int capacidad) const
{
    const int cantidad = std::snprintf(ruta, capacidad, "%s/%s",
                                       obtenerCarpetaDatos(), NOMBRE_ARCHIVO_MEJORAS);
    return cantidad >= 0 && cantidad < capacidad;
}

bool ArchivoMejoras::textoTerminado(const char* texto, int capacidad) const
{
    for (int i = 0; i < capacidad; i++)
    {
        if (texto[i] == '\0')
        {
            return true;
        }
    }
    return false;
}

bool ArchivoMejoras::esMejoraValida(const Mejora& mejora) const
{
    return mejora.idMejora > 0 &&
           mejora.nivelMaximo >= 0 && mejora.nivelMaximo <= 1000 &&
           mejora.nivelActual >= 0 && mejora.nivelActual <= mejora.nivelMaximo &&
           textoTerminado(mejora.nombre, sizeof(mejora.nombre)) &&
           textoTerminado(mejora.descripcion, sizeof(mejora.descripcion));
}

Mejora ArchivoMejoras::crearMejora(int id, const char* nombre, int nivelActual,
                                   int nivelMaximo, const char* descripcion) const
{
    Mejora mejora;
    mejora.idMejora = id;
    mejora.nivelActual = nivelActual;
    mejora.nivelMaximo = nivelMaximo;
    std::strncpy(mejora.nombre, nombre, sizeof(mejora.nombre) - 1);
    mejora.nombre[sizeof(mejora.nombre) - 1] = '\0';
    std::strncpy(mejora.descripcion, descripcion, sizeof(mejora.descripcion) - 1);
    mejora.descripcion[sizeof(mejora.descripcion) - 1] = '\0';
    return mejora;
}

std::vector<Mejora> ArchivoMejoras::crearCatalogoInicial() const
{
    std::vector<Mejora> catalogo;
    catalogo.push_back(crearMejora(1, "Vida Maxima", 0, 5, "Aumenta tu salud limite"));
    catalogo.push_back(crearMejora(2, "Velocidad", 0, 3, "Corres mas rapido"));
    catalogo.push_back(crearMejora(ID_MEJORA_REBOTE, "Rebote", 0, 3, "Tus balas rebotan a otro enemigo"));
    return catalogo;
}

bool ArchivoMejoras::guardarCatalogo(const std::vector<Mejora>& catalogo) const
{
    if (catalogo.empty())
    {
        return false;
    }

    for (int i = 0; i < (int)catalogo.size(); i++)
    {
        if (!esMejoraValida(catalogo[i]))
        {
            return false;
        }
    }

    char destino[CAPACIDAD_RUTA_MEJORAS];
    if (!obtenerRuta(destino, CAPACIDAD_RUTA_MEJORAS))
    {
        return false;
    }

    char temporal[CAPACIDAD_RUTA_MEJORAS];
    const int largo = std::snprintf(temporal, CAPACIDAD_RUTA_MEJORAS, "%s.tmp", destino);
    if (largo < 0 || largo >= CAPACIDAD_RUTA_MEJORAS)
    {
        return false;
    }

    asegurarCarpetaDatos();
    FILE* archivo = fopen(temporal, "wb");
    if (archivo == NULL)
    {
        return false;
    }

    bool escrito = true;
    for (int i = 0; i < (int)catalogo.size() && escrito; i++)
    {
        escrito = fwrite(&catalogo[i], sizeof(Mejora), 1, archivo) == 1;
    }
    const bool cerrado = fclose(archivo) == 0;

    std::error_code error;
    if (escrito && cerrado)
    {
        std::filesystem::rename(temporal, destino, error);
        if (!error)
        {
            return true;
        }
    }

    std::remove(temporal);
    return false;
}

std::vector<Mejora> ArchivoMejoras::leerCatalogo() const
{
    std::vector<Mejora> catalogo;

    char ruta[CAPACIDAD_RUTA_MEJORAS];
    if (obtenerRuta(ruta, CAPACIDAD_RUTA_MEJORAS))
    {
        FILE* archivo = fopen(ruta, "rb");
        if (archivo != NULL)
        {
            Mejora mejora;
            while (fread(&mejora, sizeof(Mejora), 1, archivo) == 1)
            {
                if (esMejoraValida(mejora))
                {
                    catalogo.push_back(mejora);
                }
            }
            fclose(archivo);
        }
    }

    if (catalogo.empty())
    {
        catalogo = crearCatalogoInicial();
        guardarCatalogo(catalogo);
        return catalogo;
    }

    bool tieneRebote = false;
    for (int i = 0; i < (int)catalogo.size(); i++)
    {
        if (catalogo[i].idMejora == ID_MEJORA_REBOTE)
        {
            tieneRebote = true;
        }
    }
    if (!tieneRebote)
    {
        catalogo.push_back(crearMejora(ID_MEJORA_REBOTE, "Rebote", 0, 3,
                                       "Tus balas rebotan a otro enemigo"));
    }

    return catalogo;
}
