/**
 * @file ExplanationStep.h
 * @brief Datos que estructuran la explicación paso a paso de un algoritmo.
 *
 * La categoría permite a la interfaz presentar cada paso con el formato
 * adecuado, sin analizar el texto de la explicación.
 */
#ifndef PRIMOS_EXPLANATION_STEP_H
#define PRIMOS_EXPLANATION_STEP_H

#include <string>

/** Categoría de cada línea explicativa producida por un algoritmo. */
enum class TipoPaso {
    Texto,       ///< Explicación narrativa.
    Encabezado,  ///< Título de una sección o cálculo.
    Iteracion,   ///< Inicio de una iteración del algoritmo.
    Calculo      ///< Operación numérica que se destaca en la vista.
};

/** Texto de un paso y su categoría de presentación. */
struct PasoExplicativo {
    std::string texto;               ///< Contenido que se mostrará.
    TipoPaso tipo = TipoPaso::Texto; ///< Categoría del contenido.
};

#endif
