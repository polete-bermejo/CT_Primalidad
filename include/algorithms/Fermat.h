/**
 * @file Fermat.h
 * @brief Ejecuta una ronda del test de Fermat con base manual o aleatoria.
 */
#ifndef PRIMOS_FERMAT_H
#define PRIMOS_FERMAT_H

#include <vector>
#include "ExplanationStep.h"

/**
 * Ejecuta una ronda del test de Fermat, con base manual o aleatoria.
 *
 * @param n Número que se quiere comprobar; devuelve false si n es menor que 2.
 * @param base Base manual; en modo aleatorio recibe la base elegida.
 *        Para n=3 se fija a 2; para n=2 no se consulta.
 * @param pasos Recibe la explicación y se limpia antes de ejecutar.
 * @param aleatorio Indica si se debe elegir una base aleatoria coprima con n.
 * @return true para n=2 o 3; para n>3, true si la base es coprima con n y satisface
 *         a^(n-1) ≡ 1 (mod n). Superar la ronda no demuestra primalidad.
 * @throws std::invalid_argument si n supera 10 000 o la base manual sale del
 *         rango [2, n-1] para n>3; para n=3, la única base válida es 2.
 */
bool Fermat(unsigned int n, unsigned int& base, std::vector<PasoExplicativo>& pasos, bool aleatorio = true);

#endif //PRIMOS_FERMAT_H
