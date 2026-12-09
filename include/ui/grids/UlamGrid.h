/**
 * @file UlamGrid.h
 * @brief Estado visual y constructor de la cuadrícula navegable de Ulam.
 */
#ifndef PRIMOS_ULAMGRID_H
#define PRIMOS_ULAMGRID_H

#include "../../algorithms/Ulam.h"

#include <memory>
#include <vector>

#include "ftxui/component/component.hpp"

/** Datos precalculados y estado de navegación de la espiral mostrada. */
struct EstadoCuadriculaUlam {
    std::vector<PuntoUlam> puntos;        ///< Valores y coordenadas de la espiral.
    std::vector<int> punto_por_celda;     ///< Índice de cada celda en puntos; -1 para celdas vacías.
    std::vector<bool> es_primo;           ///< Clasificación de primalidad indexada por número.
    unsigned int lado = 1;                ///< Lado de la cuadrícula completa.
    unsigned int pagina = 0;               ///< Zona visible en el mosaico de páginas.
    bool mostrar_numeros = false;          ///< Alterna entre valores y resaltado de primos.
    bool calculado = false;                ///< Evita representar datos antes de generar la espiral.
};

/**
 * Crea la cuadrícula navegable que presenta los datos precalculados de Ulam.
 * @param estado Estado compartido con la pantalla, que prepara los datos primero.
 * @return Componente FTXUI que alterna entre los dos modos y recorre las zonas.
 */
ftxui::Component CuadriculaUlam(std::shared_ptr<EstadoCuadriculaUlam> estado);

#endif
