/**
 * @file EratosthenesGrid.h
 * @brief Funciones de la cuadrícula paginada usada por la criba animada.
 */
#ifndef PRIMOS_ERATOSTHENESGRID_H
#define PRIMOS_ERATOSTHENESGRID_H

#include "../animation/EratosthenesAnimation.h"

#include "ftxui/component/component.hpp"

#include <memory>

/**
 * Crea la cuadrícula que muestra los candidatos y su estado durante la criba.
 * @param estado Estado compartido con el algoritmo animado.
 * @return Componente navegable que presenta los números por páginas.
 */
ftxui::Component CuadriculaEratostenes(
    std::shared_ptr<EstadoAnimacionEratostenes> estado);

/**
 * Calcula la página que contiene un número dentro de la cuadrícula actual.
 * @param estado Estado y dimensiones de página actuales.
 * @param numero Número cuya página se busca; el cero se asigna a la primera.
 * @param tamano_pagina Capacidad de la página calculada para el terminal actual.
 * @return Índice de página, limitado a las páginas del rango mostrado.
 */
unsigned int PaginaCribaParaNumero(
    const EstadoAnimacionEratostenes& estado,
    unsigned int numero,
    unsigned int tamano_pagina);

/**
 * Calcula la capacidad de página para el tamaño actual del terminal.
 * @param estado Estado que determina las columnas y el modo de visualización.
 * @return Cantidad de números que caben en una página.
 */
unsigned int TamanoPaginaCriba(const EstadoAnimacionEratostenes& estado);

#endif
