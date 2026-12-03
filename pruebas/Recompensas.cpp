#include "Enemigo.h"
#include "EntornoDatosPrueba.h"

#include <iostream>

namespace {
bool verificar(bool condicion, const char* mensaje) {
    if (!condicion) {
        std::cerr << "Fallo: " << mensaje << '\n';
    }
    return condicion;
}
}

int main() {
    if (!prepararDatosPrueba())
    {
        return 1;
    }

    Enemigo enemigo(
        1, 100.0f, 100.0f, 56.0f, 56.0f,
        150.0f, 100, 10, "Prueba", 10, 5);
    const Recompensa recompensa = enemigo.obtenerRecompensa();

    const Enemigo rapido = crearEnemigo(RAPIDO, 20.0f, 30.0f);
    const FormaColision formaRapido = rapido.obtenerFormaColision();
    const Recompensa recompensaRapido = rapido.obtenerRecompensa();

    const Enemigo resistente = crearEnemigo(RESISTENTE, 40.0f, 50.0f);
    const FormaColision formaResistente = resistente.obtenerFormaColision();
    const Recompensa recompensaResistente = resistente.obtenerRecompensa();

    const Enemigo basico = crearEnemigo(BASICO, 10.0f, 15.0f);
    const FormaColision formaBasico = basico.obtenerFormaColision();
    const Recompensa recompensaBasico = basico.obtenerRecompensa();

    const bool correcto =
        verificar(recompensa.obtenerExperiencia() == 10,
                  "experiencia otorgada por el enemigo") &&
        verificar(recompensa.obtenerChatarra() == 5,
                  "chatarra otorgada por el enemigo") &&
        verificar(formaBasico.obtenerAncho() == 56.0f && formaBasico.obtenerAlto() == 56.0f,
                  "dimensiones del enemigo basico") &&
        verificar(basico.obtenerDano() == 10,
                  "dano del enemigo basico") &&
        verificar(recompensaBasico.obtenerExperiencia() == 5 &&
                      recompensaBasico.obtenerChatarra() == 3,
                  "recompensa del enemigo basico") &&
        verificar(formaRapido.obtenerAncho() == 40.0f && formaRapido.obtenerAlto() == 40.0f,
                  "dimensiones del enemigo rapido") &&
        verificar(rapido.obtenerDano() == 8,
                  "dano del enemigo rapido") &&
        verificar(recompensaRapido.obtenerExperiencia() == 7 &&
                      recompensaRapido.obtenerChatarra() == 2,
                  "recompensa del enemigo rapido") &&
        verificar(formaResistente.obtenerAncho() == 72.0f &&
                      formaResistente.obtenerAlto() == 72.0f,
                  "dimensiones del enemigo resistente") &&
        verificar(resistente.obtenerDano() == 15,
                  "dano del enemigo resistente") &&
        verificar(recompensaResistente.obtenerExperiencia() == 12 &&
                      recompensaResistente.obtenerChatarra() == 6,
                  "recompensa del enemigo resistente");

    if (correcto) {
        std::cout << "Recompensas: pruebas correctas\n";
        return 0;
    }

    return 1;
}
