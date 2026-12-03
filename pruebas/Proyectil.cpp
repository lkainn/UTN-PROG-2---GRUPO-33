#include "Proyectil.h"

#include "SistemaColisiones.h"

#include <iostream>

namespace {
bool comprobar(bool condicion, const char* caso) {
    if (!condicion) {
        std::cerr << "Fallo: " << caso << '\n';
    }
    return condicion;
}
}

int main() {
    const SistemaColisiones colisiones;
    bool correcto = true;
    Proyectil proyectil({10.0f, 20.0f}, 100.0f, -20.0f,
                        8.0f, 4.0f, 25);

    correcto &= comprobar(
        proyectil.estaActivo() && proyectil.obtenerDano() == 25,
        "estado y dano iniciales");
    correcto &= comprobar(
        proyectil.obtenerFormaColision().obtenerX() == 10.0f &&
        proyectil.obtenerFormaColision().obtenerY() == 20.0f &&
        proyectil.obtenerFormaColision().obtenerAncho() == 8.0f &&
        proyectil.obtenerFormaColision().obtenerAlto() == 4.0f,
        "forma de colision inicial");

    proyectil.actualizar(0.5f);
    correcto &= comprobar(
        proyectil.obtenerPosicion().obtenerX() == 60.0f &&
        proyectil.obtenerPosicion().obtenerY() == 10.0f,
        "movimiento por tiempo");

    proyectil.desactivar();
    proyectil.actualizar(1.0f);
    correcto &= comprobar(
        !proyectil.estaActivo() &&
        proyectil.obtenerPosicion().obtenerX() == 60.0f &&
        proyectil.obtenerPosicion().obtenerY() == 10.0f,
        "proyectil inactivo no se mueve");

    Proyectil dimensionesInvalidas({0.0f, 0.0f}, 10.0f, 0.0f,
                                   -1.0f, 4.0f, 5);
    correcto &= comprobar(
        !dimensionesInvalidas.estaActivo() &&
        dimensionesInvalidas.obtenerFormaColision().obtenerAncho() == 0.0f,
        "dimensiones invalidas desactivan el proyectil");

    Proyectil proyectilEnEscenario({90.0f, 20.0f}, 20.0f, 0.0f,
                                   5.0f, 5.0f, 10);
    const FormaColision escenario{0.0f, 0.0f, 100.0f, 100.0f};
    correcto &= comprobar(
        colisiones.estaDentroDe(
            proyectilEnEscenario.obtenerFormaColision(), escenario),
        "proyectil dentro del escenario");
    proyectilEnEscenario.actualizar(0.5f);
    correcto &= comprobar(
        !colisiones.estaDentroDe(
            proyectilEnEscenario.obtenerFormaColision(), escenario),
        "proyectil fuera del escenario");

    Proyectil limitado({0.0f, 0.0f}, 800.0f, 0.0f, 8.0f, 4.0f, 10);
    limitado.limitarAlcance(600.0f);
    limitado.actualizar(0.5f);
    correcto &= comprobar(limitado.estaActivo() && limitado.obtenerPosicion().obtenerX() == 400.0f,
                          "proyectil sigue activo antes de agotar alcance");
    limitado.actualizar(0.5f);
    correcto &= comprobar(!limitado.estaActivo() && limitado.obtenerPosicion().obtenerX() == 600.0f,
                          "paso grande termina exactamente en el alcance");
    limitado.actualizar(1.0f);
    correcto &= comprobar(limitado.obtenerPosicion().obtenerX() == 600.0f,
                          "proyectil agotado no vuelve a moverse");
    Proyectil diagonal({-100.0f, -200.0f}, 300.0f, 400.0f, 8.0f, 4.0f, 10);
    diagonal.limitarAlcance(500.0f);
    diagonal.actualizar(2.0f);
    correcto &= comprobar(!diagonal.estaActivo() && diagonal.obtenerPosicion().obtenerX() == 200.0f &&
                          diagonal.obtenerPosicion().obtenerY() == 200.0f,
                          "rango diagonal consume distancia euclidiana desde origen negativo");
    Proyectil invalido({0.0f, 0.0f}, 100.0f, 0.0f, 8.0f, 4.0f, 10);
    invalido.limitarAlcance(-1.0f);
    correcto &= comprobar(!invalido.estaActivo(), "alcance invalido desactiva proyectil");

    Proyectil rebote({0.0f, 0.0f}, 100.0f, 0.0f, 8.0f, 4.0f, 100, 4, 2);
    rebote.configurarRebotes(1);
    correcto &= comprobar(rebote.registrarImpacto(1) && rebote.yaImpacto(1) &&
        rebote.rebotarHacia({0.0f, 20.0f}) && rebote.obtenerDano() == 70 &&
        !rebote.puedeRebotar(), "rebote consume su propio cupo y reduce el dano");
    correcto &= comprobar(!rebote.registrarImpacto(1) && rebote.registrarImpacto(2) &&
        rebote.estaActivo() && rebote.registrarImpacto(3) && !rebote.estaActivo(),
        "rebote conserva la penetracion y evita impactos repetidos");

    Proyectil impactos({0.0f, 0.0f}, 100.0f, 0.0f, 8.0f, 4.0f, 100, 4, 3);
    correcto &= comprobar(!impactos.registrarImpacto(0, 0) && impactos.registrarImpacto(7, 1) &&
        !impactos.yaImpacto(7) && impactos.registrarImpacto(7) &&
        impactos.yaImpacto(7, 1) && impactos.yaImpacto(7) && !impactos.registrarImpacto(7, 1),
        "compara las dos partes y distingue enemigos con la primera parte igual");

    if (correcto) {
        std::cout << "Proyectil: pruebas correctas\n";
    }
    return correcto ? 0 : 1;
}
