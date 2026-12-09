/**
 * @file MillerRabin.h
 * @brief Funciones para ejecutar y explicar una ronda de Miller-Rabin.
 *
 * El resultado expresa evidencia de composición o que la base supera esta
 * ronda; no afirma primalidad cuando una ronda se supera.
 */
#ifndef PRIMOS_MILLERRABIN_H
#define PRIMOS_MILLERRABIN_H
#include <vector>
#include "ExplanationStep.h"


/** Resultado de una ronda del test de Miller-Rabin. */
enum class ResultadoMillerRabin {
    Compuesto,     ///< La ronda encontró evidencia concluyente de que n es compuesto.
    SuperaRonda,   ///< La base no detectó que n sea compuesto; no demuestra primalidad.
};

/**
 * Ejecuta una ronda de Miller-Rabin y añade la explicación a pasos.
 * El vector se limpia antes de registrar la descomposición y los restos.
 * Para los impares mayores que 3, la base debe pertenecer a [2, n-2].
 * Para n>3, una base que comparte un divisor con n devuelve Compuesto; para
 * n=2 o 3 la base no se consulta.
 * @param n Número que se analiza; debe estar entre 2 y 10 000.
 * @param base Base utilizada en la ronda.
 * @param pasos Vector donde se guarda la explicación del cálculo.
 * @return `SuperaRonda` si pasa la ronda o `Compuesto` si demuestra que n es compuesto.
 * @throws std::invalid_argument si n está fuera del rango o, para un impar
 *         mayor que 3, la base está fuera de [2, n-2].
 */
ResultadoMillerRabin MillerRabin(
    unsigned int n,
    unsigned int base,
    std::vector<PasoExplicativo>& pasos
);

#endif //PRIMOS_MILLERRABIN_H
