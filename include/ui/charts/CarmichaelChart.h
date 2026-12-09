/**
 * @file CarmichaelChart.h
 * @brief Interfaz del gráfico de avance de las bases de Carmichael.
 */
#ifndef PRIMOS_CARMICHAELCHART_H
#define PRIMOS_CARMICHAELCHART_H

#include "../../algorithms/Carmichael.h"

#include <memory>
#include "ftxui/component/component.hpp"

/**
 * Dibuja el avance de las bases que no comparten divisores con n salvo 1 y sus
 * resultados en la prueba de Fermat.
 * @param analisis Estado compartido que se actualiza durante el análisis.
 * @return Componente FTXUI que consulta el estado cada vez que se dibuja.
 */
ftxui::Component GraficoCarmichael(
    std::shared_ptr<AnalisisCarmichael> analisis
);

#endif
