/**
 * @file PageSelector.cpp
 * @brief Implementa el selector numérico común de páginas.
 */
#include "../../../include/ui/common/PageSelector.h"

#include "../../../include/ui/common/ScreenLayout.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "ftxui/component/component_base.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/screen/terminal.hpp"

namespace {
class ComponenteSelectorPaginas : public ftxui::ComponentBase {
public:
    ComponenteSelectorPaginas(
        std::function<std::size_t()> pagina_actual,
        std::function<std::size_t()> cantidad_paginas,
        std::function<void(std::size_t)> seleccionar_pagina)
        : pagina_actual_(std::move(pagina_actual)),
          cantidad_paginas_(std::move(cantidad_paginas)),
          seleccionar_pagina_(std::move(seleccionar_pagina)) {
        auto opciones = ftxui::MenuOption::HorizontalAnimated();
        opciones.on_change = [this] {
            const auto total = CantidadPaginas();
            const auto pagina = pagina_inicial_ + static_cast<std::size_t>(seleccion_);
            seleccionar_pagina_(std::min(pagina, total - 1));
        };
        menu_ = ftxui::Menu(&opciones_, &seleccion_, std::move(opciones));
        Add(menu_);
    }

    ftxui::Element OnRender() override {
        const auto total = CantidadPaginas();
        if (total <= 1) return ftxui::text("");

        const auto pagina = std::min(pagina_actual_(), total - 1);
        const auto digitos = std::to_string(total).size();
        const auto ancho_opcion = digitos + 1;
        const auto ancho = static_cast<std::size_t>(
            std::max(1, AnchoContenidoPantalla(ftxui::Terminal::Size())));
        const auto visibles = std::min(total,
            std::max<std::size_t>(1, (ancho + 1) / ancho_opcion));
        const auto antes = visibles / 2;
        pagina_inicial_ = std::min(
            pagina > antes ? pagina - antes : 0,
            total - visibles);

        opciones_.clear();
        opciones_.reserve(visibles);
        for (std::size_t indice = pagina_inicial_;
             indice < pagina_inicial_ + visibles; ++indice) {
            opciones_.push_back(std::to_string(indice + 1));
        }
        seleccion_ = static_cast<int>(pagina - pagina_inicial_);
        return menu_->Render();
    }

    bool OnEvent(ftxui::Event evento) override {
        const auto total = CantidadPaginas();
        if (evento == ftxui::Event::PageDown || evento == ftxui::Event::PageUp) {
            if (total > 1) CambiarPagina(evento == ftxui::Event::PageDown ? 1 : -1, total);
            return true;
        }
        if (evento == ftxui::Event::ArrowRight || evento == ftxui::Event::ArrowLeft) {
            if (total <= 1) return false;
            CambiarPagina(evento == ftxui::Event::ArrowRight ? 1 : -1, total);
            return true;
        }
        return total > 1 && evento.is_mouse() && menu_->OnEvent(evento);
    }

    bool Focusable() const override { return cantidad_paginas_() > 1; }

private:
    std::size_t CantidadPaginas() const {
        return std::max<std::size_t>(1, cantidad_paginas_());
    }

    void CambiarPagina(int delta, std::size_t total) {
        const auto actual = std::min(pagina_actual_(), total - 1);
        if (delta > 0 && actual + 1 < total) {
            seleccionar_pagina_(actual + 1);
        } else if (delta < 0 && actual > 0) {
            seleccionar_pagina_(actual - 1);
        }
    }

    std::function<std::size_t()> pagina_actual_;
    std::function<std::size_t()> cantidad_paginas_;
    std::function<void(std::size_t)> seleccionar_pagina_;
    std::vector<std::string> opciones_;
    int seleccion_ = 0;
    std::size_t pagina_inicial_ = 0;
    ftxui::Component menu_;
};
}

ftxui::Component SelectorPaginasNumerico(
    std::function<std::size_t()> pagina_actual,
    std::function<std::size_t()> cantidad_paginas,
    std::function<void(std::size_t)> seleccionar_pagina) {
    return ftxui::Make<ComponenteSelectorPaginas>(
        std::move(pagina_actual),
        std::move(cantidad_paginas),
        std::move(seleccionar_pagina));
}
