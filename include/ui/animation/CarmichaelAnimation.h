/**
 * @file CarmichaelAnimation.h
 * @brief Datos compartidos y controlador animado del análisis de Carmichael.
 *
 * El controlador hace los cálculos por partes y avisa a la pantalla después de
 * cada base y al terminar. No se encarga de dibujar la pantalla.
 */
#ifndef PRIMOS_CARMICHAELANIMATION_H
#define PRIMOS_CARMICHAELANIMATION_H

#include "../../algorithms/Carmichael.h"

#include <functional>
#include <memory>

#include "ftxui/component/component.hpp"

/**
 * Datos usados tanto por la pantalla como por la animación de Carmichael.
 *
 * La pantalla prepara los datos antes de iniciar la animación y recibe avisos
 * cuando se comprueba una base y cuando termina el análisis.
 */
struct EstadoAnimacionCarmichael {
    std::shared_ptr<AnalisisCarmichael> analisis;  ///< Análisis que la animación va avanzando.
    bool animando = false;                         ///< Indica si quedan bases por probar.
    std::function<void()> al_progresar;            ///< Función que se ejecuta después de comprobar cada base.
    std::function<void()> al_terminar;             ///< Función que se ejecuta al terminar el análisis.
};

/**
 * Crea el componente que prueba poco a poco las bases que no comparten divisores
 * con el número salvo 1.
 * @param estado Estado compartido que la pantalla configura y presenta.
 * @return Componente FTXUI que avanza el análisis poco a poco.
 */
ftxui::Component AnimacionCarmichael(std::shared_ptr<EstadoAnimacionCarmichael> estado);

#endif
