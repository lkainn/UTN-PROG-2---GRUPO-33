#ifndef ENCUENTRO_ALEATORIO_H
#define ENCUENTRO_ALEATORIO_H

#include "TiposCompartidos.h"
#include <array>
#include <list>

enum class TipoEncuentro {
    Estacion,
    Cofre
};

struct ObjetoEncuentro {
    TipoEncuentro tipo;
    Posicion posicion;
    bool usado;
    bool presente;
};

struct ZonaEncuentro {
    int x;
    int y;
    std::array<ObjetoEncuentro, 3> objetos;
};

class EncuentroAleatorio {
public:
    EncuentroAleatorio();

    void reiniciar();
    void generarAlrededor(Posicion posicion);
    ObjetoEncuentro* buscarCercano(Posicion posicion, TipoEncuentro tipo);
    const std::list<ZonaEncuentro>& obtenerZonas() const;

private:
    std::list<ZonaEncuentro> _zonas;

    bool existeZona(int x, int y) const;
    void generarZona(int x, int y);
    float generarAleatorioEntre(float minimo, float maximo);
    Posicion calcularPosicionEnZona(int zonaX, int zonaY,
                                    float minX, float maxX,
                                    float minY, float maxY);
};

#endif // ENCUENTRO_ALEATORIO_H
