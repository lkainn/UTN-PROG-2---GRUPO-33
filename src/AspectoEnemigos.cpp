#include "AspectoEnemigos.h"
#include "SistemaColisiones.h"
#include <cmath>
#include <cstdio>
#include <cstring>


const int COLUMNAS_ATLAS = 4;
const int FILAS_ATLAS = 7;
const int CUADROS_MARCHA = 16;
const int INICIO_REPOSO = 16;
const int INICIO_CONTACTO = 20;
const int CUADROS_CONTACTO = 8;
const float PI = 3.14159265359f;
const float DURACION_CONTACTO = 0.30f;
const float INTERVALO_CONTACTO = 0.75f;
const float BASE_VISUAL = 80.0f;

AspectoEnemigos::AspectoEnemigos(const char* carpeta, const char* carpetaZancudo,
                                 const char* carpetaYunque, const char* carpetaDesguazador)
{
    _cantidadEstados = 0;

    for (int i = 0; i < CANTIDAD_TIPOS_ENEMIGO; i++)
    {
        _paquetes[i].celda = 192;
        _paquetes[i].origen = sf::Vector2f(0.0f, 0.0f);
        _paquetes[i].escala = 1.0f;
        _paquetes[i].zancada = 64.0f;
        _paquetes[i].proyeccion = 1.0f;
        _paquetes[i].disponible = false;
    }

    for (int i = 0; i < MAX_ESTADOS_ENEMIGOS; i++)
    {
        _estados[i] = crearEstadoInicial();
    }

    _paquetes[0].disponible = cargarPaquete(0, carpeta, "MORDAZA_ATLAS");
    _paquetes[1].disponible = cargarPaquete(1, carpetaZancudo, "ZANCUDO_ATLAS");
    _paquetes[2].disponible = cargarPaquete(2, carpetaYunque, "YUNQUE_ATLAS");
    _paquetes[3].disponible = cargarPaquete(3, carpetaDesguazador, "DESGUAZADOR_ATLAS");
}

bool AspectoEnemigos::cargarPaquete(int indice, const char* carpeta,
                                    const char* formatoEsperado)
{
    if (carpeta == NULL || formatoEsperado == NULL)
    {
        return false;
    }

    if (cargarDesde(indice, carpeta, formatoEsperado))
    {
        return true;
    }

    char rutaAlternativa[512];
    snprintf(rutaAlternativa, sizeof(rutaAlternativa), "../../%s", carpeta);
    return cargarDesde(indice, rutaAlternativa, formatoEsperado);
}

bool AspectoEnemigos::cargarDesde(int indice, const char* carpeta,
                                  const char* formatoEsperado)
{
    int celdaEsperada = (indice == 3) ? 256 : 192;

    char rutaArchivo[512];
    snprintf(rutaArchivo, sizeof(rutaArchivo), "%s/animacion.txt", carpeta);

    FILE* archivo = fopen(rutaArchivo, "r");
    if (archivo == NULL)
    {
        return false;
    }

    char formato[64];
    int version = 0;
    int celda = 0;
    int columnas = 0;
    int filas = 0;
    int direcciones = 0;
    int marcha = 0;
    int contacto = 0;
    float origenX = 0.0f;
    float origenY = 0.0f;
    float escala = 0.0f;
    float zancada = 0.0f;
    float proyeccion = 0.0f;

    int leidos = fscanf(archivo, "%63s %d %d %d %d %d %d %d %f %f %f %f %f",
                        formato, &version, &celda, &columnas, &filas, &direcciones,
                        &marcha, &contacto, &origenX, &origenY, &escala, &zancada, &proyeccion);

    char sobrante[16];
    bool haySobrante = (fscanf(archivo, "%15s", sobrante) == 1);
    fclose(archivo);

    if (leidos != 13 || haySobrante ||
        strcmp(formato, formatoEsperado) != 0 || version != 1 || celda != celdaEsperada ||
        columnas != COLUMNAS_ATLAS || filas != FILAS_ATLAS || direcciones != CANTIDAD_DIRECCIONES ||
        marcha != CUADROS_MARCHA || contacto != CUADROS_CONTACTO ||
        origenX < 0.0f || origenX > celda || origenY < 0.0f || origenY > celda ||
        escala < 0.25f || escala > 2.0f ||
        zancada < 4.0f || zancada > 512.0f ||
        proyeccion < 0.1f || proyeccion > 1.0f)
    {
        return false;
    }

    sf::Image imagenes[CANTIDAD_DIRECCIONES];
    sf::Vector2u tamanioEsperado(static_cast<unsigned int>(celda * COLUMNAS_ATLAS),
                                 static_cast<unsigned int>(celda * FILAS_ATLAS));

    for (int direccion = 0; direccion < CANTIDAD_DIRECCIONES; direccion++)
    {
        char rutaImagen[512];
        snprintf(rutaImagen, sizeof(rutaImagen), "%s/cuerpo_%d.png", carpeta, direccion);

        FILE* entrada = fopen(rutaImagen, "rb");
        if (entrada == NULL)
        {
            return false;
        }
        fclose(entrada);

        if (!imagenes[direccion].loadFromFile(rutaImagen) ||
            imagenes[direccion].getSize() != tamanioEsperado)
        {
            return false;
        }

        for (int cuadro = 0; cuadro < COLUMNAS_ATLAS * FILAS_ATLAS; cuadro++)
        {
            if (cuadro > INICIO_REPOSO && cuadro < INICIO_CONTACTO)
            {
                continue;
            }

            bool visible = false;
            int offsetX = (cuadro % COLUMNAS_ATLAS) * celda;
            int offsetY = (cuadro / COLUMNAS_ATLAS) * celda;

            for (int y = 0; y < celda; y++)
            {
                for (int x = 0; x < celda; x++)
                {
                    sf::Vector2u pixel(static_cast<unsigned int>(offsetX + x),
                                       static_cast<unsigned int>(offsetY + y));
                    if (imagenes[direccion].getPixel(pixel).a > 0)
                    {
                        visible = true;
                        break;
                    }
                }
                if (visible)
                {
                    break;
                }
            }

            if (!visible)
            {
                return false;
            }
        }
    }

    PaqueteAtlas& paquete = _paquetes[indice];
    for (int direccion = 0; direccion < CANTIDAD_DIRECCIONES; direccion++)
    {
        if (!paquete.texturas[direccion].loadFromImage(imagenes[direccion]))
        {
            return false;
        }
        paquete.texturas[direccion].setSmooth(false);
    }

    paquete.celda = celda;
    paquete.origen = sf::Vector2f(origenX, origenY);
    paquete.escala = escala;
    paquete.zancada = zancada;
    paquete.proyeccion = proyeccion;
    return true;
}

bool AspectoEnemigos::formaValida(FormaColision forma) const
{
    return forma.obtenerAncho() > 0.0f && forma.obtenerAlto() > 0.0f;
}

AspectoEnemigos::EstadoVisual AspectoEnemigos::crearEstadoInicial() const
{
    EstadoVisual estado;
    estado.idInstancia = 0;
    estado.anterior = Posicion(0.0f, 0.0f);
    estado.fase = 0.0f;
    estado.tiempoContacto = 0.0f;
    estado.direccion = 1;
    estado.enMovimiento = false;
    estado.enContacto = false;
    estado.presente = false;
    return estado;
}

int AspectoEnemigos::buscarIndiceEstado(int idInstancia) const
{
    for (int i = 0; i < _cantidadEstados; i++)
    {
        if (_estados[i].idInstancia == idInstancia)
        {
            return i;
        }
    }
    return -1;
}

void AspectoEnemigos::eliminarEstado(int indice)
{
    if (indice < 0 || indice >= _cantidadEstados)
    {
        return;
    }

    _estados[indice] = _estados[_cantidadEstados - 1];
    _cantidadEstados--;
}

int AspectoEnemigos::obtenerDireccion(float x, float y, int anterior) const
{
    float distancia = sqrt(x * x + y * y);
    if (distancia < 0.001f)
    {
        return anterior;
    }

    float angulo = atan2(x, y);
    float previo = anterior * PI / 4.0f;
    float diferencia = angulo - previo;

    while (diferencia > PI)
    {
        diferencia -= 2.0f * PI;
    }
    while (diferencia < -PI)
    {
        diferencia += 2.0f * PI;
    }

    // Un margen de tres grados evita alternar vistas en un borde del sector.
    if (fabs(diferencia) <= PI / 8.0f + PI / 60.0f)
    {
        return anterior;
    }

    int sector = static_cast<int>(floor(angulo / (PI / 4.0f) + 0.5f));
    return (sector + CANTIDAD_DIRECCIONES) % CANTIDAD_DIRECCIONES;
}

void AspectoEnemigos::actualizar(const std::vector<Enemigo>& enemigos,
                                 FormaColision jugador, float segundos)
{
    if (segundos <= 0.0f || !formaValida(jugador))
    {
        return;
    }

    for (int i = 0; i < _cantidadEstados; i++)
    {
        _estados[i].presente = false;
    }

    SistemaColisiones colisiones;
    int cantidadEnemigos = static_cast<int>(enemigos.size());

    for (int i = 0; i < cantidadEnemigos; i++)
    {
        const Enemigo& enemigo = enemigos[i];
        FormaColision forma = enemigo.obtenerFormaColision();
        int idEnemigo = enemigo.obtenerIdEnemigo();

        if (!animacionDisponible(idEnemigo) || !enemigo.estaVivo() || !formaValida(forma))
        {
            continue;
        }

        Posicion posicion = enemigo.obtenerPosicion();
        const PaqueteAtlas& paquete = _paquetes[idEnemigo - 1];
        int idInstancia = enemigo.obtenerIdInstancia();
        int indiceEstado = buscarIndiceEstado(idInstancia);

        if (indiceEstado == -1)
        {
            if (_cantidadEstados >= MAX_ESTADOS_ENEMIGOS)
            {
                continue;
            }

            indiceEstado = _cantidadEstados;
            _cantidadEstados++;

            _estados[indiceEstado] = crearEstadoInicial();
            _estados[indiceEstado].idInstancia = idInstancia;
            _estados[indiceEstado].anterior = posicion;

            float dirX = jugador.obtenerX() + jugador.obtenerAncho() / 2.0f
                         - forma.obtenerX() - forma.obtenerAncho() / 2.0f;
            float dirY = jugador.obtenerY() + jugador.obtenerAlto() / 2.0f
                         - forma.obtenerY() - forma.obtenerAlto() / 2.0f;
            _estados[indiceEstado].direccion = obtenerDireccion(dirX, dirY, 1);
        }

        EstadoVisual& estado = _estados[indiceEstado];

        float dx = posicion.obtenerX() - estado.anterior.obtenerX();
        float dy = posicion.obtenerY() - estado.anterior.obtenerY();
        float distancia = sqrt(dx * dx + dy * dy);

        estado.enMovimiento = (distancia > 0.001f && distancia < 128.0f);
        if (estado.enMovimiento)
        {
            estado.direccion = obtenerDireccion(dx, dy, estado.direccion);
            float angulo = estado.direccion * PI / 4.0f;
            float horizontal = sin(angulo);
            float vertical = cos(angulo) * paquete.proyeccion;
            float pasoProyectado = paquete.zancada * sqrt(horizontal * horizontal + vertical * vertical);

            if (pasoProyectado > 0.0f)
            {
                estado.fase = fmod(estado.fase + distancia / pasoProyectado, 1.0f);
            }
        }
        else if (distancia >= 128.0f)
        {
            estado.fase = 0.0f;
        }

        bool contacto = colisiones.hayInterseccion(forma, jugador);
        if (contacto && estado.enContacto)
        {
            estado.tiempoContacto = fmod(estado.tiempoContacto + segundos, INTERVALO_CONTACTO);
        }
        else
        {
            estado.tiempoContacto = 0.0f;
        }

        estado.enContacto = contacto;
        estado.anterior = posicion;
        estado.presente = true;
    }

    for (int i = _cantidadEstados - 1; i >= 0; i--)
    {
        if (!_estados[i].presente)
        {
            eliminarEstado(i);
        }
    }
}

int AspectoEnemigos::obtenerCuadro(const EstadoVisual& estado) const
{
    if (estado.enContacto && estado.tiempoContacto < DURACION_CONTACTO)
    {
        int desplazamiento = static_cast<int>(estado.tiempoContacto / DURACION_CONTACTO * CUADROS_CONTACTO);
        if (desplazamiento > CUADROS_CONTACTO - 1)
        {
            desplazamiento = CUADROS_CONTACTO - 1;
        }
        return INICIO_CONTACTO + desplazamiento;
    }

    if (estado.enMovimiento)
    {
        int cuadro = static_cast<int>(estado.fase * CUADROS_MARCHA);
        if (cuadro > CUADROS_MARCHA - 1)
        {
            cuadro = CUADROS_MARCHA - 1;
        }
        return cuadro;
    }

    return INICIO_REPOSO;
}

bool AspectoEnemigos::dibujar(sf::RenderTarget& destino, const Enemigo& enemigo) const
{
    FormaColision forma = enemigo.obtenerFormaColision();
    int idEnemigo = enemigo.obtenerIdEnemigo();

    if (!animacionDisponible(idEnemigo) || !enemigo.estaVivo() || !formaValida(forma))
    {
        return false;
    }

    int indiceEstado = buscarIndiceEstado(enemigo.obtenerIdInstancia());
    EstadoVisual estadoInicial = crearEstadoInicial();
    const EstadoVisual& estado = (indiceEstado != -1) ? _estados[indiceEstado] : estadoInicial;

    const PaqueteAtlas& paquete = _paquetes[idEnemigo - 1];
    int cuadro = obtenerCuadro(estado);

    sf::IntRect recorte(
        sf::Vector2i((cuadro % COLUMNAS_ATLAS) * paquete.celda,
                     (cuadro / COLUMNAS_ATLAS) * paquete.celda),
        sf::Vector2i(paquete.celda, paquete.celda));

    sf::Sprite figura(paquete.texturas[estado.direccion], recorte);
    figura.setOrigin(paquete.origen);
    figura.setScale(sf::Vector2f(paquete.escala, paquete.escala));
    figura.setPosition(sf::Vector2f(forma.obtenerX() + forma.obtenerAncho() / 2.0f,
                                    forma.obtenerY() + forma.obtenerAlto() / 2.0f + BASE_VISUAL));
    destino.draw(figura);
    return true;
}

void AspectoEnemigos::reiniciar()
{
    _cantidadEstados = 0;
}

bool AspectoEnemigos::animacionDisponible(int idEnemigo) const
{
    return idEnemigo >= 1 && idEnemigo <= CANTIDAD_TIPOS_ENEMIGO &&
           _paquetes[idEnemigo - 1].disponible;
}
