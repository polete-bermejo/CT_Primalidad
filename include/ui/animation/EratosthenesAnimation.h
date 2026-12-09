/**
 * @file EratosthenesAnimation.h
 * @brief Estado de la criba animada y constructor de su componente FTXUI.
 *
 * El estado reúne el modelo progresivo, la información del último paso y las
 * opciones necesarias para que la cuadrícula acompañe la animación.
 */
#ifndef PRIMOS_ERATOSTHENESANIMATION_H
#define PRIMOS_ERATOSTHENESANIMATION_H

#include "../../algorithms/Eratosthenes.h"

#include <memory>
#include <functional>
#include <string>
#include <vector>
#include "ftxui/component/component.hpp"

/**
 * Estado compartido del cálculo animado y su presentación.
 *
 * La pantalla inicializa el progreso antes de activar la animación. El
 * controlador marca un múltiplo por paso y la cuadrícula muestra el avance.
 */
struct EstadoAnimacionEratostenes {
    ProgresoCribaEratostenes progreso;                       ///< Avance del algoritmo independiente de la vista.
    std::string paso_actual;                                ///< Explicación del múltiplo que acaba de marcarse.
    unsigned int ultimo_primo = 0;                           ///< Primo activo en el último paso.
    unsigned int ultimo_multiplo = 0;                        ///< Múltiplo tachado en el último paso.
    unsigned int numero_paso = 0;                             ///< Número de operaciones realizadas.
    unsigned int pagina_actual = 0;                           ///< Página visible de la cuadrícula.
    int velocidad = 50;                                      ///< Velocidad elegida por el usuario, entre 1 y 100.
    bool paginacion_automatica = true;                       ///< Avanza de página mientras se anima.
    bool calculado = false;                                  ///< Indica que el vector de compuestos está inicializado.
    bool animando = false;                                   ///< Indica que quedan múltiplos por marcar.
    std::function<void(unsigned int)> al_cambiar_primo;       ///< Se ejecuta al empezar a marcar otro primo.
    std::function<void(const std::vector<int>&)> al_terminar; ///< Recibe los primos finales al completar la criba.
};

/**
 * Crea el componente que coordina la cuadrícula y el avance animado de la criba.
 * @param estado Estado compartido, inicializado por la pantalla antes de animar.
 * @return Componente FTXUI con la cuadrícula y el controlador de animación.
 */
ftxui::Component AnimacionEratostenes(std::shared_ptr<EstadoAnimacionEratostenes> estado);

#endif
