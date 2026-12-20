#include "ArchivoEnemigos.h"

#include <cerrno>
#include <cfloat>
#include <cstdio>
#include <cstring>
#include <filesystem>

const char* ArchivoEnemigos::RUTA = "datos/Enemigos.dat";

const char NOMBRE_ARCHIVO_ENEMIGOS[] = "Enemigos.dat";
const int CAPACIDAD_RUTA_ENEMIGOS = 512;
const int CANTIDAD_VARIANTES_ENEMIGO = 4;
const int TAMANIO_REGISTRO_ANTERIOR = 64;
const int TAMANIO_REGISTRO_ACTUAL = 68;

RegistroEnemigo::RegistroEnemigo(int idEnemigo, const char* nombre, int vida,
                                 int dano, float velocidad,
                                 int experienciaOtorgada, int chatarraOtorgada,
                                 float ancho, float alto, bool eliminado)
{
    _idEnemigo = idEnemigo;
    for (int i = 0; i < TAMANIO_NOMBRE_ENEMIGO; i++)
    {
        _nombre[i] = '\0';
    }
    if (nombre != NULL)
    {
        for (int i = 0; i < TAMANIO_NOMBRE_ENEMIGO - 1 && nombre[i] != '\0'; i++)
        {
            _nombre[i] = nombre[i];
        }
    }
    _vida = vida;
    _dano = dano;
    _velocidad = velocidad;
    _experienciaOtorgada = experienciaOtorgada;
    _chatarraOtorgada = chatarraOtorgada;
    _ancho = ancho;
    _alto = alto;
    _eliminado = eliminado;
}

int RegistroEnemigo::obtenerIdEnemigo() const
{
    return _idEnemigo;
}

const char* RegistroEnemigo::obtenerNombre() const
{
    return _nombre;
}

int RegistroEnemigo::obtenerVida() const
{
    return _vida;
}

int RegistroEnemigo::obtenerDano() const
{
    return _dano;
}

float RegistroEnemigo::obtenerVelocidad() const
{
    return _velocidad;
}

int RegistroEnemigo::obtenerExperienciaOtorgada() const
{
    return _experienciaOtorgada;
}

int RegistroEnemigo::obtenerChatarraOtorgada() const
{
    return _chatarraOtorgada;
}

float RegistroEnemigo::obtenerAncho() const
{
    return _ancho;
}

float RegistroEnemigo::obtenerAlto() const
{
    return _alto;
}

bool RegistroEnemigo::estaEliminado() const
{
    return _eliminado;
}

void RegistroEnemigo::establecerVida(int vida)
{
    _vida = vida;
}

void RegistroEnemigo::establecerDano(int dano)
{
    _dano = dano;
}

void RegistroEnemigo::establecerVelocidad(float velocidad)
{
    _velocidad = velocidad;
}

bool RegistroEnemigo::establecerEliminado(bool eliminado)
{
    // El enemigo basico (1) y el jefe (4) son obligatorios y no admiten baja logica.
    const int idBasico = static_cast<int>(TipoEnemigo::Basico) + 1;
    const int idJefe = static_cast<int>(TipoEnemigo::Jefe) + 1;
    if (eliminado && (_idEnemigo == idBasico || _idEnemigo == idJefe))
    {
        return false;
    }
    _eliminado = eliminado;
    return true;
}

bool RegistroEnemigo::esValido() const
{
    const int idBasico = static_cast<int>(TipoEnemigo::Basico) + 1;
    const int idJefe = static_cast<int>(TipoEnemigo::Jefe) + 1;
    const bool bajaPermitida = !_eliminado ||
                               (_idEnemigo != idBasico && _idEnemigo != idJefe);

    return _idEnemigo >= 1 && _idEnemigo <= CANTIDAD_VARIANTES_ENEMIGO &&
           bajaPermitida &&
           _nombre[0] != '\0' &&
           _vida > 0 && _dano >= 0 &&
           _velocidad > 0.0f && _velocidad <= FLT_MAX &&
           _experienciaOtorgada >= 0 && _chatarraOtorgada >= 0 &&
           _ancho > 0.0f && _ancho <= FLT_MAX &&
           _alto > 0.0f && _alto <= FLT_MAX;
}

bool ArchivoEnemigos::obtenerRuta(char* ruta, int capacidad) const
{
    const int cantidad = std::snprintf(ruta, capacidad, "datos/%s",
                                       NOMBRE_ARCHIVO_ENEMIGOS);
    return cantidad >= 0 && cantidad < capacidad;
}

bool ArchivoEnemigos::leerRegistro(FILE* archivo, bool incluirEliminado,
                                   RegistroEnemigo& registro) const
{
    int idEnemigo = 0;
    // El formato binario guarda 30 bytes de nombre + 2 bytes de alineacion (32 en total).
    char nombre[TAMANIO_NOMBRE_ENEMIGO + 2];
    for (int i = 0; i < TAMANIO_NOMBRE_ENEMIGO + 2; i++)
    {
        nombre[i] = '\0';
    }
    int vida = 0;
    int dano = 0;
    float velocidad = 0.0f;
    int experiencia = 0;
    int chatarra = 0;
    float ancho = 0.0f;
    float alto = 0.0f;
    int eliminado = 0;

    if (fread(&idEnemigo, sizeof(int), 1, archivo) != 1 ||
        fread(nombre, sizeof(nombre), 1, archivo) != 1 ||
        fread(&vida, sizeof(int), 1, archivo) != 1 ||
        fread(&dano, sizeof(int), 1, archivo) != 1 ||
        fread(&velocidad, sizeof(float), 1, archivo) != 1 ||
        fread(&experiencia, sizeof(int), 1, archivo) != 1 ||
        fread(&chatarra, sizeof(int), 1, archivo) != 1 ||
        fread(&ancho, sizeof(float), 1, archivo) != 1 ||
        fread(&alto, sizeof(float), 1, archivo) != 1)
    {
        return false;
    }

    if (incluirEliminado)
    {
        if (fread(&eliminado, sizeof(int), 1, archivo) != 1 ||
            (eliminado != 0 && eliminado != 1))
        {
            return false;
        }
    }

    bool tieneTerminador = false;
    for (int i = 1; i < TAMANIO_NOMBRE_ENEMIGO; i++)
    {
        if (nombre[i] == '\0')
        {
            tieneTerminador = true;
            break;
        }
    }
    if (!tieneTerminador)
    {
        return false;
    }

    registro = RegistroEnemigo(idEnemigo, nombre, vida, dano, velocidad,
                               experiencia, chatarra, ancho, alto, eliminado == 1);
    return true;
}

bool ArchivoEnemigos::escribirRegistro(FILE* archivo, const RegistroEnemigo& registro) const
{
    const int idEnemigo = registro.obtenerIdEnemigo();
    char nombre[TAMANIO_NOMBRE_ENEMIGO + 2];
    for (int i = 0; i < TAMANIO_NOMBRE_ENEMIGO + 2; i++)
    {
        nombre[i] = '\0';
    }
    std::strcpy(nombre, registro.obtenerNombre());
    const int vida = registro.obtenerVida();
    const int dano = registro.obtenerDano();
    const float velocidad = registro.obtenerVelocidad();
    const int experiencia = registro.obtenerExperienciaOtorgada();
    const int chatarra = registro.obtenerChatarraOtorgada();
    const float ancho = registro.obtenerAncho();
    const float alto = registro.obtenerAlto();
    int eliminado = 0;
    if (registro.estaEliminado())
    {
        eliminado = 1;
    }

    return fwrite(&idEnemigo, sizeof(int), 1, archivo) == 1 &&
           fwrite(nombre, sizeof(nombre), 1, archivo) == 1 &&
           fwrite(&vida, sizeof(int), 1, archivo) == 1 &&
           fwrite(&dano, sizeof(int), 1, archivo) == 1 &&
           fwrite(&velocidad, sizeof(float), 1, archivo) == 1 &&
           fwrite(&experiencia, sizeof(int), 1, archivo) == 1 &&
           fwrite(&chatarra, sizeof(int), 1, archivo) == 1 &&
           fwrite(&ancho, sizeof(float), 1, archivo) == 1 &&
           fwrite(&alto, sizeof(float), 1, archivo) == 1 &&
           fwrite(&eliminado, sizeof(int), 1, archivo) == 1;
}

bool ArchivoEnemigos::ordenarCatalogo(const std::vector<RegistroEnemigo>& registros,
                                      std::vector<RegistroEnemigo>& ordenados) const
{
    if ((int)registros.size() != CANTIDAD_VARIANTES_ENEMIGO)
    {
        return false;
    }

    for (int i = 0; i < CANTIDAD_VARIANTES_ENEMIGO; i++)
    {
        const RegistroEnemigo& registro = registros[i];
        if (!registro.esValido())
        {
            return false;
        }
        const int posicion = registro.obtenerIdEnemigo() - 1;
        if (ordenados[posicion].obtenerIdEnemigo() != 0)
        {
            return false;
        }
        ordenados[posicion] = registro;
    }
    return true;
}

bool ArchivoEnemigos::guardarCatalogo(const std::vector<RegistroEnemigo>& catalogo) const
{
    std::vector<RegistroEnemigo> ordenados(CANTIDAD_VARIANTES_ENEMIGO);
    if (!ordenarCatalogo(catalogo, ordenados))
    {
        return false;
    }

    char destino[CAPACIDAD_RUTA_ENEMIGOS];
    if (!obtenerRuta(destino, CAPACIDAD_RUTA_ENEMIGOS))
    {
        return false;
    }

    char temporal[CAPACIDAD_RUTA_ENEMIGOS];
    const int largo = std::snprintf(temporal, CAPACIDAD_RUTA_ENEMIGOS, "%s.tmp", destino);
    if (largo < 0 || largo >= CAPACIDAD_RUTA_ENEMIGOS)
    {
        return false;
    }

    FILE* archivo = fopen(temporal, "wb");
    if (archivo == NULL)
    {
        return false;
    }

    bool escrito = true;
    for (int i = 0; i < CANTIDAD_VARIANTES_ENEMIGO && escrito; i++)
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

bool ArchivoEnemigos::leerCatalogo(std::vector<RegistroEnemigo>& catalogo) const
{
    char ruta[CAPACIDAD_RUTA_ENEMIGOS];
    if (!obtenerRuta(ruta, CAPACIDAD_RUTA_ENEMIGOS))
    {
        std::fprintf(stderr, "Ruta invalida para Enemigos.dat\n");
        return false;
    }

    FILE* archivo = fopen(ruta, "rb");
    if (archivo == NULL)
    {
        const char* motivo = "No se pudo abrir";
        if (errno == ENOENT)
        {
            motivo = "Falta el catalogo obligatorio";
        }
        std::fprintf(stderr, "%s %s\n", motivo, ruta);
        return false;
    }

    long bytes = -1;
    if (fseek(archivo, 0, SEEK_END) == 0)
    {
        bytes = ftell(archivo);
    }

    const bool formatoAnterior = bytes == (long)(TAMANIO_REGISTRO_ANTERIOR * CANTIDAD_VARIANTES_ENEMIGO);
    const bool formatoActual = bytes == (long)(TAMANIO_REGISTRO_ACTUAL * CANTIDAD_VARIANTES_ENEMIGO);

    std::vector<RegistroEnemigo> registros(CANTIDAD_VARIANTES_ENEMIGO);
    bool leido = (formatoAnterior || formatoActual) && fseek(archivo, 0, SEEK_SET) == 0;
    for (int i = 0; i < CANTIDAD_VARIANTES_ENEMIGO && leido; i++)
    {
        leido = leerRegistro(archivo, formatoActual, registros[i]);
    }
    const bool cerrado = fclose(archivo) == 0;

    std::vector<RegistroEnemigo> ordenados(CANTIDAD_VARIANTES_ENEMIGO);
    if (!leido || !cerrado || !ordenarCatalogo(registros, ordenados))
    {
        std::fprintf(stderr, "El catalogo %s esta danado o contiene datos invalidos\n", ruta);
        return false;
    }

    catalogo = ordenados;
    return true;
}

Enemigo crearEnemigoDesdeCatalogo(const RegistroEnemigo& registro, float x, float y)
{
    return Enemigo(registro.obtenerIdEnemigo(), x, y,
                   registro.obtenerAncho(), registro.obtenerAlto(),
                   registro.obtenerVelocidad(), registro.obtenerVida(),
                   registro.obtenerDano(), registro.obtenerNombre(),
                   registro.obtenerExperienciaOtorgada(),
                   registro.obtenerChatarraOtorgada());
}

Enemigo crearEnemigo(TipoEnemigo tipo, float x, float y)
{
    ArchivoEnemigos archivo;
    std::vector<RegistroEnemigo> catalogo;
    if (!archivo.leerCatalogo(catalogo))
    {
        return Enemigo(1, x, y, 48.0f, 48.0f, 100.0f, 1, 0, "Desconocido", 0, 0);
    }

    int indice = static_cast<int>(TipoEnemigo::Basico);
    if (tipo >= TipoEnemigo::Basico && tipo <= TipoEnemigo::Jefe)
    {
        indice = static_cast<int>(tipo);
    }
    return crearEnemigoDesdeCatalogo(catalogo[indice], x, y);
}
