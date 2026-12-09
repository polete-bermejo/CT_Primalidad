/**
 * @file NumberTheory.h
 * @brief Operaciones matemáticas compartidas por las pruebas de primalidad.
 *
 * Incluye una comprobación de primalidad por divisiones y el cálculo de
 * potencias y sus restos, con una variante que guarda los pasos explicativos.
 */
#ifndef PRIMOS_NUMBERTHEORY_H
#define PRIMOS_NUMBERTHEORY_H

#include <vector>
#include "ExplanationStep.h"

/** Límite inclusivo de n para las pruebas de primalidad que lo aplican. */
inline constexpr unsigned int limite_pruebas_primalidad = 10'000;

/**
 * Indica si un número es primo mediante divisiones hasta su raíz cuadrada.
 * @param numero Valor que se comprobará; los menores que 2 no son primos.
 * @return true si numero es primo.
 */
bool EsPrimo(unsigned long numero);

/**
 * Calcula base elevada al exponente y devuelve el resto al dividir entre modulo.
 * También añade los pasos del cálculo al vector.
 * @param base Base de la potencia.
 * @param exponente Exponente no negativo.
 * @param modulo Divisor positivo usado para calcular el resto.
 * @param pasos Recibe la explicación; su contenido previo se conserva.
 * @return Resto entre 0 y modulo-1.
 * @throws std::invalid_argument si modulo es cero.
 */
unsigned int PotenciaModular(unsigned int base, unsigned int exponente, unsigned int modulo,
                             std::vector<PasoExplicativo>& pasos);

/**
 * Calcula base elevada al exponente y devuelve el resto al dividir entre modulo.
 * @param base Base de la potencia.
 * @param exponente Exponente no negativo.
 * @param modulo Divisor positivo usado para calcular el resto.
 * @return Resto entre 0 y modulo-1.
 * @throws std::invalid_argument si modulo es cero.
 */
unsigned int PotenciaModular(unsigned int base, unsigned int exponente, unsigned int modulo);

#endif // PRIMOS_NUMBERTHEORY_H
