#include "AspectoEncuentros.h"

#include <cstdio>

AspectoEncuentros::AspectoEncuentros(const char* carpeta)
{
    for (int i = 0; i < CANTIDAD_ENCUENTROS; i++)
    {
        _recortes[i] = sf::IntRect();
        _anchosCelda[i] = 0;
        _disponibles[i] = false;

        for (int j = 0; j < CANTIDAD_ESTADOS_ENCUENTRO; j++)
        {
            _puntosApoyo[i][j] = sf::Vector2f(0.0f, 0.0f);
        }
    }

    _disponibles[0] = cargar(0, carpeta, "estacion_mejoras_v1.png");
    _disponibles[1] = cargar(1, carpeta, "contenedor_suministros_v1.png");
}

bool AspectoEncuentros::cargar(int indice, const char* carpeta,
                               const char* nombre)
{
    if (carpeta == NULL || nombre == NULL ||
        indice < 0 || indice >= CANTIDAD_ENCUENTROS)
    {
        return false;
    }

    char rutas[2][512];
    snprintf(rutas[0], sizeof(rutas[0]), "%s/%s", carpeta, nombre);
    snprintf(rutas[1], sizeof(rutas[1]), "../../%s/%s", carpeta, nombre);

    sf::Image imagen;
    bool cargada = false;

    for (int i = 0; i < 2; i++)
    {
        FILE* archivo = fopen(rutas[i], "rb");
        if (archivo != NULL)
        {
            fclose(archivo);
            if (imagen.loadFromFile(rutas[i]))
            {
                cargada = true;
                break;
            }
        }
    }

    if (!cargada)
    {
        return false;
    }

    sf::Vector2u tamanio = imagen.getSize();
    if (tamanio.x < 2 || tamanio.y == 0 || tamanio.x % 2 != 0)
    {
        return false;
    }

    unsigned int anchoCelda = tamanio.x / 2;
    unsigned int izquierda = anchoCelda;
    unsigned int arriba = tamanio.y;
    unsigned int derecha = 0;
    unsigned int abajo = 0;

    bool estadosVisibles[CANTIDAD_ESTADOS_ENCUENTRO] = {false, false};
    unsigned int izquierdas[CANTIDAD_ESTADOS_ENCUENTRO] = {anchoCelda, anchoCelda};
    unsigned int derechas[CANTIDAD_ESTADOS_ENCUENTRO] = {0, 0};
    unsigned int bases[CANTIDAD_ESTADOS_ENCUENTRO] = {0, 0};

    for (unsigned int y = 0; y < tamanio.y; y++)
    {
        for (unsigned int x = 0; x < tamanio.x; x++)
        {
            if (imagen.getPixel(sf::Vector2u(x, y)).a >= 32)
            {
                unsigned int estado = x / anchoCelda;
                unsigned int localX = x % anchoCelda;

                estadosVisibles[estado] = true;

                if (localX < izquierdas[estado])
                {
                    izquierdas[estado] = localX;
                }
                if (localX > derechas[estado])
                {
                    derechas[estado] = localX;
                }
                if (y > bases[estado])
                {
                    bases[estado] = y;
                }

                if (localX < izquierda)
                {
                    izquierda = localX;
                }
                if (y < arriba)
                {
                    arriba = y;
                }
                if (localX > derecha)
                {
                    derecha = localX;
                }
                if (y > abajo)
                {
                    abajo = y;
                }
            }
        }
    }

    if (!estadosVisibles[0] || !estadosVisibles[1] ||
        !_texturas[indice].loadFromImage(imagen))
    {
        return false;
    }

    // Un recorte comun conserva la escala; cada base corrige el margen del dibujo.
    _recortes[indice] = sf::IntRect(
        sf::Vector2i(static_cast<int>(izquierda), static_cast<int>(arriba)),
        sf::Vector2i(static_cast<int>(derecha - izquierda + 1),
                     static_cast<int>(abajo - arriba + 1)));
    _anchosCelda[indice] = static_cast<int>(anchoCelda);

    for (int estado = 0; estado < CANTIDAD_ESTADOS_ENCUENTRO; estado++)
    {
        float apoyoX = (izquierdas[estado] + derechas[estado] + 1) / 2.0f - static_cast<float>(izquierda);
        float apoyoY = static_cast<float>(bases[estado] + 1 - arriba);
        _puntosApoyo[indice][estado] = sf::Vector2f(apoyoX, apoyoY);
    }

    _texturas[indice].setSmooth(false);
    return true;
}

bool AspectoEncuentros::texturaDisponible(TipoEncuentro tipo) const
{
    int indice = (tipo == TipoEncuentro::Estacion) ? 0 : 1;
    return _disponibles[indice];
}

void AspectoEncuentros::dibujar(sf::RenderTarget& destino,
                                const ObjetoEncuentro& objeto,
                                bool cerca, bool puedeInteractuar) const
{
    if (!objeto.presente)
    {
        return;
    }

    bool estacion = (objeto.tipo == TipoEncuentro::Estacion);
    int indice = estacion ? 0 : 1;

    if (cerca && !objeto.usado)
    {
        sf::CircleShape indicador(58.0f, 32);
        indicador.setOrigin(sf::Vector2f(58.0f, 58.0f));
        indicador.setScale(sf::Vector2f(1.0f, 0.35f));
        indicador.setPosition(sf::Vector2f(objeto.posicion.obtenerX(),
                                           objeto.posicion.obtenerY() + 28.0f));
        indicador.setFillColor(sf::Color::Transparent);
        indicador.setOutlineThickness(3.0f);

        if (puedeInteractuar)
        {
            if (estacion)
            {
                indicador.setOutlineColor(sf::Color(85, 235, 165));
            }
            else
            {
                indicador.setOutlineColor(sf::Color(255, 200, 70));
            }
        }
        else
        {
            indicador.setOutlineColor(sf::Color(155, 155, 155));
        }

        destino.draw(indicador);
    }

    if (!_disponibles[indice])
    {
        dibujarRespaldo(destino, objeto);
        return;
    }

    sf::IntRect recorte = _recortes[indice];
    if (objeto.usado)
    {
        recorte.position.x += _anchosCelda[indice];
    }

    sf::Sprite figura(_texturas[indice], recorte);
    float ancho = static_cast<float>(recorte.size.x);
    float alto = static_cast<float>(recorte.size.y);
    float altoObjetivo = estacion ? 120.0f : 80.0f;
    float escalaX = 96.0f / ancho;
    float escalaY = altoObjetivo / alto;
    float escala = (escalaX < escalaY) ? escalaX : escalaY;

    int estado = objeto.usado ? 1 : 0;
    figura.setOrigin(_puntosApoyo[indice][estado]);
    figura.setScale(sf::Vector2f(escala, escala));
    figura.setPosition(sf::Vector2f(objeto.posicion.obtenerX(),
                                    objeto.posicion.obtenerY() + 28.0f));
    destino.draw(figura);
}

void AspectoEncuentros::dibujarRespaldo(sf::RenderTarget& destino,
                                        const ObjetoEncuentro& objeto) const
{
    bool estacion = (objeto.tipo == TipoEncuentro::Estacion);
    float alto = estacion ? 120.0f : 80.0f;
    float izquierda = objeto.posicion.obtenerX() - 48.0f;
    float arriba = objeto.posicion.obtenerY() + 28.0f - alto;

    sf::RectangleShape cuerpo(sf::Vector2f(96.0f, alto));
    cuerpo.setPosition(sf::Vector2f(izquierda, arriba));
    cuerpo.setFillColor(sf::Color(60, 69, 76));
    cuerpo.setOutlineThickness(2.0f);
    cuerpo.setOutlineColor(sf::Color(125, 135, 140));
    destino.draw(cuerpo);

    sf::RectangleShape panel(sf::Vector2f(64.0f, estacion ? 42.0f : 36.0f));
    panel.setPosition(sf::Vector2f(izquierda + 16.0f, arriba + 14.0f));
    if (objeto.usado)
    {
        panel.setFillColor(sf::Color(15, 20, 24));
    }
    else if (estacion)
    {
        panel.setFillColor(sf::Color(30, 150, 100));
    }
    else
    {
        panel.setFillColor(sf::Color(100, 112, 120));
    }
    destino.draw(panel);

    sf::RectangleShape banda(sf::Vector2f(72.0f, 10.0f));
    banda.setPosition(sf::Vector2f(izquierda + 12.0f, objeto.posicion.obtenerY() + 10.0f));
    banda.setFillColor(sf::Color(210, 155, 40));
    destino.draw(banda);

    if (!objeto.usado)
    {
        sf::RectangleShape luz(sf::Vector2f(12.0f, 6.0f));
        luz.setPosition(sf::Vector2f(izquierda + 42.0f, objeto.posicion.obtenerY()));
        luz.setFillColor(estacion ? sf::Color(85, 235, 165) : sf::Color(255, 200, 70));
        destino.draw(luz);
    }
}
