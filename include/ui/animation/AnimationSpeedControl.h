/**
 * @file AnimationSpeedControl.h
 * @brief Control FTXUI compartido para ajustar la velocidad de las animaciones.
 */
#ifndef PRIMOS_ANIMATIONSPEEDCONTROL_H
#define PRIMOS_ANIMATIONSPEEDCONTROL_H

#include "../common/ScreenLayout.h"

#include <string>
#include <utility>

#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"

/**
 * Crea el deslizador común de velocidad y adapta su etiqueta al tamaño del terminal.
 * @param velocidad Puntero no nulo al valor entre 1 y 100; debe vivir mientras exista el componente.
 * @return Componente FTXUI enlazado al valor de velocidad.
 */
inline ftxui::Component ControlVelocidadAnimacion(int* velocidad) {
    auto slider = ftxui::Slider("Vel.", velocidad, 1, 100, 1);
    auto controles = ftxui::Container::Vertical({slider});
    return ftxui::Renderer(controles, [slider, velocidad] {
        const auto terminal = ftxui::Terminal::Size();
        const bool compacto = PantallaReducida(terminal);
        ftxui::Elements contenido;
        if (!compacto) {
            auto etiqueta = ftxui::text(
                std::string("Velocidad: ") + std::to_string(*velocidad) +
                " (1 lenta, 100 rápida)");
            if (slider->Focused()) {
                etiqueta = etiqueta | ftxui::bold;
            } else {
                etiqueta = etiqueta | ftxui::color(ftxui::Color::GrayLight);
            }
            contenido.push_back(std::move(etiqueta));
        }
        auto render_slider = slider->Render();
        if (slider->Focused()) {
            render_slider = render_slider | ftxui::bold;
        }
        contenido.push_back(std::move(render_slider));
        if (!compacto) contenido.push_back(ftxui::separator());
        return ftxui::vbox(std::move(contenido));
    });
}

#endif
