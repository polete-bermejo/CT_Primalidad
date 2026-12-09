/**
 * @file UlamGridData.h
 * @brief Prepara los datos de algoritmo y de celda que consume la cuadrícula Ulam.
 *
 * Separa el trabajo previo al render de la presentación y navegación de la cuadrícula.
 */
#ifndef PRIMOS_ULAM_GRID_DATA_H
#define PRIMOS_ULAM_GRID_DATA_H

#include "../../algorithms/Ulam.h"

#include <vector>

/** Posiciones, primalidad e indicadores calculados antes de dibujar Ulam. */
struct DatosCuadriculaUlam {
    std::vector<PuntoUlam> puntos;        ///< Coordenadas de los números, ordenadas por valor.
    std::vector<int> punto_por_celda;     ///< Índice en puntos para cada celda; -1 si está vacía.
    std::vector<bool> es_primo;           ///< Tabla indexada por número, calculada con la criba.
    unsigned int lado = 1;                ///< Ancho y alto de la cuadrícula completa.
    unsigned int primos = 0;              ///< Primos entre 2 y el límite.
    unsigned int compuestos = 0;          ///< Compuestos entre 2 y el límite.
    unsigned int primos_diagonales = 0;   ///< Primos situados en cualquiera de las dos diagonales.
};

/**
 * Precalcula posiciones, primalidad y recuentos para la cuadrícula de Ulam.
 * @param limite Último número incluido; el rango válido lo determina la espiral.
 * @return Posiciones, tabla de primalidad y celdas, y estadísticas.
 * @throws std::invalid_argument si limite queda fuera del rango de la espiral.
 */
DatosCuadriculaUlam PrepararDatosCuadriculaUlam(unsigned int limite);

#endif
