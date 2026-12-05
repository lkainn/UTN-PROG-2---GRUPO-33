#include "Juego.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>

int main()
{
    srand(time(NULL));

    try
    {
        Juego juego;
        if (!juego.ejecutar())
        {
            return 1;
        }
    }
    catch (const std::runtime_error& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
