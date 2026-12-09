/**
 * @file UlamGridData.cpp
 * @brief Prepara posiciones, primalidad y estadísticas de la cuadrícula Ulam.
 *
 * Construye un índice directo de celdas para evitar recorrer todos los puntos al dibujar.
 */
#include "../../../include/ui/grids/UlamGridData.h"

#include "../../../include/algorithms/Eratosthenes.h"

#include <algorithm>
#include <cstdlib>

/** Prepara los datos de dibujo y los recuentos sin depender de FTXUI. */
DatosCuadriculaUlam PrepararDatosCuadriculaUlam(unsigned int limite) {
    DatosCuadriculaUlam datos;
    datos.puntos = ConstruirEspiralUlam(limite);

    int coordenada_maxima = 0;
    for (const auto& punto : datos.puntos) {
        coordenada_maxima = std::max({coordenada_maxima, std::abs(punto.x), std::abs(punto.y)});
    }

    datos.lado = static_cast<unsigned int>(2 * coordenada_maxima + 1);
    // La tabla permite encontrar el punto de cada celda sin recorrer toda la lista.
    datos.punto_por_celda.assign(datos.lado * datos.lado, -1);
    const int centro = static_cast<int>(datos.lado / 2);
    for (std::size_t indice = 0; indice < datos.puntos.size(); ++indice) {
        const auto& punto = datos.puntos[indice];
        const unsigned int x = static_cast<unsigned int>(punto.x + centro);
        // Las coordenadas matemáticas crecen hacia arriba; las filas de la terminal crecen hacia abajo.
        const unsigned int y = static_cast<unsigned int>(centro - punto.y);
        datos.punto_por_celda[y * datos.lado + x] = static_cast<int>(indice);
    }

    datos.es_primo.assign(limite + 1, false);
    const auto primos = CribaEratostenes(limite);
    datos.primos = static_cast<unsigned int>(primos.size());
    datos.compuestos = limite >= 2 ? limite - 1 - datos.primos : 0;
    // Cada posición de puntos corresponde al número de esa posición más uno.
    for (const int primo : primos) {
        const auto numero = static_cast<unsigned int>(primo);
        datos.es_primo[numero] = true;
        const auto& punto = datos.puntos[numero - 1];
        if (punto.x == punto.y || punto.x == -punto.y) ++datos.primos_diagonales;
    }

    return datos;
}
