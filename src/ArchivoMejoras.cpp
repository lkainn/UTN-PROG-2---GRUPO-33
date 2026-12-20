#include "ArchivoMejoras.h"

#include <cstdio>
#include <filesystem>

const char RUTA_MEJORAS[] = "datos/Mejoras.dat";
const char TEMPORAL_MEJORAS[] = "datos/Mejoras.dat.tmp";
const int ID_MEJORA_REBOTE = 3;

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
    return mejora.idMejora >= 1 && mejora.idMejora <= CANTIDAD_MEJORAS &&
           mejora.nivelMaximo >= 0 && mejora.nivelMaximo <= 1000 &&
           mejora.nivelActual >= 0 && mejora.nivelActual <= mejora.nivelMaximo &&
           textoTerminado(mejora.nombre, sizeof(mejora.nombre)) &&
           textoTerminado(mejora.descripcion, sizeof(mejora.descripcion));
}

void ArchivoMejoras::crearCatalogoInicial(Mejora catalogo[]) const
{
    catalogo[0] = Mejora(1, "Vida Maxima", 0, 5, "Aumenta tu salud limite");
    catalogo[1] = Mejora(2, "Velocidad", 0, 3, "Corres mas rapido");
    catalogo[2] = Mejora(ID_MEJORA_REBOTE, "Rebote", 0, 3, "Tus balas rebotan a otro enemigo");
}

bool ArchivoMejoras::guardarCatalogo(const Mejora catalogo[], int cantidad) const
{
    if (catalogo == nullptr || cantidad < 1 || cantidad > CANTIDAD_MEJORAS)
    {
        return false;
    }

    bool guardada[CANTIDAD_MEJORAS] = {};
    for (int i = 0; i < cantidad; i++)
    {
        if (!esMejoraValida(catalogo[i]))
        {
            return false;
        }
        int indice = catalogo[i].idMejora - 1;
        if (guardada[indice])
        {
            return false;
        }
        guardada[indice] = true;
    }

    FILE* archivo = fopen(TEMPORAL_MEJORAS, "wb");
    if (archivo == NULL)
    {
        return false;
    }

    bool escrito = true;
    for (int i = 0; i < cantidad && escrito; i++)
    {
        escrito = fwrite(&catalogo[i], sizeof(Mejora), 1, archivo) == 1;
    }
    const bool cerrado = fclose(archivo) == 0;

    std::error_code error;
    if (escrito && cerrado)
    {
        std::filesystem::rename(TEMPORAL_MEJORAS, RUTA_MEJORAS, error);
        if (!error)
        {
            return true;
        }
    }

    std::remove(TEMPORAL_MEJORAS);
    return false;
}

int ArchivoMejoras::leerCatalogo(Mejora catalogo[]) const
{
    int cantidad = 0;
    bool leida[CANTIDAD_MEJORAS] = {};
    FILE* archivo = fopen(RUTA_MEJORAS, "rb");
    if (archivo != nullptr)
    {
        Mejora mejora;
        while (cantidad < CANTIDAD_MEJORAS && fread(&mejora, sizeof(Mejora), 1, archivo) == 1)
        {
            if (esMejoraValida(mejora) && !leida[mejora.idMejora - 1])
            {
                catalogo[cantidad] = mejora;
                leida[mejora.idMejora - 1] = true;
                cantidad++;
            }
        }
        fclose(archivo);
    }

    if (cantidad == 0)
    {
        crearCatalogoInicial(catalogo);
        guardarCatalogo(catalogo, CANTIDAD_MEJORAS);
        return CANTIDAD_MEJORAS;
    }

    // Los catalogos anteriores solo guardaban vida y velocidad.
    if (!leida[ID_MEJORA_REBOTE - 1])
    {
        catalogo[cantidad] = Mejora(ID_MEJORA_REBOTE, "Rebote", 0, 3, "Tus balas rebotan a otro enemigo");
        cantidad++;
    }
    return cantidad;
}
