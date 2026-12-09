/**
 * @file StepsAnimation.h
 * @brief Datos y funciones para mostrar poco a poco los pasos explicativos.
 *
 * El número de versión permite detectar pasos nuevos y preparar de nuevo las
 * páginas, aunque la lista conserve el mismo tamaño.
 */
#ifndef PRIMOS_STEPS_ANIMATION_H
#define PRIMOS_STEPS_ANIMATION_H

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>
#include "../../algorithms/ExplanationStep.h"

#include "ftxui/component/component.hpp"

/**
 * Estado compartido de la animación de una explicación paso a paso.
 *
 * El algoritmo llena los pasos y la pantalla reinicia el índice visible antes
 * de iniciar una nueva ejecución. El componente comparte este estado con la
 * pantalla para que los controles puedan modificar velocidad y navegación.
 */
struct EstadoAnimacionPasos {
    std::vector<PasoExplicativo> pasos;  ///< Explicación completa, en orden de ejecución.
    std::size_t pasos_visibles = 0;      ///< Número de pasos que ya se pueden representar.
    std::size_t pagina_actual = 0;       ///< Página visible de la explicación.
    int velocidad = 50;                  ///< Velocidad de revelado, de 1 (lenta) a 100 (rápida).
    bool paginacion_automatica = true;   ///< Sigue la página más reciente mientras se anima.
    std::function<void()> al_terminar;   ///< Función que se ejecuta una vez al mostrar todos los pasos.
    std::size_t revision_pasos = 0;      ///< Número que cambia cuando se sustituye la lista de pasos.
};

/**
 * Limpia el contenido y reinicia el estado de navegación de la animación.
 * También elimina cualquier función de aviso pendiente y cambia el número de
 * versión para que se preparen de nuevo las páginas.
 * @param estado Estado de animación que se reiniciará.
 */
void ReiniciarAnimacionPasos(EstadoAnimacionPasos& estado);

/**
 * Crea el componente que revela los pasos de forma progresiva.
 * @param estado Estado compartido con la explicación, progreso y velocidad.
 * @return Componente FTXUI que muestra los pasos visibles.
 */
ftxui::Component AnimacionPasos(std::shared_ptr<EstadoAnimacionPasos> estado);

#endif
