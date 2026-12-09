/**
 * @file ResultView.cpp
 * @brief Presenta resultados con un color según su categoría y páginas adaptables.
 *
 * La vista paginada restablece su página cuando cambia el mensaje y reserva
 * espacio para las indicaciones de navegación.
 */
#include "../../../include/ui/common/ResultView.h"
#include "../../../include/ui/common/PageSelector.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/TextLayout.h"

#include <algorithm>
#include <vector>

#include "ftxui/component/component_base.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

namespace {
constexpr char titulo_resultado[] = "Resultado";
constexpr char indicador_pagina[] = " · Pág. ";
constexpr char boton_pagina_anterior[] = "◀ Re Pág";
constexpr char boton_pagina_siguiente[] = "Av Pág ▶";
constexpr char separador_paginacion[] = " · ";

/** Elige el color del resultado según su categoría. */
Color ColorResultado(TipoResultado tipo) {
    switch (tipo) {
        case TipoResultado::Informacion: return Color::GrayDark;
        case TipoResultado::Exito: return Color::Green;
        case TipoResultado::Error: return Color::Red;
    }
    return Color::GrayDark;
}

/**
 * Vista de resultado cuyo contenido se adapta al alto del terminal mediante páginas.
 * Consulta los datos de la pantalla cada vez que se dibuja, para mostrar sus cambios.
 */
class ComponenteResultadoPaginado : public ComponentBase {
public:
    /**
     * Consulta los datos que la pantalla puede cambiar mientras el programa funciona.
     * Ambos valores deben seguir disponibles mientras se use este componente.
     */
    ComponenteResultadoPaginado(const std::string* mensaje, const TipoResultado* tipo)
        : mensaje_(mensaje), tipo_(tipo) {
        selector_ = SelectorPaginasNumerico(
            [this] { return pagina_actual_; },
            [this] {
                ReiniciarSiCambio();
                return PaginasResultado(Terminal::Size()).size();
            },
            [this](std::size_t pagina) { pagina_actual_ = pagina; });
        Add(selector_);
    }

    /** Ajusta el texto al terminal y dibuja solo el tramo correspondiente a la página actual. */
    Element OnRender() override {
        // El mensaje puede cambiar durante una animación; cada resultado nuevo empieza desde la primera página.
        ReiniciarSiCambio();

        // Calcula el rango de líneas que cabe en esta página con el tamaño actual del terminal.
        const auto terminal = Terminal::Size();
        const auto& paginas = PaginasResultado(terminal);
        pagina_actual_ = std::min(pagina_actual_, paginas.size() - 1);
        const auto cantidad_paginas = paginas.size();

        // El indicador solo aparece si hay más de una página; los controles inactivos conservan el espacio.
        Elements contenido;
        std::string titulo = titulo_resultado;
        if (cantidad_paginas > 1) {
            titulo += std::string(indicador_pagina) + std::to_string(pagina_actual_ + 1) + "/" +
                std::to_string(cantidad_paginas);
        }
        contenido.push_back(text(titulo) | bold);
        if (cantidad_paginas > 1) {
            contenido.push_back(selector_->Render());
        }

        // El color depende de la categoría actual, aunque el texto y la página no hayan cambiado.
        for (const auto& linea : paginas[pagina_actual_]) {
            contenido.push_back(text(linea) | color(ColorResultado(*tipo_)));
        }
        return vbox(std::move(contenido));
    }

    /**
     * Consume PageUp/PageDown para mantener la navegación dentro del resultado.
     * @return true para ambos eventos de página, aunque ya se esté en un extremo.
     */
    bool OnEvent(Event event) override {
        if (event.is_mouse() || event == Event::ArrowRight || event == Event::ArrowLeft)
            return selector_->OnEvent(event);
        if (event != Event::PageDown && event != Event::PageUp) return false;
        ReiniciarSiCambio();
        const auto cantidad_paginas = PaginasResultado(Terminal::Size()).size();
        pagina_actual_ = std::min(pagina_actual_, cantidad_paginas - 1);
        if (event == Event::PageDown) {
            if (pagina_actual_ + 1 < cantidad_paginas) ++pagina_actual_;
            return true;
        }
        if (pagina_actual_ > 0) --pagina_actual_;
        return true;
    }

    /** Permite que la pantalla dirija aquí los eventos de paginación. */
    bool Focusable() const override { return true; }

private:
    /**
     * Reinicia la navegación solo cuando cambia el mensaje, no cuando cambia su color.
     * Así la página no salta al inicio por cambios de categoría con el mismo texto.
     */
    void ReiniciarSiCambio() {
        if (mensaje_anterior_ != *mensaje_) {
            pagina_actual_ = 0;
            mensaje_anterior_ = *mensaje_;
            ancho_terminal_cacheado_ = -1;
            alto_terminal_cacheado_ = -1;
        }
    }

    /**
     * Calcula cuántas páginas necesita el mensaje con las dimensiones actuales.
     * Usa las mismas reglas de ajuste y el mismo espacio disponible que al dibujar.
     */
    const PaginasTexto& PaginasResultado(Dimensions terminal) {
        if (ancho_terminal_cacheado_ != terminal.dimx ||
            alto_terminal_cacheado_ != terminal.dimy) {
            const auto lineas = AjustarTexto(
                *mensaje_, static_cast<std::size_t>(AnchoContenidoPantalla(terminal)));
            paginas_cacheadas_ = PaginarLineas(lineas, CapacidadPagina(terminal));
            ancho_terminal_cacheado_ = terminal.dimx;
            alto_terminal_cacheado_ = terminal.dimy;
        }
        return paginas_cacheadas_;
    }

    /** Reserva filas para el título y las indicaciones, con al menos una línea útil. */
    static std::size_t CapacidadPagina(Dimensions terminal) {
        return static_cast<std::size_t>(std::max(1, FilasResultadoEnLinea(terminal) - 2));
    }

    const std::string* mensaje_;
    const TipoResultado* tipo_;
    std::string mensaje_anterior_;
    std::size_t pagina_actual_ = 0;
    int ancho_terminal_cacheado_ = -1;
    int alto_terminal_cacheado_ = -1;
    PaginasTexto paginas_cacheadas_;
    Component selector_;
};
}

/**
 * Crea una vista que divide el mensaje en páginas según el espacio disponible.
 * @param mensaje Texto que se consulta cada vez que se dibuja; no se copia.
 * @param tipo Categoría que se consulta cada vez que se dibuja; no se copia.
 * @return Componente FTXUI enfocable para manejar PageUp/PageDown.
 */
Component VistaResultadoPaginado(const std::string* mensaje, const TipoResultado* tipo) {
    return Make<ComponenteResultadoPaginado>(mensaje, tipo);
}
