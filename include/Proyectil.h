#pragma once

#include "TiposCompartidos.h"

#include <vector>

class ArchivoPartidaEnCurso;

class ImpactoProyectil
{
public:
    ImpactoProyectil(int primeraParte = 0, int segundaParte = 0);
    bool coincideCon(int primeraParte, int segundaParte) const;
    bool transferirEstado(ArchivoPartidaEnCurso& archivo);

private:
    int _primeraParte;
    int _segundaParte;
};

class Proyectil
{
public:
    Proyectil(Posicion posicion, float velocidadX, float velocidadY,
              float ancho, float alto, int dano, int idArma = 0,
              int maximoImpactos = 1);

    bool transferirEstado(ArchivoPartidaEnCurso& archivo);
    void actualizar(float segundos);
    void desactivar();
    void limitarAlcance(float alcance);
    void desviar(float angulo);
    bool registrarImpacto(int primeraParte, int segundaParte = 0);
    void configurarRebotes(int cantidad);
    bool puedeRebotar() const;
    bool yaImpacto(int primeraParte, int segundaParte = 0) const;
    bool rebotarHacia(Posicion objetivo);
    void terminarImpacto();
    bool tieneAlcanceLimitado() const;
    float obtenerDistanciaRestante() const;

    Posicion obtenerPosicion() const;
    FormaColision obtenerFormaColision() const;
    int obtenerDano() const;
    float obtenerAngulo() const;
    float obtenerVelocidad() const;
    int obtenerIdArma() const;
    bool estaActivo() const;

private:
    bool esFinito(float valor) const;

    Posicion _posicion;
    float _velocidadX;
    float _velocidadY;
    float _ancho;
    float _alto;
    int _dano;
    bool _activo;
    bool _alcanceLimitado = false;
    float _distanciaRestante = 0.0f;
    int _idArma;
    int _impactosRestantes;
    int _rebotesRestantes = 0;
    bool _trayectoRebote = false;
    std::vector<ImpactoProyectil> _enemigosImpactados;
};
