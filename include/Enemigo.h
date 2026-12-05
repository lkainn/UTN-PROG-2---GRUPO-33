#ifndef ENEMIGO_H
#define ENEMIGO_H

class ArchivoPartidaEnCurso;

#include "TiposCompartidos.h"

enum class TipoEnemigo {
    Basico,
    Rapido,
    Resistente,
    Jefe
};

class Enemigo {
private:
    int idInstancia;         // unico por enemigo; lo asigna GestorOleadas
    int idEnemigo;           // 1 basico, 2 rapido, 3 resistente, 4 jefe
    float x, y;              // esquina superior izquierda
    float ancho, alto;
    float velocidad;
    int vida;
    int dano;
    char nombre[30];
    int experienciaOtorgada;
    int chatarraOtorgada;

public:
    bool transferirEstado(ArchivoPartidaEnCurso& archivo);

    Enemigo(int _idEnemigo, float _x, float _y, float _ancho, float _alto,
            float _velocidad, int _vida, int _dano, const char* _nombre,
            int _experienciaOtorgada, int _chatarraOtorgada);

    void actualizar(Posicion objetivo, float dt);
    void recibirDanio(int cantidad);
    void asignarIdInstancia(int id);

    Posicion obtenerPosicion() const;
    FormaColision obtenerFormaColision() const;
    int obtenerIdEnemigo() const;
    int obtenerIdInstancia() const;
    int obtenerDano() const;
    Recompensa obtenerRecompensa() const;
    bool estaVivo() const;
};

#endif // ENEMIGO_H
