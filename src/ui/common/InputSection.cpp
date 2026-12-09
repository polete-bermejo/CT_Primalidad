/**
 * @file InputSection.cpp
 * @brief Renderiza campos y acciones conservando un recorrido de foco uniforme.
 *
 * En terminales bajos adelanta las acciones para que sigan accesibles sin
 * ocupar el espacio de título reservado en pantallas normales.
 */
#include "../../../include/ui/common/InputSection.h"

#include <utility>

#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

/**
 * Agrupa campos y acciones con un orden de navegación coherente.
 *
 * El contenedor establece el orden del foco; el render adapta el orden visual
 * cuando la altura es reducida para mantener las acciones a la vista.
 *
 * @param titulo Encabezado de la sección, oculto en modo compacto.
 * @param campos Entradas que se mostrarán, en el orden recibido.
 * @param boton Acción principal.
 * @param accion_auxiliar Acción adicional opcional.
 * @return Componente FTXUI que conserva navegación vertical entre controles.
 */
Component SeccionEntrada(
    const std::string& titulo,
    const std::vector<Component>& campos,
    Component boton,
    Component accion_auxiliar
) {
    // El orden del contenedor define el recorrido del foco con el teclado.
    auto controles = campos;
    controles.push_back(boton);
    if (accion_auxiliar) controles.push_back(accion_auxiliar);
    auto contenedor = Container::Vertical(controles);

    return Renderer(contenedor, [titulo, campos, boton, accion_auxiliar] {
        const auto terminal = Terminal::Size();
        Elements elementos;
        const bool compacto = terminal.dimy < 12;
        if (!compacto) {
            elementos.push_back(text(titulo) | bold);
            elementos.push_back(separator());
        }

        Elements acciones;
        acciones.push_back(boton->Render());
        if (accion_auxiliar) acciones.push_back(accion_auxiliar->Render());

        if (compacto) elementos.push_back(vbox(std::move(acciones)));
        for (const auto& campo : campos) elementos.push_back(campo->Render());
        if (!compacto) elementos.push_back(vbox(std::move(acciones)));
        return vbox(std::move(elementos));
    });
}
