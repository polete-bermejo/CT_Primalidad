/**
 * @file ExplanationView.h
 * @brief Interfaz de la vista teórica paginada de una pantalla.
 *
 * Recibe párrafos como contenido y delega su ajuste al tamaño del terminal a
 * la implementación de ExplanationView.cpp.
 */
#ifndef PRIMOS_EXPLANATIONVIEW_H
#define PRIMOS_EXPLANATIONVIEW_H

#include <string>
#include <vector>

#include "ftxui/component/component.hpp"

/** Título compartido por las explicaciones teóricas de las pantallas. */
inline constexpr char TituloExplicacionComun[] = "¿Cómo funciona?";

/**
 * Crea una vista paginada con la explicación teórica de un algoritmo.
 * El contenido se vuelve a ajustar cuando cambia el tamaño del terminal.
 * La navegación usa Av Pág/Re Pág cuando esta sección tiene el foco.
 * @param titulo Título que encabeza la explicación.
 * @param parrafos Párrafos mostrados en el orden recibido.
 * @return Componente FTXUI enfocable que permite recorrer las páginas.
 */
ftxui::Component VistaExplicacion(
    const std::string& titulo,
    const std::vector<std::string>& parrafos
);

#endif //PRIMOS_EXPLANATIONVIEW_H
