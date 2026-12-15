#ifndef PARTIDA_H
#define PARTIDA_H

class ArchivoPartidaEnCurso;

// Estado y resultado de una partida.
// Lleva los mismos datos que guarda cada registro en Partidas.dat.
enum class ResultadoPartida
{
    EnCurso,
    Victoria,
    Derrota
};

class Partida
{
public:
    static const int PUNTOS_POR_ENEMIGO;
    static const int PUNTOS_POR_CHATARRA;
    static const int PUNTOS_POR_VICTORIA;

    Partida(int idJugador);

    bool transferirEstado(ArchivoPartidaEnCurso& archivo);

    // Avanza el reloj de la partida mientras sigue en curso.
    void actualizar(float dt);

    // Datos que informa el ciclo de juego a medida que ocurren.
    void registrarEliminados(int cantidad);
    void registrarChatarra(int cantidad);
    void registrarNivel(int nivel);

    // El primer desenlace define el resultado y congela la partida.
    void marcarVictoria();
    void marcarDerrota();

    bool estaEnCurso() const;
    ResultadoPartida obtenerResultado() const;
    bool fueVictoria() const;

    int obtenerIdPartida() const;
    int obtenerIdJugador() const;
    int obtenerPuntaje() const;
    int obtenerNivelAlcanzado() const;
    int obtenerEnemigosEliminados() const;
    int obtenerChatarraObtenida() const;
    int obtenerDuracionSegundos() const;

    // Numero de registro asignado por ArchivoPartidas al guardar.
    void asignarIdPartida(int id);

private:
    int _idPartida;
    int _idJugador;
    int _puntaje;
    int _nivelAlcanzado;
    int _enemigosEliminados;
    int _chatarraObtenida;
    float _duracionSegundos;
    ResultadoPartida _resultado;

    void recalcularPuntaje();
};

#endif // PARTIDA_H
