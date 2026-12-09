/**
 * @file Prime.h
 * @brief Resultados y operación para comparar el recuento de primos con x/ln(x).
 */
#ifndef PRIMOS_PRIME_H
#define PRIMOS_PRIME_H

#include <cstddef>
#include <vector>

/** Un punto de comparación entre π(x) y la aproximación x/ln(x). */
struct PuntoComparacionPrimos {
    unsigned int x;               ///< Límite hasta el que se evalúa π(x).
    std::size_t cantidad_primos;  ///< Recuento exacto de primos menores o iguales que x.
    double aproximacion;          ///< Valor estimado x / ln(x).
};

/** Resumen del límite solicitado y serie usada para dibujar ambas curvas. */
struct ResultadoPrimos {
    unsigned int limite;                              ///< Último valor incluido en la comparación.
    std::size_t cantidad_primos;                      ///< Cantidad exacta hasta limite.
    double aproximacion;                              ///< Estimación limite / ln(limite).
    double diferencia;                                ///< Diferencia absoluta entre recuento y estimación.
    std::vector<PuntoComparacionPrimos> puntos_grafico; ///< Valores para trazar ambas curvas.
};

/**
 * Cuenta los primos hasta el límite y los compara con límite / ln(límite).
 * @param limite Extremo superior inclusivo; debe estar entre 2 y 10 000.
 * @return Datos del extremo y un punto por cada x del intervalo [2, limite].
 * @throws std::invalid_argument si el límite queda fuera del rango permitido.
 */
ResultadoPrimos CalcularPrimos(unsigned int limite);


#endif //PRIMOS_PRIME_H
