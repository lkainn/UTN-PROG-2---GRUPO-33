#include "ArchivoEnemigos.h"

#include <cfloat>
#include <cstdio>
#include <cstring>

const char TEMPORAL_ENEMIGOS[] = "datos/Enemigos.dat.tmp";
const char RESPALDO_ENEMIGOS[] = "datos/Enemigos.dat.bak";
const int ID_BASICO = (int)TipoEnemigo::Basico + 1;
const int ID_JEFE = (int)TipoEnemigo::Jefe + 1;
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
    if (eliminado && (_idEnemigo == ID_BASICO || _idEnemigo == ID_JEFE))
    {
        return false;
    }
    _eliminado = eliminado;
    return true;
}

bool RegistroEnemigo::esValido() const
{
    const bool bajaPermitida = !_eliminado ||
                               (_idEnemigo != ID_BASICO && _idEnemigo != ID_JEFE);

    return _idEnemigo >= 1 && _idEnemigo <= CANTIDAD_VARIANTES_ENEMIGO &&
           bajaPermitida &&
           _nombre[0] != '\0' &&
           _vida > 0 && _dano >= 0 &&
           _velocidad > 0.0f && _velocidad <= FLT_MAX &&
           _experienciaOtorgada >= 0 && _chatarraOtorgada >= 0 &&
           _ancho > 0.0f && _ancho <= FLT_MAX &&
           _alto > 0.0f && _alto <= FLT_MAX;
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

bool ArchivoEnemigos::ubicarRegistro(const RegistroEnemigo& registro, RegistroEnemigo ordenados[]) const
{
    if (!registro.esValido())
    {
        return false;
    }

    // Los ID van de 1 a 4. Un ID distinto de cero indica una posicion ya ocupada.
    int posicion = registro.obtenerIdEnemigo() - 1;
    if (ordenados[posicion].obtenerIdEnemigo() != 0)
    {
        return false;
    }
    ordenados[posicion] = registro;
    return true;
}

bool ArchivoEnemigos::guardarCatalogo(const std::vector<RegistroEnemigo>& catalogo) const
{
    if (catalogo.size() != CANTIDAD_VARIANTES_ENEMIGO)
    {
        return false;
    }

    RegistroEnemigo ordenados[CANTIDAD_VARIANTES_ENEMIGO];
    for (int i = 0; i < CANTIDAD_VARIANTES_ENEMIGO; i++)
    {
        if (!ubicarRegistro(catalogo[i], ordenados))
        {
            return false;
        }
    }

    FILE* archivo = fopen(TEMPORAL_ENEMIGOS, "wb");
    if (archivo == NULL)
    {
        return false;
    }

    bool escrito = true;
    for (int i = 0; i < CANTIDAD_VARIANTES_ENEMIGO && escrito; i++)
    {
        escrito = escribirRegistro(archivo, ordenados[i]);
    }
    if (fclose(archivo) != 0 || !escrito)
    {
        remove(TEMPORAL_ENEMIGOS);
        return false;
    }

    // En Windows rename no reemplaza un archivo existente.
    if (rename(TEMPORAL_ENEMIGOS, RUTA_ENEMIGOS) == 0)
    {
        return true;
    }

    FILE* anterior = fopen(RUTA_ENEMIGOS, "rb");
    if (anterior == NULL || fclose(anterior) != 0 ||
        rename(RUTA_ENEMIGOS, RESPALDO_ENEMIGOS) != 0)
    {
        remove(TEMPORAL_ENEMIGOS);
        return false;
    }
    if (rename(TEMPORAL_ENEMIGOS, RUTA_ENEMIGOS) != 0)
    {
        if (rename(RESPALDO_ENEMIGOS, RUTA_ENEMIGOS) != 0)
        {
            std::fprintf(stderr, "El catalogo anterior quedo en %s\n", RESPALDO_ENEMIGOS);
        }
        remove(TEMPORAL_ENEMIGOS);
        return false;
    }
    remove(RESPALDO_ENEMIGOS);
    return true;
}

bool ArchivoEnemigos::leerCatalogo(std::vector<RegistroEnemigo>& catalogo) const
{
    FILE* archivo = fopen(RUTA_ENEMIGOS, "rb");
    if (archivo == NULL)
    {
        std::fprintf(stderr, "No se pudo abrir el catalogo obligatorio %s\n", RUTA_ENEMIGOS);
        return false;
    }

    if (fseek(archivo, 0, SEEK_END) != 0)
    {
        fclose(archivo);
        return false;
    }

    bool formatoAnterior = ftell(archivo) == TAMANIO_REGISTRO_ANTERIOR * CANTIDAD_VARIANTES_ENEMIGO;
    bool formatoActual = ftell(archivo) == TAMANIO_REGISTRO_ACTUAL * CANTIDAD_VARIANTES_ENEMIGO;
    bool leido = (formatoAnterior || formatoActual) && fseek(archivo, 0, SEEK_SET) == 0;

    RegistroEnemigo ordenados[CANTIDAD_VARIANTES_ENEMIGO];
    for (int i = 0; i < CANTIDAD_VARIANTES_ENEMIGO && leido; i++)
    {
        RegistroEnemigo registro;
        leido = leerRegistro(archivo, formatoActual, registro) && ubicarRegistro(registro, ordenados);
    }

    if (fclose(archivo) != 0 || !leido)
    {
        std::fprintf(stderr, "El catalogo %s esta danado o contiene datos invalidos\n", RUTA_ENEMIGOS);
        return false;
    }

    // Reemplazar el catalogo del gestor solo cuando se validaron los cuatro registros.
    catalogo.clear();
    for (int i = 0; i < CANTIDAD_VARIANTES_ENEMIGO; i++)
    {
        catalogo.push_back(ordenados[i]);
    }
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

    int indice = (int)TipoEnemigo::Basico;
    if (tipo >= TipoEnemigo::Basico && tipo <= TipoEnemigo::Jefe)
    {
        indice = (int)tipo;
    }
    return crearEnemigoDesdeCatalogo(catalogo[indice], x, y);
}
