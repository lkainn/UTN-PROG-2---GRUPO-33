#include "Jugador.h"
#include "ArchivoPartidaEnCurso.h"
#include "Configuracion.h"
#include "ArchivoJugadores.h"
#include "ArchivoMejoras.h"
#include <algorithm>
#include <limits>
#include <cmath>

Jugador::Jugador() {
    // Inicializa la posicion centrada
    _posicion = { Configuracion::ANCHO_VENTANA / 2.0f, Configuracion::ALTO_VENTANA / 2.0f };
    ArchivoJugadores archivo;
    const RegistroJugador registro = archivo.leer();
    _nivel = registro.obtenerNivelMaximo();
    _chatarra = registro.obtenerChatarraTotal();
    _velocidad = 5.0f;
    _vidaMaxima = 100 + (_nivel - 1) * 20;
    _experienciaSiguienteNivel = 100 + (_nivel - 1) * 50;
    ArchivoMejoras archivoMejoras;
    for (const Mejora& mejora : archivoMejoras.leerCatalogo())
    {
        if (mejora.idMejora == 1)
        {
            _vidaMaxima += mejora.nivelActual * 20;
        }
        else if (mejora.idMejora == 2)
        {
            _velocidad += mejora.nivelActual;
        }
        else if (mejora.idMejora == 3)
        {
            _rebotes = mejora.nivelActual;
        }
    }
    _vida = _vidaMaxima;
    _experiencia = 0;
    _vivo = true;

    // Configuracion cuadrado para pruebas
    _formaGrafica.setSize({ 48.0f, 48.0f });
    _formaGrafica.setFillColor(sf::Color(50, 200, 50));
    _formaGrafica.setOrigin(_formaGrafica.getGeometricCenter());
    _formaGrafica.setPosition({ _posicion.obtenerX(), _posicion.obtenerY() });
}

void Jugador::procesarEntrada()
{
    if (!_vivo)
    {
        return;
    }
    float direccionX = 0.0f;
    float direccionY = 0.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
    {
        direccionY -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
    {
        direccionY += 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        direccionX -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        direccionX += 1.0f;
    }
    moverEnDireccion(direccionX, direccionY);
}

void Jugador::moverEnDireccion(float direccionX, float direccionY)
{
    const float norma = std::hypot(direccionX, direccionY);
    if (!_vivo || !std::isfinite(norma) || norma < 0.0001f)
    {
        return;
    }
    _posicion.desplazar(direccionX / norma * _velocidad, direccionY / norma * _velocidad);
}

void Jugador::validarLimites() {
    float radio = _formaGrafica.getSize().x / 2.0f;

    if (_posicion.obtenerX() - radio < 0.0f)
    {
        _posicion.establecerX(radio);
    }

    if (_posicion.obtenerX() + radio > Configuracion::ANCHO_VENTANA)
    {
        _posicion.establecerX(Configuracion::ANCHO_VENTANA - radio);
    }

    if (_posicion.obtenerY() - radio < 0.0f)
    {
        _posicion.establecerY(radio);
    }

    if (_posicion.obtenerY() + radio > Configuracion::ALTO_VENTANA)
    {
        _posicion.establecerY(Configuracion::ALTO_VENTANA - radio);
    }
}

// Sincroniza el grafico; por defecto tambien conserva los limites de la ventana.
void Jugador::actualizar(bool limitarALaVentana)
{
    if (!_vivo)
    {
        return;
    }
    // TEMPORAL: conservar el limite original salvo en la prueba de camara de Juego.
    if (limitarALaVentana)
    {
        validarLimites();
    }
    _formaGrafica.setPosition({_posicion.obtenerX(), _posicion.obtenerY()});
}

void Jugador::recibirDano(int cantidad) {  // Se resta el dano en la variable
    if (!_vivo || cantidad <= 0) return;  // Se valida si el jugador esta muerto o si la cantidad recibida no es valida

    _vida -= cantidad;
    if (_vida <= 0) {
    _vida = 0;
    _vivo = false;
    _formaGrafica.setFillColor(sf::Color(100, 100, 100));  // Color gris al morir prueba
    }
}

void Jugador::curar(int cantidad) {
    if (!_vivo || cantidad <= 0) return;
    _vida += cantidad;
    if (_vida > _vidaMaxima) {
        _vida = _vidaMaxima;
    }
}

// Algoritmo para procesar la subida de niveles
void Jugador::verificarSubidaNivel()
{
    while (_experiencia >= _experienciaSiguienteNivel)
    {
        _experiencia -= _experienciaSiguienteNivel;
        ++_nivel;
        _experienciaSiguienteNivel += 50;
        _vidaMaxima += 20;
        _vida = _vidaMaxima;
        ++_mejorasPendientes;
        guardarProgreso();
    }
}

bool Jugador::requiereElegirMejora() const
{
    return _mejorasPendientes > 0;
}

void Jugador::omitirMejora()
{
    if (requiereElegirMejora())
    {
        --_mejorasPendientes;
    }
}

int Jugador::getRebotes() const
{
    return _rebotes;
}

bool Jugador::aplicarMejoraElegida(int idMejora)
{
    if (!_vivo || !requiereElegirMejora() || idMejora < 1 || idMejora > 3)
    {
        return false;
    }
    ArchivoMejoras archivo;
    auto catalogo = archivo.leerCatalogo();
    for (Mejora& mejora : catalogo)
    {
        if (mejora.idMejora != idMejora || mejora.nivelActual >= mejora.nivelMaximo)
        {
            continue;
        }
        ++mejora.nivelActual;
        if (!archivo.guardarCatalogo(catalogo))
        {
            return false;
        }
        if (idMejora == 1)
        {
            aumentarVidaMaxima(20);
        }
        else if (idMejora == 2)
        {
            aumentarVelocidad(1.0f);
        }
        else
        {
            ++_rebotes;
        }
        omitirMejora();
        return true;
    }
    return false;
}

void Jugador::ganarExperiencia(int cantidad) {
    if (!_vivo || cantidad <= 0) return;  // Se valida si el jugador esta muerto o si la cantidad recibida no es valida
    _experiencia += cantidad;
    verificarSubidaNivel();
}

void Jugador::ganarChatarra(int cantidad) {
    if (!_vivo || cantidad <=0) return;
    _chatarra += cantidad;
    guardarProgreso();
 }

// Metodos para la estacion de prueba
bool Jugador::gastarChatarra(int cantidad)
{
    if (!_vivo || cantidad <= 0 || cantidad > _chatarra)
    {
        return false;
    }
    _chatarra -= cantidad;
    if (!guardarProgreso())
    {
        _chatarra += cantidad;
        return false;
    }
    return true;
}

void Jugador::aumentarVidaMaxima(int cantidad)
{
    if (_vivo && cantidad > 0 &&
        _vidaMaxima <= std::numeric_limits<int>::max() - cantidad)
    {
        _vidaMaxima += cantidad;
        _vida += cantidad;
    }
}

void Jugador::aumentarVelocidad(float cantidad) {
    if (cantidad > 0.0f) {
        _velocidad += cantidad;
    }
}

void Jugador::reiniciar() {
    _mejorasPendientes = 0;
    _posicion = {
        Configuracion::ANCHO_VENTANA / 2.0f,
        Configuracion::ALTO_VENTANA / 2.0f
    };
    _vida = _vidaMaxima;
    _vivo = true;
    _formaGrafica.setFillColor(sf::Color(50, 200, 50));
    _formaGrafica.setPosition({_posicion.obtenerX(), _posicion.obtenerY()});
}

void Jugador::dibujar(sf::RenderWindow& ventana){
    ventana.draw(_formaGrafica);
}

Posicion Jugador::getPosicion() const {
    return _posicion; }

FormaColision Jugador::getFormaColision() const {
    sf::Vector2f tam = _formaGrafica.getSize();
    return { _posicion.obtenerX() - tam.x / 2.0f, _posicion.obtenerY() - tam.y / 2.0f, tam.x, tam.y };
}

int Jugador::getVida() const { return _vida; }
int Jugador::getVidaMaxima() const { return _vidaMaxima; }
int Jugador::getNivel() const { return _nivel; }
int Jugador::getExperiencia() const { return _experiencia; }
int Jugador::getExperienciaSiguienteNivel() const { return _experienciaSiguienteNivel; }
int Jugador::getChatarra() const { return _chatarra; }
float Jugador::getVelocidad() const { return _velocidad; }
bool Jugador::estaVivo() const { return _vivo; }

float Jugador::getPorcentajeVida() const {
    if (_vidaMaxima <= 0) return 0.0f;
    return static_cast<float>(_vida) / static_cast<float>(_vidaMaxima);
}

float Jugador::getPorcentajeExperiencia() const {
    if (_experienciaSiguienteNivel <= 0) return 0.0f;
    return static_cast<float>(_experiencia) / static_cast<float>(_experienciaSiguienteNivel);
}

void Jugador::setPosicion(Posicion pos) {
    _posicion = pos;
    _formaGrafica.setPosition({ _posicion.obtenerX(), _posicion.obtenerY() });
}

void Jugador::cargarEstado(int vida, int nivel, int exp, int chatarra) {  // Asigna la vida, nivel, experiencia y chatarra al personaje. Al cambiar de nivel cambian los topes del juego, se recalcula la salud maxima, la meta de experiencia, si esta vivo y su color
    // Guardar los datos básicos y evitar valores absurdos
    if (nivel < 1) {
        _nivel = 1;
    }
        else {
            _nivel = nivel;
}

    if (exp < 0) {
        _experiencia = 0;
}
        else {
            _experiencia = exp;
}
    if (chatarra < 0) {
        _chatarra = 0;
}
        else {
            _chatarra = chatarra;
}
// Recalcular los topes del personaje segun su nivel (+20 de vida max y +50 de exp por nivel)
    _vidaMaxima = 100 + (_nivel - 1) * 20;
    _experienciaSiguienteNivel = 100 + (_nivel - 1) * 50;

// Asegurar que la vida actual no supere la nueva vida maxima ni sea menor a 0
    if (vida > _vidaMaxima) {
        _vida = _vidaMaxima;
}
        else if (vida < 0) {
            _vida = 0;
}
        else {
            _vida = vida;
}
// Marcar si el personaje esta vivo o muerto y actualizar su color
    if (_vida > 0) {
        _vivo = true;
        _formaGrafica.setFillColor(sf::Color(50, 200, 50)); // Verde si esta vivo
}
        else {
            _vivo = false;
            _formaGrafica.setFillColor(sf::Color(100, 100, 100)); // Gris si esta muerto
        }
}

bool Jugador::guardarProgreso()
{
    ArchivoJugadores archivo;
    RegistroJugador registro = archivo.leer();
    registro.establecerNivelMaximo(std::max(registro.obtenerNivelMaximo(), _nivel));
    registro.establecerChatarraTotal(_chatarra);
    return archivo.guardar(registro);
}

bool Jugador::restablecerProgreso()
{
    ArchivoJugadores archivo;
    ArchivoMejoras archivoMejoras;
    const std::vector<Mejora> iniciales{
        {1, "Vida Maxima", 0, 5, "Aumenta tu salud limite"},
        {2, "Velocidad", 0, 3, "Corres mas rapido"},
        {3, "Rebote", 0, 3, "Tus balas rebotan a otro enemigo"}};
    if (!archivo.guardar({1, 0, 0}) || !archivoMejoras.guardarCatalogo(iniciales))
    {
        return false;
    }
    _velocidad = 5.0f;
    _rebotes = 0;
    cargarEstado(100, 1, 0, 0);
    reiniciar();
    return true;
}

bool Jugador::transferirEstado(ArchivoPartidaEnCurso& archivo)
{
    if (!archivo(_posicion, _velocidad, _vida, _vidaMaxima, _nivel, _experiencia,
                 _experienciaSiguienteNivel, _chatarra, _vivo, _mejorasPendientes, _rebotes) ||
        _velocidad <= 0.0f || _vida <= 0 || _vida > _vidaMaxima || _nivel < 1 ||
        _experiencia < 0 || _experienciaSiguienteNivel <= 0 || _chatarra < 0 || !_vivo ||
        _mejorasPendientes < 0 || _rebotes < 0)
    {
        return false;
    }
    if (archivo.leyendo())
    {
        setPosicion(_posicion);
        _formaGrafica.setFillColor(sf::Color(50, 200, 50));
    }
    return true;
}
