#include "Jugador.h"
#include "ArchivoPartidaEnCurso.h"
#include "Configuracion.h"
#include "ArchivoJugadores.h"
#include "ArchivoMejoras.h"

#include <climits>
#include <cmath>
#include <cstring>
#include <vector>

Mejora::Mejora(int id, const char* nombreInicial, int actual,
               int maximo, const char* descripcionInicial)
{
    idMejora = id;
    nivelActual = actual;
    nivelMaximo = maximo;

    std::memset(nombre, 0, sizeof(nombre));
    if (nombreInicial != NULL)
    {
        std::strncpy(nombre, nombreInicial, sizeof(nombre) - 1);
    }

    std::memset(descripcion, 0, sizeof(descripcion));
    if (descripcionInicial != NULL)
    {
        std::strncpy(descripcion, descripcionInicial, sizeof(descripcion) - 1);
    }
}

Jugador::Jugador()
{
    // Inicializa la posicion centrada en la ventana
    _posicion = Posicion(Configuracion::ANCHO_VENTANA / 2.0f,
                         Configuracion::ALTO_VENTANA / 2.0f);

    ArchivoJugadores archivo;
    const RegistroJugador registro = archivo.leer();
    _nivel = registro.obtenerNivelMaximo();
    _chatarra = registro.obtenerChatarraTotal();
    _velocidad = 5.0f;
    _vidaMaxima = 100 + (_nivel - 1) * 20;
    _experienciaSiguienteNivel = 100 + (_nivel - 1) * 50;
    _mejorasPendientes = 0;
    _rebotes = 0;

    ArchivoMejoras archivoMejoras;
    std::vector<Mejora> catalogo = archivoMejoras.leerCatalogo();
    for (int i = 0; i < (int)catalogo.size(); i++)
    {
        if (catalogo[i].idMejora == 1)
        {
            _vidaMaxima += catalogo[i].nivelActual * 20;
        }
        else if (catalogo[i].idMejora == 2)
        {
            _velocidad += catalogo[i].nivelActual;
        }
        else if (catalogo[i].idMejora == 3)
        {
            _rebotes = catalogo[i].nivelActual;
        }
    }

    _vida = _vidaMaxima;
    _experiencia = 0;
    _vivo = true;

    // Configuracion del cuadrado de respaldo para pruebas
    _formaGrafica.setSize(sf::Vector2f(48.0f, 48.0f));
    _formaGrafica.setFillColor(sf::Color(50, 200, 50));
    _formaGrafica.setOrigin(_formaGrafica.getGeometricCenter());
    _formaGrafica.setPosition(sf::Vector2f(_posicion.obtenerX(), _posicion.obtenerY()));
}

void Jugador::procesarEntrada()
{
    if (!_vivo)
    {
        return;
    }

    float direccionX = 0.0f;
    float direccionY = 0.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
    {
        direccionY -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
    {
        direccionY += 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        direccionX -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        direccionX += 1.0f;
    }
    moverEnDireccion(direccionX, direccionY);
}

void Jugador::moverEnDireccion(float direccionX, float direccionY)
{
    const float norma = std::sqrt(direccionX * direccionX + direccionY * direccionY);
    if (!_vivo || !std::isfinite(norma) || norma < 0.0001f)
    {
        return;
    }
    _posicion.desplazar((direccionX / norma) * _velocidad,
                        (direccionY / norma) * _velocidad);
}

void Jugador::validarLimites()
{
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

void Jugador::actualizar(bool limitarALaVentana)
{
    if (!_vivo)
    {
        return;
    }
    if (limitarALaVentana)
    {
        validarLimites();
    }
    _formaGrafica.setPosition(sf::Vector2f(_posicion.obtenerX(), _posicion.obtenerY()));
}

void Jugador::recibirDano(int cantidad)
{
    if (!_vivo || cantidad <= 0)
    {
        return;
    }

    _vida -= cantidad;
    if (_vida <= 0)
    {
        _vida = 0;
        _vivo = false;
        _formaGrafica.setFillColor(sf::Color(100, 100, 100));
    }
}

void Jugador::curar(int cantidad)
{
    if (!_vivo || cantidad <= 0)
    {
        return;
    }

    _vida += cantidad;
    if (_vida > _vidaMaxima)
    {
        _vida = _vidaMaxima;
    }
}

void Jugador::verificarSubidaNivel()
{
    while (_experiencia >= _experienciaSiguienteNivel)
    {
        _experiencia -= _experienciaSiguienteNivel;
        _nivel++;
        _experienciaSiguienteNivel += 50;
        _vidaMaxima += 20;
        _vida = _vidaMaxima;
        _mejorasPendientes++;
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
        _mejorasPendientes--;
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
    std::vector<Mejora> catalogo = archivo.leerCatalogo();
    for (int i = 0; i < (int)catalogo.size(); i++)
    {
        if (catalogo[i].idMejora != idMejora ||
            catalogo[i].nivelActual >= catalogo[i].nivelMaximo)
        {
            continue;
        }

        catalogo[i].nivelActual++;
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
            _rebotes++;
        }

        omitirMejora();
        return true;
    }
    return false;
}

void Jugador::ganarExperiencia(int cantidad)
{
    if (!_vivo || cantidad <= 0)
    {
        return;
    }
    _experiencia += cantidad;
    verificarSubidaNivel();
}

void Jugador::ganarChatarra(int cantidad)
{
    if (!_vivo || cantidad <= 0)
    {
        return;
    }
    _chatarra += cantidad;
    guardarProgreso();
}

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
    if (_vivo && cantidad > 0 && _vidaMaxima <= INT_MAX - cantidad)
    {
        _vidaMaxima += cantidad;
        _vida += cantidad;
    }
}

void Jugador::aumentarVelocidad(float cantidad)
{
    if (cantidad > 0.0f)
    {
        _velocidad += cantidad;
    }
}

void Jugador::reiniciar()
{
    _mejorasPendientes = 0;
    _posicion = Posicion(Configuracion::ANCHO_VENTANA / 2.0f,
                         Configuracion::ALTO_VENTANA / 2.0f);
    _vida = _vidaMaxima;
    _vivo = true;
    _formaGrafica.setFillColor(sf::Color(50, 200, 50));
    _formaGrafica.setPosition(sf::Vector2f(_posicion.obtenerX(), _posicion.obtenerY()));
}

void Jugador::dibujar(sf::RenderWindow& ventana)
{
    ventana.draw(_formaGrafica);
}

Posicion Jugador::getPosicion() const
{
    return _posicion;
}

FormaColision Jugador::getFormaColision() const
{
    sf::Vector2f tam = _formaGrafica.getSize();
    return FormaColision(_posicion.obtenerX() - tam.x / 2.0f,
                         _posicion.obtenerY() - tam.y / 2.0f,
                         tam.x, tam.y);
}

int Jugador::getVida() const
{
    return _vida;
}

int Jugador::getVidaMaxima() const
{
    return _vidaMaxima;
}

int Jugador::getNivel() const
{
    return _nivel;
}

int Jugador::getExperiencia() const
{
    return _experiencia;
}

int Jugador::getExperienciaSiguienteNivel() const
{
    return _experienciaSiguienteNivel;
}

int Jugador::getChatarra() const
{
    return _chatarra;
}

float Jugador::getVelocidad() const
{
    return _velocidad;
}

bool Jugador::estaVivo() const
{
    return _vivo;
}

float Jugador::getPorcentajeVida() const
{
    if (_vidaMaxima <= 0)
    {
        return 0.0f;
    }
    return (float)_vida / (float)_vidaMaxima;
}

float Jugador::getPorcentajeExperiencia() const
{
    if (_experienciaSiguienteNivel <= 0)
    {
        return 0.0f;
    }
    return (float)_experiencia / (float)_experienciaSiguienteNivel;
}

void Jugador::setPosicion(Posicion pos)
{
    _posicion = pos;
    _formaGrafica.setPosition(sf::Vector2f(_posicion.obtenerX(), _posicion.obtenerY()));
}

void Jugador::cargarEstado(int vida, int nivel, int exp, int chatarra)
{
    if (nivel < 1)
    {
        _nivel = 1;
    }
    else
    {
        _nivel = nivel;
    }

    if (exp < 0)
    {
        _experiencia = 0;
    }
    else
    {
        _experiencia = exp;
    }

    if (chatarra < 0)
    {
        _chatarra = 0;
    }
    else
    {
        _chatarra = chatarra;
    }

    // Recalcular topes segun el nivel (+20 de vida max y +50 de exp por nivel)
    _vidaMaxima = 100 + (_nivel - 1) * 20;
    _experienciaSiguienteNivel = 100 + (_nivel - 1) * 50;

    if (vida > _vidaMaxima)
    {
        _vida = _vidaMaxima;
    }
    else if (vida < 0)
    {
        _vida = 0;
    }
    else
    {
        _vida = vida;
    }

    if (_vida > 0)
    {
        _vivo = true;
        _formaGrafica.setFillColor(sf::Color(50, 200, 50));
    }
    else
    {
        _vivo = false;
        _formaGrafica.setFillColor(sf::Color(100, 100, 100));
    }
}

bool Jugador::guardarProgreso()
{
    ArchivoJugadores archivo;
    RegistroJugador registro = archivo.leer();

    int nivelMaximo = registro.obtenerNivelMaximo();
    if (_nivel > nivelMaximo)
    {
        nivelMaximo = _nivel;
    }

    registro.establecerNivelMaximo(nivelMaximo);
    registro.establecerChatarraTotal(_chatarra);
    return archivo.guardar(registro);
}

bool Jugador::restablecerProgreso()
{
    ArchivoJugadores archivo;
    ArchivoMejoras archivoMejoras;

    std::vector<Mejora> iniciales;
    iniciales.push_back(Mejora(1, "Vida Maxima", 0, 5, "Aumenta tu salud limite"));
    iniciales.push_back(Mejora(2, "Velocidad", 0, 3, "Corres mas rapido"));
    iniciales.push_back(Mejora(3, "Rebote", 0, 3, "Tus balas rebotan a otro enemigo"));

    RegistroJugador registroInicial(1, 0, 0);
    if (!archivo.guardar(registroInicial) || !archivoMejoras.guardarCatalogo(iniciales))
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
