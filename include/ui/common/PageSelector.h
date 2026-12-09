/**
 * @file PageSelector.h
 * @brief Selector numérico compartido para las vistas divididas en páginas.
 */
#ifndef PRIMOS_PAGESELECTOR_H
#define PRIMOS_PAGESELECTOR_H

#include <cstddef>
#include <functional>

#include "ftxui/component/component.hpp"

/**
 * Crea un menú numérico que muestra las páginas que caben en el terminal.
 * Admite selección con ratón, flechas y PageUp/PageDown.
 * @param pagina_actual Consulta la página actual, empezando en cero.
 * @param cantidad_paginas Consulta cuántas páginas existen.
 * @param seleccionar_pagina Actualiza la página seleccionada, empezando en cero.
 * @return Componente FTXUI que muestra y controla el menú de páginas.
 */
ftxui::Component SelectorPaginasNumerico(
    std::function<std::size_t()> pagina_actual,
    std::function<std::size_t()> cantidad_paginas,
    std::function<void(std::size_t)> seleccionar_pagina);

#endif // PRIMOS_PAGESELECTOR_H
