/**
 * @file CarmichaelUI.h
 * @brief Declara la pantalla que analiza bases sin divisores comunes salvo 1 para detectar Carmichael.
 */
#ifndef PRIMOS_CARMICHAELUI_H
#define PRIMOS_CARMICHAELUI_H

#include "ftxui/component/component.hpp"

/**
 * Construye la pantalla para probar las bases que no comparten divisores con
 * el número salvo 1 y comprobar si todas dejan resto 1 en el test de Fermat.
 * @return Componente FTXUI con la entrada, el análisis progresivo y el gráfico.
 */
ftxui::Component CrearPantallaCarmichael();

#endif
