#include "Arma.h"
#include "ArchivoPartidaEnCurso.h"
#include <cmath>
#include <cstring>

Arma::Arma(int id, const char* nombre, int dano, float velocidadAtaque,
           float alcance, int nivelMaximo, int cantidadProyectiles,
           float dispersion, int maximoImpactos) {
    if (id > 0) {
        _id = id;
    } else {
        _id = 0;
    }

    for (int i = 0; i < 30; i++) {
        _nombre[i] = '\0';
    }
    if (nombre != NULL) {
        strcpy(_nombre, nombre);
    }

    if (dano > 0) {
        _dano = dano;
    } else {
        _dano = 0;
    }

    if (velocidadAtaque > 0.0f) {
        _velocidadAtaque = velocidadAtaque;
    } else {
        _velocidadAtaque = 0.0f;
    }

    if (alcance > 0.0f) {
        _alcance = alcance;
    } else {
        _alcance = 0.0f;
    }

    if (nivelMaximo > 0) {
        _nivelActual = 1;
        _nivelMaximo = nivelMaximo;
    } else {
        _nivelActual = 0;
        _nivelMaximo = 0;
    }

    _tiempoRestante = 0.0f;
    _porcentajeDano = 0;
    _porcentajeCadencia = 0;
    _especiales = 0;

    if (cantidadProyectiles < 1) {
        _cantidadProyectiles = 1;
    } else if (cantidadProyectiles > 9) {
        _cantidadProyectiles = 9;
    } else {
        _cantidadProyectiles = cantidadProyectiles;
    }

    if (dispersion >= 0.0f && dispersion <= 3.14159265f) {
        _dispersion = dispersion;
    } else {
        _dispersion = 0.0f;
    }

    if (maximoImpactos < 1) {
        _maximoImpactos = 1;
    } else if (maximoImpactos > 6) {
        _maximoImpactos = 6;
    } else {
        _maximoImpactos = maximoImpactos;
    }
}

void Arma::actualizar(float segundos) {
    if (segundos <= 0.0f) {
        return;
    }

    _tiempoRestante -= segundos;
    if (_tiempoRestante < 0.0f) {
        _tiempoRestante = 0.0f;
    }
}

bool Arma::intentarDisparar(Proyectil& proyectil, Posicion origen,
                            Posicion objetivo, float velocidadProyectil,
                            float anchoProyectil, float altoProyectil) {
    if (!puedeDisparar() || proyectil.estaActivo() || velocidadProyectil <= 0.0f) {
        return false;
    }

    float diferenciaX = objetivo.obtenerX() - origen.obtenerX();
    float diferenciaY = objetivo.obtenerY() - origen.obtenerY();
    float distancia = sqrt(diferenciaX * diferenciaX + diferenciaY * diferenciaY);

    if (distancia <= 0.0f || distancia > _alcance) {
        return false;
    }

    float velocidadX = (diferenciaX / distancia) * velocidadProyectil;
    float velocidadY = (diferenciaY / distancia) * velocidadProyectil;

    Posicion posicionInicial(origen.obtenerX() - anchoProyectil / 2.0f,
                             origen.obtenerY() - altoProyectil / 2.0f);

    Proyectil nuevoProyectil(posicionInicial, velocidadX, velocidadY,
                             anchoProyectil, altoProyectil,
                             obtenerDano(), _id, obtenerMaximoImpactos());
    nuevoProyectil.limitarAlcance(_alcance);

    if (!nuevoProyectil.estaActivo()) {
        return false;
    }

    proyectil = nuevoProyectil;
    _tiempoRestante = 1.0f / obtenerVelocidadAtaque();
    return true;
}

bool Arma::intentarDispararRafaga(std::vector<Proyectil>& proyectiles, Posicion origen,
                                  Posicion objetivo, float velocidadProyectil,
                                  float anchoProyectil, float altoProyectil) {
    Posicion posicionVacia(0.0f, 0.0f);

    Proyectil central(posicionVacia, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    if (!intentarDisparar(central, origen, objetivo, velocidadProyectil,
                          anchoProyectil, altoProyectil)) {
        return false;
    }

    int cantidad = obtenerCantidadProyectiles();
    float dispersion = 0.1745329f;
    if (_dispersion > 0.0f) {
        dispersion = _dispersion;
    }

    for (int i = 0; i < cantidad; i++) {
        Proyectil perdigon = central;
        if (cantidad > 1) {
            float angulo = -dispersion / 2.0f + dispersion * i / (cantidad - 1);
            perdigon.desviar(angulo);
        }
        proyectiles.push_back(perdigon);
    }

    return true;
}

void Arma::reiniciar() {
    _tiempoRestante = 0.0f;
}

void Arma::configurarMejoras(int porcentajeDano, int porcentajeCadencia, int especiales) {
    float anterior = obtenerVelocidadAtaque();

    if (porcentajeDano > 0) {
        _porcentajeDano = porcentajeDano;
    } else {
        _porcentajeDano = 0;
    }

    if (porcentajeCadencia > 0) {
        _porcentajeCadencia = porcentajeCadencia;
    } else {
        _porcentajeCadencia = 0;
    }

    int topeEspecial = 4;
    if (_id == 4) {
        topeEspecial = 3;
    }

    if (especiales < 0) {
        _especiales = 0;
    } else if (especiales > topeEspecial) {
        _especiales = topeEspecial;
    } else {
        _especiales = especiales;
    }

    float nuevaVelocidad = obtenerVelocidadAtaque();
    if (anterior > 0.0f && nuevaVelocidad > 0.0f) {
        _tiempoRestante *= anterior / nuevaVelocidad;
    }
}

int Arma::obtenerId() const {
    return _id;
}

const char* Arma::obtenerNombre() const {
    return _nombre;
}

int Arma::obtenerDano() const {
    return (_dano * (100 + _porcentajeDano) + 99) / 100;
}

float Arma::obtenerVelocidadAtaque() const {
    return _velocidadAtaque * (1.0f + 0.01f * _porcentajeCadencia);
}

float Arma::obtenerAlcance() const {
    return _alcance;
}

int Arma::obtenerCantidadProyectiles() const {
    if (_id == 4) {
        return _cantidadProyectiles;
    }

    int maximo = 9;
    if (_id == 1 || _id == 2) {
        maximo = 5;
    }

    int total = _cantidadProyectiles + _especiales;
    if (total < maximo) {
        return total;
    }
    return maximo;
}

int Arma::obtenerMaximoImpactos() const {
    int total = _maximoImpactos;
    if (_id == 4) {
        total += _especiales;
    }

    if (total < 6) {
        return total;
    }
    return 6;
}

int Arma::obtenerNivelActual() const {
    return _nivelActual;
}

int Arma::obtenerNivelMaximo() const {
    return _nivelMaximo;
}

bool Arma::puedeDisparar() const {
    return _dano > 0 && _velocidadAtaque > 0.0f && _tiempoRestante <= 0.0f;
}

bool Arma::transferirEstado(ArchivoPartidaEnCurso& archivo) {
    return archivo(_tiempoRestante, _nivelActual, _porcentajeDano, _porcentajeCadencia, _especiales) &&
           _tiempoRestante >= 0.0f &&
           _nivelActual >= 0 && _nivelActual <= _nivelMaximo &&
           _porcentajeDano >= 0 && _porcentajeCadencia >= 0 &&
           _especiales >= 0 && _especiales <= 4;
}
