/**
 * @file PrimesChart.h
 * @brief Interfaz del gráfico comparativo de π(x) y x/ln(x).
 */
#ifndef PRIMOS_PRIMESCHART_H
#define PRIMOS_PRIMESCHART_H

#include "../../algorithms/Prime.h"

#include "ftxui/dom/elements.hpp"

#include <vector>

/**
 * Dibuja π(x) y x / ln(x) con un tamaño que se adapta al terminal.
 * @param puntos Serie precalculada en orden ascendente de x; puede estar vacía.
 * @param ancho_disponible Ancho opcional; un valor negativo usa el ancho del terminal.
 * @param mostrar_en_linea true si comparte una fila y no debe reservar una fila adicional.
 * @return Elemento FTXUI del gráfico o una indicación si no hay datos.
 */
ftxui::Element GraficoComparacionPrimos(
    const std::vector<PuntoComparacionPrimos>& puntos,
    int ancho_disponible = -1,
    bool mostrar_en_linea = false);

#endif
