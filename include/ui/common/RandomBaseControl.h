/**
 * @file RandomBaseControl.h
 * @brief Declara el control reutilizable para habilitar bases aleatorias.
 */
#ifndef PRIMOS_RANDOMBASECONTROL_H
#define PRIMOS_RANDOMBASECONTROL_H

#include "ftxui/component/component.hpp"

/**
 * Crea una casilla enlazada al modo de selección de base.
 * @param aleatoria Puntero no nulo al booleano que la casilla lee y actualiza;
 *        debe seguir vivo mientras exista el componente.
 * @return Componente FTXUI que modifica el estado enlazado.
 */
ftxui::Component ControlBaseAleatoria(bool* aleatoria);

#endif
