/**
 * @file FermatUI.h
 * @brief Declara la pantalla para evaluar una ronda del test de Fermat.
 */
#ifndef PRIMOS_FERMATUI_H
#define PRIMOS_FERMATUI_H

#include "ftxui/component/component.hpp"

/**
 * Construye la pantalla para ejecutar una ronda del test de Fermat.
 * @return Componente FTXUI con los campos y la explicación del cálculo.
 */
ftxui::Component CrearPantallaFermat();

#endif //PRIMOS_FERMATUI_H
