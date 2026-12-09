/**
 * @file InputSection.h
 * @brief Constructor de secciones de entrada con orden de foco compartido.
 *
 * Agrupa campos, acción principal y acción auxiliar sin que cada pantalla
 * tenga que repetir su composición y navegación por teclado.
 */
#ifndef PRIMOS_INPUTSECTION_H
#define PRIMOS_INPUTSECTION_H

#include <string>
#include <vector>

#include "ftxui/component/component.hpp"

/** Etiquetas y mensajes comunes de las pantallas con entrada numérica. */
inline constexpr char TextoBotonCalcular[] = "Calcular";
inline constexpr char TituloDatosEntrada[] = "Datos de entrada";
inline constexpr char EtiquetaLimiteEntrada[] = "Límite";
inline constexpr char EtiquetaNumeroEntrada[] = "Número";
inline constexpr char MensajeInicialLimite[] = "Introduce un límite y pulsa Calcular.";
inline constexpr char MensajeNumeroMinimo[] = "Introduce un número entero mayor o igual que 2.";

/**
 * Construye una sección de entrada con sus campos y acciones.
 * El orden de navegación por teclado coincide con el orden de los campos,
 * seguido del botón principal y, si existe, la acción auxiliar. En terminales
 * bajos las acciones se muestran antes que los campos para mantenerlas visibles.
 * @param titulo Título mostrado sobre los campos.
 * @param campos Componentes de entrada en orden de navegación.
 * @param boton Acción principal de la sección.
 * @param accion_auxiliar Acción opcional mostrada junto al botón principal.
 * @return Componente FTXUI con disposición vertical y orden de foco definido.
 */
ftxui::Component SeccionEntrada(
    const std::string& titulo,
    const std::vector<ftxui::Component>& campos,
    ftxui::Component boton,
    ftxui::Component accion_auxiliar = nullptr
);

#endif //PRIMOS_INPUTSECTION_H
