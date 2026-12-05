#include "EncuentroAleatorio.h"
#include "ArchivoPartidaEnCurso.h"
#include <cmath>
#include <cstdlib>

const float TAMANIO_ZONA = 1200.0f;
const int RADIO_GENERACION = 2;

EncuentroAleatorio::EncuentroAleatorio() {
}

void EncuentroAleatorio::reiniciar() {
    _zonas.clear();
}

bool EncuentroAleatorio::existeZona(int x, int y) const {
    for (const ZonaEncuentro& zona : _zonas) {
        if (zona.x == x && zona.y == y) {
            return true;
        }
    }
    return false;
}

void EncuentroAleatorio::generarAlrededor(Posicion posicion) {
    int centroX = static_cast<int>(floor(posicion.obtenerX() / TAMANIO_ZONA));
    int centroY = static_cast<int>(floor(posicion.obtenerY() / TAMANIO_ZONA));

    for (int y = centroY - RADIO_GENERACION; y <= centroY + RADIO_GENERACION; y++) {
        for (int x = centroX - RADIO_GENERACION; x <= centroX + RADIO_GENERACION; x++) {
            generarZona(x, y);
        }
    }
}

float EncuentroAleatorio::generarAleatorioEntre(float minimo, float maximo) {
    int rango = static_cast<int>(maximo - minimo);
    if (rango <= 0) {
        return minimo;
    }
    return minimo + static_cast<float>(rand() % (rango + 1));
}

Posicion EncuentroAleatorio::calcularPosicionEnZona(int zonaX, int zonaY,
                                                    float minX, float maxX,
                                                    float minY, float maxY) {
    Posicion p(zonaX * TAMANIO_ZONA + generarAleatorioEntre(minX, maxX),
               zonaY * TAMANIO_ZONA + generarAleatorioEntre(minY, maxY));
    return p;
}

void EncuentroAleatorio::generarZona(int x, int y) {
    if (existeZona(x, y)) {
        return;
    }

    ZonaEncuentro zona{};
    zona.x = x;
    zona.y = y;

    // Estacion de mejoras (izquierda de la zona, 15% de probabilidad)
    zona.objetos[0].tipo = TipoEncuentro::Estacion;
    zona.objetos[0].posicion = calcularPosicionEnZona(x, y, 200.0f, 450.0f, 400.0f, 800.0f);
    zona.objetos[0].usado = false;
    zona.objetos[0].presente = (rand() % 100) < 15;

    // Primer cofre (arriba a la derecha, 25% de probabilidad)
    zona.objetos[1].tipo = TipoEncuentro::Cofre;
    zona.objetos[1].posicion = calcularPosicionEnZona(x, y, 700.0f, 1000.0f, 200.0f, 400.0f);
    zona.objetos[1].usado = false;
    zona.objetos[1].presente = (rand() % 100) < 25;

    // Segundo cofre (abajo a la derecha, 25% de probabilidad)
    zona.objetos[2].tipo = TipoEncuentro::Cofre;
    zona.objetos[2].posicion = calcularPosicionEnZona(x, y, 700.0f, 1000.0f, 800.0f, 1000.0f);
    zona.objetos[2].usado = false;
    zona.objetos[2].presente = (rand() % 100) < 25;

    _zonas.push_back(zona);
}

ObjetoEncuentro* EncuentroAleatorio::buscarCercano(Posicion posicion, TipoEncuentro tipo) {
    ObjetoEncuentro* encontrado = NULL;
    float distanciaMinima = 100.0f;

    for (ZonaEncuentro& zona : _zonas) {
        for (ObjetoEncuentro& objeto : zona.objetos) {
            if (!objeto.presente || objeto.usado || objeto.tipo != tipo) {
                continue;
            }

            float dx = posicion.obtenerX() - objeto.posicion.obtenerX();
            float dy = posicion.obtenerY() - objeto.posicion.obtenerY();
            float distancia = sqrt(dx * dx + dy * dy);

            if (distancia <= distanciaMinima) {
                encontrado = &objeto;
                distanciaMinima = distancia;
            }
        }
    }

    return encontrado;
}

const std::list<ZonaEncuentro>& EncuentroAleatorio::obtenerZonas() const {
    return _zonas;
}

bool ObjetoEncuentro::transferirEstado(ArchivoPartidaEnCurso& archivo) {
    return archivo(tipo, posicion, usado, presente) &&
           (tipo == TipoEncuentro::Estacion || tipo == TipoEncuentro::Cofre);
}

bool ZonaEncuentro::transferirEstado(ArchivoPartidaEnCurso& archivo) {
    return archivo(x, y, objetos);
}

bool EncuentroAleatorio::transferirEstado(ArchivoPartidaEnCurso& archivo) {
    int cantidad = static_cast<int>(_zonas.size());
    if (!archivo.leyendo() && cantidad > 100000) {
        return false;
    }

    if (!archivo(cantidad) || cantidad < 0 || cantidad > 100000) {
        return false;
    }

    if (archivo.leyendo()) {
        _zonas.clear();
        for (int i = 0; i < cantidad; i++) {
            ZonaEncuentro zona{};
            if (!archivo(zona) || existeZona(zona.x, zona.y)) {
                return false;
            }
            _zonas.push_back(zona);
        }
        return true;
    }

    for (ZonaEncuentro& zona : _zonas) {
        if (!archivo(zona)) {
            return false;
        }
    }
    return true;
}
