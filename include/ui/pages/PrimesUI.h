/**
 * @file PrimesUI.h
 * @brief Declara la pantalla que compara π(x) con la aproximación x/ln(x).
 */
#ifndef PRIMOS_PRIMESUI_H
#define PRIMOS_PRIMESUI_H

#include "ftxui/component/component.hpp"

/**
 * Construye la pantalla que compara la cantidad de primos con N / ln(N).
 * @return Componente FTXUI con el límite y el desarrollo del cálculo.
 */
ftxui::Component CrearPantallaProporcionPrimos();

#endif //PRIMOS_PRIMESUI_H
