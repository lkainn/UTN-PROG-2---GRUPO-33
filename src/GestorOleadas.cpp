#include "GestorOleadas.h"
#include "ArchivoPartidaEnCurso.h"

#include <cmath>
#include <cstdlib>

const float DISTANCIA_APARICION = 700.0f;

const float SEGUNDOS_POR_OLEADA = 30.0f;
const float SEGUNDOS_DIFICULTAD_MAXIMA = 300.0f;

const float INTERVALO_APARICION_INICIAL = 1.5f;
const float INTERVALO_APARICION_MINIMO = 0.4f;

const int MAXIMO_VIVOS_INICIAL = 15;
const int MAXIMO_VIVOS_FINAL = 60;

const float SEGUNDOS_APARECE_RAPIDO = 60.0f;
const float SEGUNDOS_APARECE_RESISTENTE = 180.0f;

const float SEGUNDOS_APARECE_JEFE = 300.0f;
const float SEGUNDOS_AVISO_JEFE = 5.0f;
const float FACTOR_INTERVALO_CON_JEFE = 2.0f;

const float VUELTA_COMPLETA = 6.2831853f;

const float AUMENTO_MAXIMO_VIDA = 0.50f;
const float AUMENTO_MAXIMO_DANO = 0.25f;
const float AUMENTO_MAXIMO_VELOCIDAD = 0.15f;
const float AUMENTO_VIDA_POR_MINUTO_INFINITO = 0.25f;
const float AUMENTO_DANO_POR_MINUTO_INFINITO = 0.15f;
const float AUMENTO_VELOCIDAD_POR_MINUTO_INFINITO = 0.05f;
const float TOPE_VELOCIDAD_INFINITA = 0.75f;

int escalarEstadistica(int base, float aumento) {
    float ajustada = base * (1.0f + aumento);
    return static_cast<int>(round(ajustada));
}

Enemigo crearEnemigoBase() {
    return Enemigo(1, 0, 0, 1, 1, 0, 1, 0, "", 0, 0);
}

GestorOleadas::GestorOleadas() {
    tiempoPartida = 0.0f;
    tiempoAcumulado = 0.0f;
    _catalogoDisponible = false;
    totalEliminados = 0;
    jefeGenerado = false;
    jefeDerrotado = false;
    idInstanciaJefe = 0;
    siguienteIdInstancia = 1;

    ArchivoEnemigos archivo;
    _catalogoDisponible = archivo.leerCatalogo(catalogo);
}

bool GestorOleadas::catalogoDisponible() const {
    return _catalogoDisponible;
}

void GestorOleadas::actualizar(Posicion posicionJugador, float dt) {
    tiempoPartida += dt;

    detectarJefeDerrotado();
    generarJefeSiCorresponde(posicionJugador);
    generarSiCorresponde(posicionJugador, dt);
    moverEnemigos(posicionJugador, dt);

    quitarMuertos();
}

void GestorOleadas::reiniciar() {
    ArchivoEnemigos archivo;
    std::vector<RegistroEnemigo> nuevoCatalogo;
    if (archivo.leerCatalogo(nuevoCatalogo)) {
        catalogo = nuevoCatalogo;
        _catalogoDisponible = true;
    }
    enemigos.clear();
    tiempoPartida = 0.0f;
    tiempoAcumulado = 0.0f;
    totalEliminados = 0;
    jefeGenerado = false;
    jefeDerrotado = false;
    idInstanciaJefe = 0;
    siguienteIdInstancia = 1;
}

const std::vector<Enemigo>& GestorOleadas::obtenerEnemigos() const {
    return enemigos;
}

std::vector<Enemigo>& GestorOleadas::obtenerEnemigos() {
    return enemigos;
}

int GestorOleadas::cantidadEnemigos() const {
    return static_cast<int>(enemigos.size());
}

int GestorOleadas::enemigosEliminados() const {
    return totalEliminados;
}

void GestorOleadas::danarATodos(int cantidad) {
    for (Enemigo& enemigo : enemigos) {
        enemigo.recibirDanio(cantidad);
    }
}

float GestorOleadas::tiempoDePartida() const {
    return tiempoPartida;
}

int GestorOleadas::oleadaActual() const {
    return static_cast<int>(tiempoPartida / SEGUNDOS_POR_OLEADA) + 1;
}

float GestorOleadas::progresoDificultad() const {
    if (tiempoPartida >= SEGUNDOS_DIFICULTAD_MAXIMA) {
        return 1.0f;
    }
    return tiempoPartida / SEGUNDOS_DIFICULTAD_MAXIMA;
}

float GestorOleadas::intervaloActual() const {
    float recorrido = INTERVALO_APARICION_INICIAL - INTERVALO_APARICION_MINIMO;
    float intervalo = INTERVALO_APARICION_INICIAL - recorrido * progresoDificultad();

    if (jefeEstaVivo()) {
        return intervalo * FACTOR_INTERVALO_CON_JEFE;
    }
    return intervalo;
}

bool GestorOleadas::jefeEnCamino() const {
    if (jefeGenerado) {
        return false;
    }
    return tiempoPartida >= SEGUNDOS_APARECE_JEFE - SEGUNDOS_AVISO_JEFE;
}

float GestorOleadas::segundosParaElJefe() const {
    if (jefeGenerado) {
        return 0.0f;
    }
    float faltan = SEGUNDOS_APARECE_JEFE - tiempoPartida;
    if (faltan > 0.0f) {
        return faltan;
    }
    return 0.0f;
}

bool GestorOleadas::jefeEstaVivo() const {
    return jefeGenerado && !jefeDerrotado;
}

bool GestorOleadas::jefeFueDerrotado() const {
    return jefeDerrotado;
}

int GestorOleadas::maximoVivosActual() const {
    float recorrido = static_cast<float>(MAXIMO_VIVOS_FINAL - MAXIMO_VIVOS_INICIAL);
    float actual = static_cast<float>(MAXIMO_VIVOS_INICIAL) + recorrido * progresoDificultad();
    return static_cast<int>(actual);
}

Posicion GestorOleadas::posicionDeAparicion(Posicion centro) {
    float fraccion = static_cast<float>(rand() % 360) / 360.0f;
    float angulo = fraccion * VUELTA_COMPLETA;

    return Posicion(centro.obtenerX() + cos(angulo) * DISTANCIA_APARICION,
                    centro.obtenerY() + sin(angulo) * DISTANCIA_APARICION);
}

TipoEnemigo GestorOleadas::variantePorAparecer() {
    TipoEnemigo candidatas[3];
    candidatas[0] = TipoEnemigo::Basico;
    int cantidad = 1;

    if (tiempoPartida >= SEGUNDOS_APARECE_RAPIDO &&
        !catalogo[static_cast<int>(TipoEnemigo::Rapido)].estaEliminado()) {
        candidatas[cantidad] = TipoEnemigo::Rapido;
        cantidad++;
    }
    if (tiempoPartida >= SEGUNDOS_APARECE_RESISTENTE &&
        !catalogo[static_cast<int>(TipoEnemigo::Resistente)].estaEliminado()) {
        candidatas[cantidad] = TipoEnemigo::Resistente;
        cantidad++;
    }

    int indice = rand() % cantidad;
    return candidatas[indice];
}

Enemigo GestorOleadas::fabricar(TipoEnemigo tipo, float x, float y) const {
    RegistroEnemigo registro = catalogo[static_cast<int>(tipo)];

    if (tipo != TipoEnemigo::Jefe) {
        float progreso = progresoDificultad();
        float minutosInfinitos = 0.0f;
        if (jefeDerrotado) {
            minutosInfinitos = (tiempoPartida - SEGUNDOS_DIFICULTAD_MAXIMA) / 60.0f;
        }

        float aumentoVida = AUMENTO_MAXIMO_VIDA * progreso +
                            AUMENTO_VIDA_POR_MINUTO_INFINITO * minutosInfinitos;
        float aumentoDano = AUMENTO_MAXIMO_DANO * progreso +
                            AUMENTO_DANO_POR_MINUTO_INFINITO * minutosInfinitos;
        float aumentoVelocidad = AUMENTO_MAXIMO_VELOCIDAD * progreso +
                                 AUMENTO_VELOCIDAD_POR_MINUTO_INFINITO * minutosInfinitos;

        if (aumentoVelocidad > TOPE_VELOCIDAD_INFINITA) {
            aumentoVelocidad = TOPE_VELOCIDAD_INFINITA;
        }

        registro.establecerVida(escalarEstadistica(registro.obtenerVida(), aumentoVida));
        registro.establecerDano(escalarEstadistica(registro.obtenerDano(), aumentoDano));
        registro.establecerVelocidad(registro.obtenerVelocidad() * (1.0f + aumentoVelocidad));
    }

    return crearEnemigoDesdeCatalogo(registro, x, y);
}

void GestorOleadas::generarJefeSiCorresponde(Posicion posicionJugador) {
    if (jefeGenerado || tiempoPartida < SEGUNDOS_APARECE_JEFE) {
        return;
    }

    Posicion aparicion = posicionDeAparicion(posicionJugador);
    Enemigo jefe = fabricar(TipoEnemigo::Jefe, aparicion.obtenerX(), aparicion.obtenerY());
    jefe.asignarIdInstancia(siguienteIdInstancia);
    siguienteIdInstancia++;
    enemigos.push_back(jefe);

    idInstanciaJefe = enemigos.back().obtenerIdInstancia();
    jefeGenerado = true;
}

void GestorOleadas::detectarJefeDerrotado() {
    if (!jefeGenerado || jefeDerrotado) {
        return;
    }

    for (const Enemigo& enemigo : enemigos) {
        if (enemigo.obtenerIdInstancia() == idInstanciaJefe) {
            if (enemigo.estaVivo()) {
                return;
            }
            break;
        }
    }

    jefeDerrotado = true;
}

void GestorOleadas::generarSiCorresponde(Posicion posicionJugador, float dt) {
    tiempoAcumulado += dt;

    if (tiempoAcumulado < intervaloActual()) {
        return;
    }

    tiempoAcumulado = 0.0f;

    if (cantidadEnemigos() >= maximoVivosActual()) {
        return;
    }

    Posicion aparicion = posicionDeAparicion(posicionJugador);
    Enemigo nuevo = fabricar(variantePorAparecer(), aparicion.obtenerX(), aparicion.obtenerY());
    nuevo.asignarIdInstancia(siguienteIdInstancia);
    siguienteIdInstancia++;
    enemigos.push_back(nuevo);
}

void GestorOleadas::moverEnemigos(Posicion posicionJugador, float dt) {
    for (Enemigo& enemigo : enemigos) {
        FormaColision forma = enemigo.obtenerFormaColision();
        Posicion objetivo(posicionJugador.obtenerX() - forma.obtenerAncho() / 2.0f,
                          posicionJugador.obtenerY() - forma.obtenerAlto() / 2.0f);

        enemigo.actualizar(objetivo, dt);
    }
}

void GestorOleadas::quitarMuertos() {
    int cantidadVivos = 0;
    int total = static_cast<int>(enemigos.size());

    for (int i = 0; i < total; i++) {
        if (enemigos[i].estaVivo()) {
            if (cantidadVivos != i) {
                enemigos[cantidadVivos] = enemigos[i];
            }
            cantidadVivos++;
        } else {
            totalEliminados++;
        }
    }

    while (static_cast<int>(enemigos.size()) > cantidadVivos) {
        enemigos.pop_back();
    }
}

bool GestorOleadas::transferirEstado(ArchivoPartidaEnCurso& archivo) {
    if (!archivo(tiempoPartida, tiempoAcumulado, totalEliminados,
                 jefeGenerado, jefeDerrotado, idInstanciaJefe, siguienteIdInstancia) ||
        !archivo.lista(enemigos, static_cast<unsigned int>(MAXIMO_VIVOS_FINAL + 1), crearEnemigoBase) ||
        tiempoPartida < 0.0f || tiempoPartida >= 1.0e9f || tiempoAcumulado < 0.0f ||
        totalEliminados < 0 || siguienteIdInstancia <= 0 ||
        (jefeGenerado != (idInstanciaJefe != 0)) ||
        (jefeDerrotado && !jefeGenerado)) {
        return false;
    }

    bool tieneJefe = false;
    int cantidad = static_cast<int>(enemigos.size());
    for (int i = 0; i < cantidad; i++) {
        const Enemigo& enemigo = enemigos[i];
        if (enemigo.obtenerIdInstancia() <= 0 || enemigo.obtenerIdInstancia() >= siguienteIdInstancia) {
            return false;
        }
        for (int j = 0; j < i; j++) {
            if (enemigos[j].obtenerIdInstancia() == enemigo.obtenerIdInstancia()) {
                return false;
            }
        }
        if (enemigo.obtenerIdEnemigo() == 4) {
            if (enemigo.obtenerIdInstancia() != idInstanciaJefe) {
                return false;
            }
            tieneJefe = true;
        }
    }
    return tieneJefe == (jefeGenerado && !jefeDerrotado);
}
