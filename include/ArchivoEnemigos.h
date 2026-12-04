#ifndef ARCHIVO_ENEMIGOS_H
#define ARCHIVO_ENEMIGOS_H

#include "Enemigo.h"

#include <cstdio>
#include <vector>

const int TAMANIO_NOMBRE_ENEMIGO = 30;

// Un registro de Enemigos.dat: estadisticas base de una variante de enemigo.
// Usa solo tipos simples y char[] para poder grabarse en un archivo binario.
class RegistroEnemigo
{
public:
    RegistroEnemigo(int idEnemigo = 0, const char* nombre = "", int vida = 0,
                    int dano = 0, float velocidad = 0.0f,
                    int experienciaOtorgada = 0, int chatarraOtorgada = 0,
                    float ancho = 0.0f, float alto = 0.0f,
                    bool eliminado = false);

    int obtenerIdEnemigo() const;
    const char* obtenerNombre() const;
    int obtenerVida() const;
    int obtenerDano() const;
    float obtenerVelocidad() const;
    int obtenerExperienciaOtorgada() const;
    int obtenerChatarraOtorgada() const;
    float obtenerAncho() const;
    float obtenerAlto() const;
    bool estaEliminado() const;

    void establecerVida(int vida);
    void establecerDano(int dano);
    void establecerVelocidad(float velocidad);
    bool establecerEliminado(bool eliminado);

    bool esValido() const;

private:
    int _idEnemigo;
    char _nombre[TAMANIO_NOMBRE_ENEMIGO];
    int _vida;
    int _dano;
    float _velocidad;
    int _experienciaOtorgada;
    int _chatarraOtorgada;
    float _ancho;
    float _alto;
    bool _eliminado;
};

// Catalogo de variantes de enemigo guardado en datos/Enemigos.dat.
class ArchivoEnemigos
{
public:
    static const char* RUTA;

    // Carga los cuatro registros ordenados por ID si el archivo es valido.
    bool leerCatalogo(std::vector<RegistroEnemigo>& catalogo) const;
    bool guardarCatalogo(const std::vector<RegistroEnemigo>& catalogo) const;

private:
    bool obtenerRuta(char* ruta, int capacidad) const;
    bool leerRegistro(FILE* archivo, bool incluirEliminado, RegistroEnemigo& registro) const;
    bool escribirRegistro(FILE* archivo, const RegistroEnemigo& registro) const;
    bool ordenarCatalogo(const std::vector<RegistroEnemigo>& registros,
                         std::vector<RegistroEnemigo>& ordenados) const;
};

// Construye un enemigo de la variante descrita por el registro en (x, y).
Enemigo crearEnemigoDesdeCatalogo(const RegistroEnemigo& registro, float x, float y);

#endif
