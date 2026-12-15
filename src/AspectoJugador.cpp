#include "AspectoJugador.h"

#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>

const float ALTO_PERSONAJE = 144.0f;
const float DISTANCIA_CICLO = 100.0f;
const float PI = 3.14159265f;
const float BALANCEO_HOMBRO = 3.0f;
const float COMPENSACION_CODO = 0.8f;
const sf::Vector2f HOMBROS[2] = {{235.0f, 565.0f}, {930.0f, 440.0f}};
const sf::Vector2f CODOS[2] = {{180.0f, 785.0f}, {1030.0f, 660.0f}};
const sf::Vector2f PALMAS[2] = {{205.0f, 990.0f}, {1125.0f, 855.0f}};

bool AspectoJugador::esFinito(float valor) const
{
    return valor >= -FLT_MAX && valor <= FLT_MAX;
}

void AspectoJugador::dibujarPieza(sf::RenderTarget& destino, const sf::Transform& transformacion,
                                  sf::Color color, const sf::Vector2f contorno[], int cantidad) const
{
    sf::Vertex vertices[12]{};
    if (cantidad < 3 || cantidad > 12)
    {
        return;
    }
    for (int i = 0; i < cantidad; i++)
    {
        vertices[i].position = contorno[i];
        vertices[i].texCoords = contorno[i];
        vertices[i].color = color;
    }
    sf::RenderStates estados;
    estados.texture = &_textura;
    estados.transform = transformacion;
    destino.draw(vertices, cantidad, sf::PrimitiveType::TriangleFan, estados);
}

sf::Transform AspectoJugador::girarPieza(sf::Transform padre, sf::Vector2f pivote, float grados) const
{
    padre.rotate(sf::degrees(grados), pivote);
    return padre;
}

AspectoJugador::AspectoJugador(const char* carpeta)
{
    if (carpeta == nullptr)
    {
        return;
    }
    _usaAtlas = cargarAtlas(carpeta);
    _disponible = _usaAtlas || cargar(carpeta);
}

bool AspectoJugador::cargarAtlas(const char* carpeta)
{
    char ruta[32768];
    if (std::strlen(carpeta) + std::strlen("../../") + sizeof("/remache_atlas") > sizeof(ruta))
    {
        return false;
    }
    std::strcpy(ruta, carpeta);
    std::strcpy(&ruta[std::strlen(ruta)], "/remache_atlas");
    if (cargarAtlasDesde(ruta))
    {
        return true;
    }
    std::strcpy(ruta, "../../");
    std::strcpy(&ruta[std::strlen(ruta)], carpeta);
    std::strcpy(&ruta[std::strlen(ruta)], "/remache_atlas");
    return cargarAtlasDesde(ruta);
}

bool AspectoJugador::leerManos(FILE* archivo, int direccion, int clip, int cuadro)
{
    int vista = -1;
    int animacion = -1;
    int fotograma = -1;
    fscanf(archivo, "%d %d %d", &vista, &animacion, &fotograma);

    if (vista != direccion || animacion != clip || fotograma != cuadro)
    {
        return false;
    }

    for (int mano = 0; mano < 2; mano++)
    {
        float x = -1.0f;
        float y = -1.0f;
        int columna = -1;
        int fila = -1;
        fscanf(archivo, "%f %f %d %d", &x, &y, &columna, &fila);

        if (!esFinito(x) || !esFinito(y) ||
            x < 0 || x > 192 || y < 0 || y > 192 ||
            columna < 0 || columna >= 192 || fila < 0 || fila >= 192)
        {
            return false;
        }
        _palmasAtlas[direccion][clip][cuadro][mano] = Posicion(x, y);
        _recortesDedos[direccion][clip][cuadro][mano] = sf::Vector2i(columna, fila);
    }
    return true;
}

bool AspectoJugador::leerAtlas(FILE* archivo)
{
    int version = 0;
    int celda = 0;
    int cuadros = 0;
    int columnas = 0;
    int direcciones = 0;
    int celdaDedos = 0;
    const char FORMATO[] = "REMACHE_ATLAS";
    char nombre[16]{};
    fscanf(archivo, "%15s", nombre);
    const int LARGO_FORMATO = sizeof(FORMATO);
    for (int i = 0; i < LARGO_FORMATO; i++)
    {
        if (nombre[i] != FORMATO[i])
        {
            return false;
        }
    }

    fscanf(archivo, "%d %d %d %d %d %d",
           &version, &celda, &cuadros, &columnas, &direcciones, &celdaDedos);

    if (version != 1 || celda != 192 || cuadros != 24 || columnas != 6 ||
        direcciones != 8 || celdaDedos != 32)
    {
        return false;
    }

    sf::Vector2f origen;
    float escala = 0.0f;
    float largoPaso = 0.0f;
    float proyeccion = 0.0f;
    fscanf(archivo, "%f %f %f %f %f", &origen.x, &origen.y, &escala, &largoPaso, &proyeccion);

    if (!esFinito(origen.x) || !esFinito(origen.y) ||
        origen.x < 0 || origen.x > 192 || origen.y < 0 || origen.y > 192 ||
        !esFinito(escala) || escala < 0.25f || escala > 4.0f ||
        !esFinito(largoPaso) || largoPaso < 1.0f || largoPaso > 1024.0f ||
        !esFinito(proyeccion) || proyeccion < 0.1f || proyeccion > 1.0f)
    {
        return false;
    }

    for (int direccion = 0; direccion < direcciones; direccion++)
    {
        for (int clip = 0; clip < 2; clip++)
        {
            for (int cuadro = 0; cuadro < cuadros; cuadro++)
            {
                if (!leerManos(archivo, direccion, clip, cuadro))
                {
                    return false;
                }
            }
        }
    }

    _origenAtlas = origen;
    _escalaAtlas = escala;
    _largoPasoAtlas = largoPaso;
    return true;
}

bool AspectoJugador::cargarTexturaAtlas(sf::Texture& textura, const char* carpeta,
                                        const char* nombre, sf::Vector2u medidas)
{
    char ruta[32768];
    if (std::strlen(carpeta) + std::strlen(nombre) + 1 > sizeof(ruta))
    {
        return false;
    }
    std::strcpy(ruta, carpeta);
    std::strcpy(&ruta[std::strlen(ruta)], nombre);
    FILE* archivo = fopen(ruta, "rb");
    if (archivo == nullptr)
    {
        return false;
    }
    fclose(archivo);
    if (!textura.loadFromFile(ruta) || textura.getSize() != medidas)
    {
        return false;
    }
    textura.setSmooth(false);
    return true;
}

bool AspectoJugador::cargarAtlasDesde(const char* carpeta)
{
    char ruta[32768];
    if (std::strlen(carpeta) + sizeof("/animacion.txt") > sizeof(ruta))
    {
        return false;
    }
    std::strcpy(ruta, carpeta);
    std::strcpy(&ruta[std::strlen(ruta)], "/animacion.txt");
    FILE* archivo = fopen(ruta, "r");
    if (archivo == nullptr)
    {
        return false;
    }
    const bool formatoValido = leerAtlas(archivo);
    fclose(archivo);
    if (!formatoValido)
    {
        return false;
    }

    // Solo se activa la animacion cuando las ocho vistas estan completas.
    sf::Texture cuerpos[8];
    sf::Texture dedos[8];
    char cuerpo[] = "/cuerpo_0.png";
    char agarre[] = "/dedos_0.png";
    for (int i = 0; i < 8; i++)
    {
        cuerpo[std::strlen("/cuerpo_")] = '0' + i;
        agarre[std::strlen("/dedos_")] = '0' + i;
        if (!cargarTexturaAtlas(cuerpos[i], carpeta, cuerpo, {1152, 1536}) ||
            !cargarTexturaAtlas(dedos[i], carpeta, agarre, {384, 256}))
        {
            return false;
        }
    }
    for (int i = 0; i < 8; i++)
    {
        _cuerposAtlas[i].swap(cuerpos[i]);
        _dedosAtlas[i].swap(dedos[i]);
    }
    return true;
}

int AspectoJugador::calcularDireccion(float x, float y) const
{
    float angulo = std::atan2(x, y);
    if (angulo < 0.0f)
    {
        angulo += 2.0f * PI;
    }
    // La primera vista apunta hacia abajo y cada sector ocupa 45 grados.
    const int sector = angulo / (PI / 4.0f) + 0.5f;
    return sector % 8;
}

void AspectoJugador::avanzarCiclo(float avance, float largoPaso)
{
    _distanciaCiclo += avance;
    while (_distanciaCiclo >= largoPaso)
    {
        _distanciaCiclo -= largoPaso;
    }
    while (_distanciaCiclo < 0.0f)
    {
        _distanciaCiclo += largoPaso;
    }
}

void AspectoJugador::actualizarAtlas(Posicion posicion)
{
    _enMovimiento = false;
    _ultimoMovimiento = {};
    _avanceUltimo = 0.0f;
    if (!esFinito(posicion.obtenerX()) || !esFinito(posicion.obtenerY()))
    {
        _tienePosicion = false;
        _distanciaCiclo = 0.0f;
        return;
    }
    if (_tienePosicion)
    {
        const float x = posicion.obtenerX() - _posicionAnterior.obtenerX();
        const float y = posicion.obtenerY() - _posicionAnterior.obtenerY();
        const float distancia = std::hypot(x, y);
        if (esFinito(distancia) && distancia >= 0.001f && distancia <= 128.0f)
        {
            _direccionAtlas = calcularDireccion(x, y);
            avanzarCiclo(distancia, _largoPasoAtlas);
            _ultimoMovimiento = {x, y};
            _avanceUltimo = distancia;
            _enMovimiento = true;
        }
        else
        {
            _distanciaCiclo = 0.0f;
        }
    }
    _posicionAnterior = posicion;
    _tienePosicion = true;
}

void AspectoJugador::orientarHacia(Posicion origen, Posicion objetivo)
{
    const float x = objetivo.obtenerX() - origen.obtenerX();
    const float y = objetivo.obtenerY() - origen.obtenerY();
    const float distancia = std::hypot(x, y);
    if (!esFinito(distancia) || distancia < 0.001f)
    {
        return;
    }
    if (!_usaAtlas)
    {
        _miraIzquierda = x < 0.0f;
        return;
    }
    _direccionAtlas = calcularDireccion(x, y);
    if (_ultimoMovimiento.obtenerX() * x + _ultimoMovimiento.obtenerY() * y < 0.0f)
    {
        // Al retroceder, recorrer el ciclo al reves sin reiniciar su fase.
        avanzarCiclo(-2.0f * _avanceUltimo, _largoPasoAtlas);
    }
    _avanceUltimo = 0.0f;
}

float AspectoJugador::obtenerSentido() const
{
    if (_miraIzquierda)
    {
        return -1.0f;
    }
    return 1.0f;
}

Posicion AspectoJugador::obtenerDireccionVista() const
{
    if (!_usaAtlas)
    {
        return {obtenerSentido(), 0.0f};
    }
    const float angulo = _direccionAtlas * PI / 4.0f;
    return {std::sin(angulo), std::cos(angulo)};
}

int AspectoJugador::obtenerCuadroAtlas(bool vivo) const
{
    if (!vivo || !_enMovimiento)
    {
        return 0;
    }
    const int cuadro = _distanciaCiclo / _largoPasoAtlas * 24.0f;
    if (cuadro > 23)
    {
        return 23;
    }
    return cuadro;
}

int AspectoJugador::obtenerClipAtlas(bool vivo) const
{
    if (vivo && _enMovimiento)
    {
        return 0;
    }
    return 1;
}

void AspectoJugador::dibujarAtlas(sf::RenderTarget& destino, Posicion posicion,
                                  bool vivo, sf::Color color) const
{
    const int cuadro = obtenerCuadroAtlas(vivo);
    const int clip = obtenerClipAtlas(vivo);
    sf::Sprite figura(_cuerposAtlas[_direccionAtlas],
        sf::IntRect({(cuadro % 6) * 192, (clip * 4 + cuadro / 6) * 192}, {192, 192}));
    figura.setOrigin(_origenAtlas);
    figura.setScale({_escalaAtlas, _escalaAtlas});
    figura.setPosition({posicion.obtenerX(), posicion.obtenerY()});
    figura.setColor(color);
    destino.draw(figura);
}

bool AspectoJugador::cargar(const char* carpeta)
{
    const char* prefijos[2] = {"", "../../"};
    char ruta[32768];
    sf::Image imagen;
    bool cargada = false;
    for (int i = 0; i < 2 && !cargada; i++)
    {
        // Reservar espacio para la barra y el terminador de la cadena.
        if (std::strlen(prefijos[i]) + std::strlen(carpeta) + std::strlen("remache_v1.png") + 2 > sizeof(ruta))
        {
            return false;
        }
        std::strcpy(ruta, prefijos[i]);
        std::strcpy(&ruta[std::strlen(ruta)], carpeta);
        std::strcpy(&ruta[std::strlen(ruta)], "/");
        std::strcpy(&ruta[std::strlen(ruta)], "remache_v1.png");
        FILE* archivo = fopen(ruta, "rb");
        if (archivo != nullptr)
        {
            fclose(archivo);
            cargada = imagen.loadFromFile(ruta);
        }
    }
    if (!cargada)
    {
        return false;
    }
    const sf::Vector2u tamanio = imagen.getSize();
    if (tamanio.x > sf::Texture::getMaximumSize() || tamanio.y > sf::Texture::getMaximumSize())
    {
        return false;
    }

    const int ancho = tamanio.x;
    const int alto = tamanio.y;
    int izquierda = ancho;
    int arriba = alto;
    int derecha = 0;
    int abajo = 0;
    sf::Vector2u pixel;
    for (int y = 0; y < alto; ++y)
    {
        pixel.y = y;
        for (int x = 0; x < ancho; ++x)
        {
            pixel.x = x;
            // Ignorar residuos casi transparentes mantiene el tamano visible del dibujo.
            if (imagen.getPixel(pixel).a >= 32)
            {
                if (x < izquierda)
                {
                    izquierda = x;
                }
                if (y < arriba)
                {
                    arriba = y;
                }
                if (x > derecha)
                {
                    derecha = x;
                }
                if (y > abajo)
                {
                    abajo = y;
                }
            }
        }
    }
    if (izquierda == ancho || !_textura.loadFromImage(imagen))
    {
        return false;
    }
    // Solo se selecciona la region visible; el PNG original se conserva intacto.
    _recorte = sf::IntRect(
        {izquierda, arriba},
        {derecha - izquierda + 1, abajo - arriba + 1});
    _textura.setSmooth(false);
    return true;
}

void AspectoJugador::actualizar(Posicion posicion)
{
    if (_usaAtlas)
    {
        actualizarAtlas(posicion);
        return;
    }
    if (!esFinito(posicion.obtenerX()) || !esFinito(posicion.obtenerY()))
    {
        _tienePosicion = false;
        _distanciaCiclo = 0.0f;
        _amplitudMovimiento = 0.0f;
        return;
    }
    if (_tienePosicion)
    {
        const float desplazamientoX = posicion.obtenerX() - _posicionAnterior.obtenerX();
        const float desplazamientoY = posicion.obtenerY() - _posicionAnterior.obtenerY();
        const float distancia = std::hypot(desplazamientoX, desplazamientoY);
        if (!esFinito(distancia) || distancia > 128.0f || distancia < 0.001f)
        {
            _distanciaCiclo = 0.0f;
            _amplitudMovimiento = 0.0f;
        }
        else
        {
            if (desplazamientoX != 0.0f)
            {
                _miraIzquierda = desplazamientoX < 0.0f;
            }
            avanzarCiclo(distancia, DISTANCIA_CICLO);
            _amplitudMovimiento += distancia / 16.0f;
            if (_amplitudMovimiento > 1.0f)
            {
                _amplitudMovimiento = 1.0f;
            }
        }
    }
    _posicionAnterior = posicion;
    _tienePosicion = true;
}

void AspectoJugador::reiniciar(Posicion posicion)
{
    _direccionAtlas = 1;
    _enMovimiento = false;
    _miraIzquierda = false;
    _tienePosicion = false;
    _distanciaCiclo = 0.0f;
    _amplitudMovimiento = 0.0f;
    actualizar(posicion);
}

sf::Color AspectoJugador::obtenerColor(bool vivo, bool herido) const
{
    if (!vivo)
    {
        return sf::Color(100, 100, 100);
    }
    if (herido)
    {
        return sf::Color(255, 110, 110);
    }
    if (!_disponible)
    {
        return sf::Color(50, 200, 50);
    }
    return sf::Color::White;
}

void AspectoJugador::dibujar(sf::RenderTarget& destino, Posicion posicion,
                            bool vivo, bool herido) const
{
    if (!esFinito(posicion.obtenerX()) || !esFinito(posicion.obtenerY()))
    {
        return;
    }
    const sf::Color color = obtenerColor(vivo, herido);
    if (_usaAtlas)
    {
        dibujarAtlas(destino, posicion, vivo, color);
        return;
    }
    // Los contornos pertenecen al dibujo aprobado de 1216 x 1293.
    if (_disponible && _amplitudMovimiento > 0.0f && vivo &&
        _textura.getSize() == sf::Vector2u(1216, 1293))
    {
        dibujarArticulado(destino, posicion, color);
        return;
    }
    sf::Vector2f tamanio{48.0f, 48.0f};
    if (_disponible)
    {
        tamanio = {ALTO_PERSONAJE * _recorte.size.x / _recorte.size.y, ALTO_PERSONAJE};
    }
    sf::RectangleShape figura(tamanio);
    figura.setOrigin({tamanio.x / 2.0f, tamanio.y / 2.0f});
    figura.setPosition({posicion.obtenerX(), posicion.obtenerY()});
    if (_disponible)
    {
        figura.setTexture(&_textura);
        figura.setTextureRect(_recorte);
        figura.setScale({obtenerSentido(), 1.0f});
    }
    figura.setFillColor(color);
    destino.draw(figura);
}

float AspectoJugador::obtenerPaso(bool vivo) const
{
    if (!vivo)
    {
        return 0.0f;
    }
    return std::sin(_distanciaCiclo / DISTANCIA_CICLO * 2.0f * PI) * _amplitudMovimiento;
}

sf::Transform AspectoJugador::obtenerTransformacionCuerpo(Posicion posicion, bool vivo) const
{
    const float fase = _distanciaCiclo / DISTANCIA_CICLO * 2.0f * PI;
    float amplitud = 0.0f;
    if (vivo)
    {
        amplitud = _amplitudMovimiento;
    }
    const float escala = ALTO_PERSONAJE / _recorte.size.y;
    sf::Transform raiz;
    raiz.translate({posicion.obtenerX(), posicion.obtenerY()});
    raiz.scale({obtenerSentido() * escala, escala});
    raiz.translate({-_recorte.position.x - _recorte.size.x / 2.0f,
                    -_recorte.position.y - _recorte.size.y / 2.0f});

    sf::Transform cuerpo = raiz;
    cuerpo.translate({0.0f, -8.0f * (1.0f - std::cos(2.0f * fase)) * amplitud});
    return girarPieza(cuerpo, {640.0f, 750.0f}, obtenerPaso(vivo) * 1.2f);
}

sf::Transform AspectoJugador::obtenerTransformacionBrazo(Posicion posicion, int slot,
                                                        bool antebrazo, bool vivo) const
{
    const float paso = obtenerPaso(vivo);
    float signo = 1.0f;
    if (slot == 0)
    {
        signo = -1.0f;
    }
    const float giroHombro = signo * paso * BALANCEO_HOMBRO;
    sf::Transform brazo = girarPieza(obtenerTransformacionCuerpo(posicion, vivo),
                                     HOMBROS[slot], giroHombro);
    if (antebrazo)
    {
        // El codo compensa el paso para mantener firme el arma sostenida.
        brazo = girarPieza(brazo, CODOS[slot], -giroHombro * COMPENSACION_CODO);
    }
    return brazo;
}

Posicion AspectoJugador::obtenerMano(Posicion posicion, int slot, bool vivo) const
{
    if (slot < 0 || slot > 1 || !esFinito(posicion.obtenerX()) || !esFinito(posicion.obtenerY()))
    {
        return posicion;
    }
    if (_usaAtlas)
    {
        const Posicion mano = _palmasAtlas[_direccionAtlas][obtenerClipAtlas(vivo)][obtenerCuadroAtlas(vivo)][slot];
        return {posicion.obtenerX() + (mano.obtenerX() - _origenAtlas.x) * _escalaAtlas,
                posicion.obtenerY() + (mano.obtenerY() - _origenAtlas.y) * _escalaAtlas};
    }
    if (!_disponible || _textura.getSize() != sf::Vector2u(1216, 1293))
    {
        float alto = 48.0f;
        if (_disponible)
        {
            alto = ALTO_PERSONAJE;
        }
        float lado = obtenerSentido();
        if (slot == 0)
        {
            lado = -lado;
        }
        return {posicion.obtenerX() + lado * alto * 0.36f, posicion.obtenerY() + alto * 0.24f};
    }
    const sf::Vector2f mano = obtenerTransformacionBrazo(posicion, slot, true, vivo)
        .transformPoint(PALMAS[slot]);
    return {mano.x, mano.y};
}

void AspectoJugador::dibujarAgarre(sf::RenderTarget& destino, Posicion posicion,
                                  int slot, bool vivo, bool herido) const
{
    if (slot < 0 || slot > 1 || !_disponible ||
        !esFinito(posicion.obtenerX()) || !esFinito(posicion.obtenerY()))
    {
        return;
    }
    const sf::Color color = obtenerColor(vivo, herido);
    if (_usaAtlas)
    {
        const int cuadro = obtenerCuadroAtlas(vivo);
        const int clip = obtenerClipAtlas(vivo);
        const sf::Vector2i recorte = _recortesDedos[_direccionAtlas][clip][cuadro][slot];
        const int mano = slot;
        sf::Sprite figura(_dedosAtlas[_direccionAtlas], sf::IntRect(
            {(mano * 6 + cuadro % 6) * 32, (clip * 4 + cuadro / 6) * 32}, {32, 32}));
        figura.setPosition({posicion.obtenerX() + (recorte.x - _origenAtlas.x) * _escalaAtlas,
                            posicion.obtenerY() + (recorte.y - _origenAtlas.y) * _escalaAtlas});
        figura.setScale({_escalaAtlas, _escalaAtlas});
        figura.setColor(color);
        destino.draw(figura);
        return;
    }
    if (_textura.getSize() != sf::Vector2u(1216, 1293))
    {
        return;
    }
    const sf::Transform mano = obtenerTransformacionBrazo(posicion, slot, true, vivo);
    if (slot == 0)
    {
        const sf::Vector2f dedosCercanos[5] =
            {{220, 935}, {295, 960}, {305, 1040}, {260, 1080}, {210, 1035}};
        dibujarPieza(destino, mano, color, dedosCercanos, 5);
    }
    else
    {
        const sf::Vector2f dedosLejanos[5] =
            {{1145, 790}, {1205, 815}, {1205, 945}, {1150, 980}, {1115, 930}};
        dibujarPieza(destino, mano, color, dedosLejanos, 5);
    }
}

void AspectoJugador::dibujarArticulado(sf::RenderTarget& destino, Posicion posicion,
                                      sf::Color color) const
{
    const float paso = obtenerPaso(true);
    const sf::Transform cuerpo = obtenerTransformacionCuerpo(posicion, true);

    const sf::Transform brazoLejano = obtenerTransformacionBrazo(posicion, 1, false, true);
    const sf::Transform antebrazoLejano = obtenerTransformacionBrazo(posicion, 1, true, true);
    const sf::Vector2f brazoTrasero[6] =
        {{875, 395}, {1010, 415}, {1110, 590}, {1080, 710}, {945, 705}, {865, 565}};
    dibujarPieza(destino, brazoLejano, color, brazoTrasero, 6);
    const sf::Vector2f antebrazoTrasero[6] =
        {{965, 625}, {1125, 615}, {1205, 790}, {1210, 990}, {1080, 1020}, {995, 875}};
    dibujarPieza(destino, antebrazoLejano, color, antebrazoTrasero, 6);

    float giroLejano = 0.0f;
    float giroCercano = 0.0f;
    if (paso < 0.0f)
    {
        giroLejano = paso * 30.0f;
    }
    else
    {
        giroCercano = paso * 30.0f;
    }
    const sf::Transform musloLejano = girarPieza(cuerpo, {775.0f, 780.0f}, -paso * 20.0f);
    const sf::Transform canillaLejana = girarPieza(musloLejano, {800.0f, 945.0f},
                                                 giroLejano);
    const sf::Vector2f musloTrasero[6] =
        {{650, 720}, {885, 710}, {950, 825}, {935, 980}, {750, 1020}, {650, 915}};
    dibujarPieza(destino, musloLejano, color, musloTrasero, 6);
    const sf::Vector2f canillaTrasera[7] =
        {{650, 905}, {930, 885}, {1055, 1000}, {1095, 1110}, {1055, 1190}, {760, 1190}, {630, 1080}};
    dibujarPieza(destino, canillaLejana, color, canillaTrasera, 7);

    // Las zonas rigidas se solapan sobre las raices de los miembros.
    const sf::Vector2f cabeza[6] =
        {{40, 0}, {665, 0}, {865, 195}, {730, 445}, {300, 620}, {40, 440}};
    dibujarPieza(destino, cuerpo, color, cabeza, 6);
    const sf::Vector2f torso[9] =
        {{415, 130}, {850, 130}, {1030, 320}, {1035, 405}, {900, 710}, {780, 825}, {510, 825}, {330, 600}, {330, 350}};
    dibujarPieza(destino, cuerpo, color, torso, 9);

    const sf::Transform musloCercano = girarPieza(cuerpo, {555.0f, 810.0f}, paso * 20.0f);
    const sf::Transform canillaCercana = girarPieza(musloCercano, {500.0f, 990.0f},
                                                  giroCercano);
    const sf::Vector2f musloFrontal[6] =
        {{400, 740}, {650, 760}, {675, 915}, {555, 1050}, {365, 1005}, {375, 865}};
    dibujarPieza(destino, musloCercano, color, musloFrontal, 6);
    const sf::Vector2f canillaFrontal[7] =
        {{360, 920}, {610, 930}, {650, 1160}, {650, 1293}, {280, 1293}, {275, 1140}, {300, 1020}};
    dibujarPieza(destino, canillaCercana, color, canillaFrontal, 7);

    const sf::Transform brazoCercano = obtenerTransformacionBrazo(posicion, 0, false, true);
    const sf::Transform antebrazoCercano = obtenerTransformacionBrazo(posicion, 0, true, true);
    const sf::Vector2f brazoFrontal[6] =
        {{145, 530}, {310, 550}, {330, 690}, {285, 840}, {65, 825}, {85, 650}};
    dibujarPieza(destino, brazoCercano, color, brazoFrontal, 6);
    const sf::Vector2f antebrazoFrontal[7] =
        {{90, 755}, {265, 755}, {320, 915}, {310, 1085}, {110, 1120}, {50, 1000}, {50, 875}};
    dibujarPieza(destino, antebrazoCercano, color, antebrazoFrontal, 7);
    const sf::Vector2f hombro[6] =
        {{160, 255}, {345, 255}, {490, 400}, {430, 570}, {290, 640}, {120, 550}};
    dibujarPieza(destino, cuerpo, color, hombro, 6);
}

bool AspectoJugador::texturaDisponible() const
{
    return _disponible;
}

bool AspectoJugador::animacionDisponible() const
{
    return _usaAtlas;
}
