/**
 * @file MillerRabinUI.h
 * @brief Declara la pantalla para ejecutar y explicar una ronda de Miller-Rabin.
 */
#ifndef PRIMOS_MILLERRABINUI_H
#define PRIMOS_MILLERRABINUI_H

#include "ftxui/component/component.hpp"

/**
 * Construye la pantalla para ejecutar una ronda del test de Miller-Rabin.
 * @return Componente FTXUI con los campos y los pasos de la ronda.
 */
ftxui::Component CrearPantallaMillerRabin();

#endif //PRIMOS_MILLERRABINUI_H
