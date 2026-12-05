#ifndef GESTOR_OLEADAS_H
#define GESTOR_OLEADAS_H

class ArchivoPartidaEnCurso;

#include "ArchivoEnemigos.h"
#include "Enemigo.h"
#include "TiposCompartidos.h"

#include <vector>

class GestorOleadas {
public:
    bool transferirEstado(ArchivoPartidaEnCurso& archivo);

    GestorOleadas();

    void actualizar(Posicion posicionJugador, float dt);
    void reiniciar();

    const std::vector<Enemigo>& obtenerEnemigos() const;
    std::vector<Enemigo>& obtenerEnemigos();

    int cantidadEnemigos() const;
    int enemigosEliminados() const;
    void danarATodos(int cantidad);

    bool catalogoDisponible() const;
    float tiempoDePartida() const;
    int oleadaActual() const;
    float intervaloActual() const;
    int maximoVivosActual() const;

    bool jefeEnCamino() const;
    float segundosParaElJefe() const;
    bool jefeEstaVivo() const;
    bool jefeFueDerrotado() const;

private:
    std::vector<Enemigo> enemigos;
    float tiempoPartida;
    float tiempoAcumulado;

    std::vector<RegistroEnemigo> catalogo;
    bool _catalogoDisponible;

    int totalEliminados;

    bool jefeGenerado;
    bool jefeDerrotado;
    int idInstanciaJefe;
    int siguienteIdInstancia;

    float progresoDificultad() const;
    Posicion posicionDeAparicion(Posicion centro);
    TipoEnemigo variantePorAparecer();
    Enemigo fabricar(TipoEnemigo tipo, float x, float y) const;

    void generarJefeSiCorresponde(Posicion posicionJugador);
    void generarSiCorresponde(Posicion posicionJugador, float dt);
    void moverEnemigos(Posicion posicionJugador, float dt);
    void detectarJefeDerrotado();
    void quitarMuertos();
};

#endif // GESTOR_OLEADAS_H
