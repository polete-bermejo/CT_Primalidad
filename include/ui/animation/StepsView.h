/**
 * @file StepsView.h
 * @brief Guarda y muestra en páginas los pasos explicativos.
 *
 * Reutiliza las páginas ya preparadas mientras no cambien los pasos, su número
 * de versión o el tamaño del terminal.
 */
#ifndef PRIMOS_STEPSVIEW_H
#define PRIMOS_STEPSVIEW_H

#include <cstddef>
#include <memory>
#include <span>

#include "../../algorithms/ExplanationStep.h"
#include "ftxui/dom/elements.hpp"

/**
 * Reutiliza las páginas mientras no cambien los pasos, su número de versión o
 * el tamaño del terminal.
 *
 * El código que prepara las páginas queda oculto; las demás partes solo
 * necesitan llamar a las funciones de esta clase.
 */
class CacheVistaPasos {
public:
    CacheVistaPasos();
    ~CacheVistaPasos();
    CacheVistaPasos(const CacheVistaPasos&) = delete;
    CacheVistaPasos& operator=(const CacheVistaPasos&) = delete;

    /**
     * Dibuja una página de pasos y corrige pagina_actual si esa página ya no existe.
     * @param pasos Pasos visibles de la ejecución actual.
     * @param pagina_actual Índice de página que se representa y puede corregirse.
     * @param revision Número que cambia al sustituir los pasos, aunque la lista
     *        nueva tenga el mismo tamaño.
     * @return Elemento FTXUI de la página actual o el mensaje para una lista vacía.
     */
    ftxui::Element Render(
        std::span<const PasoExplicativo> pasos,
        std::size_t& pagina_actual,
        std::size_t revision,
        ftxui::Element selector
    );

    /**
     * Devuelve cuántas páginas ocupa el conjunto visible para el terminal actual.
     * @param pasos Pasos visibles de la ejecución actual.
     * @param revision Revisión del conjunto de pasos.
     * @return Cantidad de páginas; es 1 cuando no hay pasos.
     */
    std::size_t CantidadPaginas(std::span<const PasoExplicativo> pasos, std::size_t revision);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

#endif // PRIMOS_STEPSVIEW_H
