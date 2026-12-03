#include "ArchivoArmas.h"

#include "CarpetaDatos.h"

#include <cerrno>
#include <cfloat>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <process.h>

const char NOMBRE_ARCHIVO_ARMAS[] = "Armas.dat";
const int CAPACIDAD_RUTA = 32768;
const int CANTIDAD_ARMAS = 4;
const int TAMANIO_REGISTRO = 56;

RegistroArma::RegistroArma(int idArma, const char* nombre, int dano,
                           float velocidadAtaque, float alcance,
                           int nivelMaximo, bool eliminado)
    : _idArma(idArma), _nombre{}, _dano(dano), _velocidadAtaque(velocidadAtaque),
      _alcance(alcance), _nivelMaximo(nivelMaximo), _eliminado(eliminado)
{
    if (nombre != nullptr)
    {
        for (int i = 0; i < TAMANIO_NOMBRE_ARCHIVO - 1 && nombre[i] != '\0'; ++i)
        {
            _nombre[i] = nombre[i];
        }
    }
}

int RegistroArma::obtenerIdArma() const
{
    return _idArma;
}

const char* RegistroArma::obtenerNombre() const
{
    return _nombre;
}

int RegistroArma::obtenerDano() const
{
    return _dano;
}

float RegistroArma::obtenerVelocidadAtaque() const
{
    return _velocidadAtaque;
}

float RegistroArma::obtenerAlcance() const
{
    return _alcance;
}

int RegistroArma::obtenerNivelMaximo() const
{
    return _nivelMaximo;
}

bool RegistroArma::estaEliminada() const
{
    return _eliminado;
}

bool RegistroArma::establecerEliminado(bool eliminado)
{
    if (_idArma == 1 && eliminado)
    {
        return false;
    }

    _eliminado = eliminado;
    return true;
}

bool RegistroArma::esValido() const
{
    return (_idArma != 1 || !_eliminado) && _nombre[0] != '\0' &&
           _dano > 0 && _nivelMaximo > 0 &&
           _velocidadAtaque > 0.0f && _velocidadAtaque <= FLT_MAX &&
           _alcance > 0.0f && _alcance <= FLT_MAX;
}

bool ArchivoArmas::obtenerRuta(char* ruta, int capacidad) const
{
    const int cantidad = std::snprintf(ruta, capacidad, "%s/%s",
                                      obtenerCarpetaDatos(), NOMBRE_ARCHIVO_ARMAS);
    return cantidad >= 0 && cantidad < capacidad;
}

bool ArchivoArmas::leerRegistro(FILE* archivo, RegistroArma& registro) const
{
    int idArma = 0;
    char nombre[TAMANIO_NOMBRE_ARCHIVO + 2]{};
    int dano = 0;
    float velocidadAtaque = 0.0f;
    float alcance = 0.0f;
    int nivelMaximo = 0;
    char estado[4]{};

    // El formato anterior incluye dos bytes despues del nombre y tres despues de la baja.
    if (fread(&idArma, sizeof(idArma), 1, archivo) != 1 ||
        fread(nombre, sizeof(nombre), 1, archivo) != 1 ||
        fread(&dano, sizeof(dano), 1, archivo) != 1 ||
        fread(&velocidadAtaque, sizeof(velocidadAtaque), 1, archivo) != 1 ||
        fread(&alcance, sizeof(alcance), 1, archivo) != 1 ||
        fread(&nivelMaximo, sizeof(nivelMaximo), 1, archivo) != 1 ||
        fread(estado, sizeof(estado), 1, archivo) != 1 || (estado[0] != 0 && estado[0] != 1))
    {
        return false;
    }

    for (int i = 1; i < TAMANIO_NOMBRE_ARCHIVO; ++i)
    {
        if (nombre[i] == '\0')
        {
            registro = RegistroArma(idArma, nombre, dano, velocidadAtaque,
                                    alcance, nivelMaximo, estado[0] == 1);
            return true;
        }
    }
    return false;
}

bool ArchivoArmas::escribirRegistro(FILE* archivo, const RegistroArma& registro) const
{
    const int idArma = registro.obtenerIdArma();
    char nombre[TAMANIO_NOMBRE_ARCHIVO + 2]{};
    std::strcpy(nombre, registro.obtenerNombre());
    const int dano = registro.obtenerDano();
    const float velocidadAtaque = registro.obtenerVelocidadAtaque();
    const float alcance = registro.obtenerAlcance();
    const int nivelMaximo = registro.obtenerNivelMaximo();
    char estado[4]{};
    if (registro.estaEliminada())
    {
        estado[0] = 1;
    }

    return fwrite(&idArma, sizeof(idArma), 1, archivo) == 1 &&
           fwrite(nombre, sizeof(nombre), 1, archivo) == 1 &&
           fwrite(&dano, sizeof(dano), 1, archivo) == 1 &&
           fwrite(&velocidadAtaque, sizeof(velocidadAtaque), 1, archivo) == 1 &&
           fwrite(&alcance, sizeof(alcance), 1, archivo) == 1 &&
           fwrite(&nivelMaximo, sizeof(nivelMaximo), 1, archivo) == 1 &&
           fwrite(estado, sizeof(estado), 1, archivo) == 1;
}

bool ArchivoArmas::ordenarCatalogo(const std::vector<RegistroArma>& registros,
                                 std::vector<RegistroArma>& ordenados) const
{
    for (std::size_t i = 0; i < registros.size(); ++i)
    {
        const RegistroArma& registro = registros[i];
        const int idArma = registro.obtenerIdArma();
        if (idArma < 1 || idArma > CANTIDAD_ARMAS || !registro.esValido())
        {
            return false;
        }

        RegistroArma& destino = ordenados[idArma - 1];
        if (destino.obtenerIdArma() != 0)
        {
            return false;
        }
        destino = registro;
    }
    return true;
}

bool ArchivoArmas::leerCatalogo(std::vector<RegistroArma>& catalogo) const
{
    if (sizeof(int) != 4 || sizeof(float) != 4)
    {
        std::fprintf(stderr, "El formato de RegistroArma no coincide con Armas.dat\n");
        return false;
    }

    char ruta[CAPACIDAD_RUTA];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA))
    {
        std::fprintf(stderr, "Ruta invalida para Armas.dat\n");
        return false;
    }

    std::vector<RegistroArma> registros(CANTIDAD_ARMAS);
    FILE* archivo = fopen(ruta, "rb");
    if (archivo == nullptr)
    {
        const char* motivo = "No se pudo abrir";
        if (errno == ENOENT)
        {
            motivo = "Falta el catalogo obligatorio";
        }
        std::fprintf(stderr, "%s %s\n", motivo, ruta);
        return false;
    }

    const long bytesEsperados = TAMANIO_REGISTRO * CANTIDAD_ARMAS;
    bool leido = fseek(archivo, 0, SEEK_END) == 0 &&
        ftell(archivo) == bytesEsperados &&
        fseek(archivo, 0, SEEK_SET) == 0;
    for (int i = 0; leido && i < CANTIDAD_ARMAS; ++i)
    {
        leido = leerRegistro(archivo, registros[i]);
    }
    const bool cerrado = fclose(archivo) == 0;

    std::vector<RegistroArma> ordenados(CANTIDAD_ARMAS);
    if (!leido || !cerrado || !ordenarCatalogo(registros, ordenados))
    {
        std::fprintf(stderr, "El catalogo %s esta danado o contiene datos invalidos\n", ruta);
        return false;
    }

    catalogo = ordenados;
    return true;
}

bool ArchivoArmas::guardarCatalogo(const std::vector<RegistroArma>& catalogo) const
{
    if (sizeof(int) != 4 || sizeof(float) != 4 ||
        catalogo.size() != CANTIDAD_ARMAS)
    {
        return false;
    }

    std::vector<RegistroArma> ordenados(CANTIDAD_ARMAS);
    if (!ordenarCatalogo(catalogo, ordenados))
    {
        return false;
    }

    char destino[CAPACIDAD_RUTA];
    if (!obtenerRuta(destino, CAPACIDAD_RUTA))
    {
        return false;
    }

    char temporal[CAPACIDAD_RUTA];
    const int cantidad = std::snprintf(temporal, CAPACIDAD_RUTA, "%s.%d.tmp", destino, _getpid());
    if (cantidad < 0 || cantidad >= CAPACIDAD_RUTA)
    {
        return false;
    }

    asegurarCarpetaDatos();
    FILE* archivo = fopen(temporal, "wb");
    if (archivo == nullptr)
    {
        return false;
    }

    bool escrito = true;
    for (int i = 0; escrito && i < CANTIDAD_ARMAS; ++i)
    {
        escrito = escribirRegistro(archivo, ordenados[i]);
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
