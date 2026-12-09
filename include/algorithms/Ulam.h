/**
 * @file Ulam.h
 * @brief Representación por coordenadas y construcción de la espiral de Ulam.
 */
#ifndef PRIMOS_ULAM_H
#define PRIMOS_ULAM_H

#include <vector>

/** Número y coordenadas cartesianas de una posición en la espiral de Ulam. */
struct PuntoUlam {
    unsigned int numero;  ///< Valor colocado en esta posición.
    int x;                ///< Coordenada horizontal con el origen en el centro.
    int y;                ///< Coordenada vertical con el origen en el centro.
};

/**
 * Construye la espiral de Ulam hasta el límite indicado.
 * @param limite Mayor número incluido; debe estar entre 1 y 2 000.
 * @return Un punto por cada número de [1, limite], en orden ascendente.
 * @throws std::invalid_argument si el límite queda fuera del rango permitido.
 */
std::vector<PuntoUlam> ConstruirEspiralUlam(unsigned int limite);

#endif
