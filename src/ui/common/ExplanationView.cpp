/**
 * @file ExplanationView.cpp
 * @brief Ajusta y pagina el fundamento teórico según las dimensiones actuales.
 *
 * La página se recalcula al redimensionar el terminal y se navega con
 * PageUp/PageDown cuando la sección de teoría tiene el foco.
 */
#include "../../../include/ui/common/ExplanationView.h"
#include "../../../include/ui/common/PageSelector.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/TextLayout.h"

#include <algorithm>
#include <utility>

#include "ftxui/component/component_base.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

namespace {
constexpr char texto_info[] = "Info";
constexpr char indicador_pagina_corto[] = "p ";
constexpr char indicador_pagina[] = "Pág. ";
constexpr char indicacion_paginacion[] = " · Re Pág/Av Pág";

/** Permite consultar la explicación distribuida por páginas. */
class ComponenteExplicacion : public ComponentBase {
public:
    ComponenteExplicacion(std::string titulo, std::vector<std::string> parrafos)
        : titulo_(std::move(titulo)), parrafos_(std::move(parrafos)) {
        selector_ = SelectorPaginasNumerico(
            [this] { return pagina_actual_; },
            [this] { return PaginasActuales(Terminal::Size()).size(); },
            [this](std::size_t pagina) { pagina_actual_ = pagina; });
        Add(selector_);
    }

    /** Dibuja el contenido actual y muestra controles de página solo si hacen falta. */
    Element OnRender() override {
        const auto terminal = Terminal::Size();
        const auto& paginas = PaginasActuales(terminal);
        pagina_actual_ = std::min(pagina_actual_, paginas.size() - 1);
        Elements lineas;
        for (const auto& linea : paginas[pagina_actual_]) lineas.push_back(text(linea));
        const bool estrecha = terminal.dimx < 40;
        Elements contenido;
        if (estrecha) {
            contenido.push_back(text(texto_info) | bold);
        } else {
            contenido.push_back(text(titulo_) | bold);
            contenido.push_back(separator());
        }
        if (paginas.size() > 1) {
            contenido.push_back(hbox({
                selector_->Render(),
                text(estrecha
                ? std::string(indicador_pagina_corto) + std::to_string(pagina_actual_ + 1) +
                    "/" + std::to_string(paginas.size())
                : std::string(indicador_pagina) + std::to_string(pagina_actual_ + 1) + "/" +
                    std::to_string(paginas.size()) + indicacion_paginacion)
            }));
        }
        contenido.push_back(vbox(std::move(lineas)) | flex);
        return vbox(std::move(contenido));
    }

    /**
     * Cambia de página con Av Pág/Re Pág cuando el componente tiene el foco.
     * @return true si el evento cambió la página; false si no se pudo consumir.
     */
    bool OnEvent(Event event) override {
        if (event.is_mouse() || event == Event::ArrowRight || event == Event::ArrowLeft)
            return selector_->OnEvent(event);
        if (event != Event::PageDown && event != Event::PageUp) return false;
        const auto cantidad_paginas = PaginasActuales(Terminal::Size()).size();
        pagina_actual_ = std::min(pagina_actual_, cantidad_paginas - 1);
        // El layout padre reenvía PageUp/PageDown a esta vista solo cuando la sección de teoría está activa.
        if (event == Event::PageDown && pagina_actual_ + 1 < cantidad_paginas) { ++pagina_actual_; return true; }
        if (event == Event::PageUp && pagina_actual_ > 0) { --pagina_actual_; return true; }
        return false;
    }

    /** Hace que el contenedor padre pueda dirigir aquí la navegación por teclado. */
    bool Focusable() const override { return true; }

private:
    /**
     * Recalcula y almacena las páginas solo si cambia el tamaño del terminal.
     * Mantiene la página actual y la ajusta si la redimensión reduce el total.
     */
    const PaginasTexto& PaginasActuales(Dimensions tamano_terminal) {
        if (tamano_terminal.dimx != ancho_cacheado_ || tamano_terminal.dimy != alto_cacheado_) {
            const int chrome_global = FilasChromeComun(tamano_terminal) -
                FilasResultadoEnLinea(tamano_terminal);
            const int cabecera = tamano_terminal.dimx < 40 ? 1 : 2;
            const int ancho_contenido = AnchoContenidoPantalla(tamano_terminal);
            const int alto_contenido = std::max(1, tamano_terminal.dimy - chrome_global - cabecera - 1);
            // Una redimensión cambia el ancho de línea y el espacio útil por página.
            const auto lineas = AjustarParrafos(parrafos_, ancho_contenido);
            paginas_cacheadas_ = PaginarLineas(lineas, alto_contenido);
            ancho_cacheado_ = tamano_terminal.dimx;
            alto_cacheado_ = tamano_terminal.dimy;
        }
        return paginas_cacheadas_;
    }
    std::string titulo_;
    std::vector<std::string> parrafos_;
    std::size_t pagina_actual_ = 0;
    int ancho_cacheado_ = -1;
    int alto_cacheado_ = -1;
    PaginasTexto paginas_cacheadas_;
    Component selector_;
};
}

/** Crea una vista paginada de la explicación teórica. */
Component VistaExplicacion(const std::string& titulo, const std::vector<std::string>& parrafos) {
    return Make<ComponenteExplicacion>(titulo, parrafos);
}
