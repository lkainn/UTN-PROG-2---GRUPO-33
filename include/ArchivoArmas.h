#ifndef ARCHIVO_ARMAS_H
#define ARCHIVO_ARMAS_H

#include <cstdio>
#include <vector>

const int TAMANIO_NOMBRE_ARCHIVO = 30;

class RegistroArma
{
public:
    RegistroArma(int idArma = 0, const char* nombre = "", int dano = 0,
                 float velocidadAtaque = 0.0f, float alcance = 0.0f,
                 int nivelMaximo = 0, bool eliminado = false);

    int obtenerIdArma() const;
    const char* obtenerNombre() const;
    int obtenerDano() const;
    float obtenerVelocidadAtaque() const;
    float obtenerAlcance() const;
    int obtenerNivelMaximo() const;
    bool estaEliminada() const;
    bool establecerEliminado(bool eliminado);
    bool esValido() const;

private:
    int _idArma;
    char _nombre[TAMANIO_NOMBRE_ARCHIVO];
    int _dano;
    float _velocidadAtaque;
    float _alcance;
    int _nivelMaximo;
    bool _eliminado;
};

class ArchivoArmas
{
public:
    // Carga los registros en orden de ID si el archivo es valido.
    bool leerCatalogo(std::vector<RegistroArma>& catalogo) const;
    bool guardarCatalogo(const std::vector<RegistroArma>& catalogo) const;

private:
    bool obtenerRuta(char* ruta, int capacidad) const;
    bool leerRegistro(FILE* archivo, RegistroArma& registro) const;
    bool escribirRegistro(FILE* archivo, const RegistroArma& registro) const;
    bool ordenarCatalogo(const std::vector<RegistroArma>& registros,
                         std::vector<RegistroArma>& ordenados) const;
};

#endif // ARCHIVO_ARMAS_H
