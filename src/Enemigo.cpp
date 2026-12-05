#include "Enemigo.h"
#include "ArchivoPartidaEnCurso.h"
#include <cstring>
#include <cmath>

Enemigo::Enemigo(int _idEnemigo, float _x, float _y, float _ancho, float _alto,
                 float _velocidad, int _vida, int _dano, const char* _nombre,
                 int _experienciaOtorgada, int _chatarraOtorgada) {
    idInstancia = 0;
    idEnemigo = _idEnemigo;
    x = _x;
    y = _y;
    ancho = _ancho;
    alto = _alto;
    velocidad = _velocidad;
    vida = _vida;
    dano = _dano;

    for (int i = 0; i < 30; i++) {
        nombre[i] = '\0';
    }
    if (_nombre != NULL) {
        strcpy(nombre, _nombre);
    }

    experienciaOtorgada = _experienciaOtorgada;
    chatarraOtorgada = _chatarraOtorgada;
}

void Enemigo::actualizar(Posicion objetivo, float dt) {
    float dx = objetivo.obtenerX() - x;
    float dy = objetivo.obtenerY() - y;
    float distancia = sqrt(dx * dx + dy * dy);

    if (distancia > 0.0f) {
        float paso = velocidad * dt;

        if (paso >= distancia) {
            x = objetivo.obtenerX();
            y = objetivo.obtenerY();
        } else {
            dx /= distancia;
            dy /= distancia;
            x += dx * paso;
            y += dy * paso;
        }
    }
}

void Enemigo::recibirDanio(int cantidad) {
    vida = vida - cantidad;
    if (vida < 0) {
        vida = 0;
    }
}

void Enemigo::asignarIdInstancia(int id) {
    idInstancia = id;
}

Posicion Enemigo::obtenerPosicion() const {
    return Posicion(x, y);
}

FormaColision Enemigo::obtenerFormaColision() const {
    return FormaColision(x, y, ancho, alto);
}

int Enemigo::obtenerIdEnemigo() const {
    return idEnemigo;
}

int Enemigo::obtenerIdInstancia() const {
    return idInstancia;
}

int Enemigo::obtenerDano() const {
    return dano;
}

Recompensa Enemigo::obtenerRecompensa() const {
    return Recompensa(experienciaOtorgada, chatarraOtorgada);
}

bool Enemigo::estaVivo() const {
    return vida > 0;
}

bool Enemigo::transferirEstado(ArchivoPartidaEnCurso& archivo) {
    return archivo(idInstancia, idEnemigo, x, y, ancho, alto, velocidad, vida,
                   dano, experienciaOtorgada, chatarraOtorgada) &&
           archivo.bytes(nombre, sizeof(nombre)) &&
           nombre[sizeof(nombre) - 1] == '\0' &&
           idInstancia > 0 && idEnemigo >= 1 && idEnemigo <= 4 &&
           ancho > 0.0f && alto > 0.0f && velocidad >= 0.0f &&
           vida >= 0 && dano >= 0 &&
           experienciaOtorgada >= 0 && chatarraOtorgada >= 0;
}
