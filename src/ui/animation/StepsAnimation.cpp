/**
 * @file StepsAnimation.cpp
 * @brief Revela pasos explicativos por tiempo y crea los controles de velocidad.
 *
 * La navegación manual desactiva el seguimiento automático de la última
 * página; al cambiar el vector se reinicia y se invalida la vista almacenada.
 */
#include "../../../include/ui/animation/StepsAnimation.h"
#include "../../../include/ui/animation/StepsView.h"
#include "../../../include/ui/animation/AnimationSpeed.h"
#include "../../../include/ui/animation/AnimationSpeedControl.h"
#include "../../../include/ui/common/PageSelector.h"

#include <algorithm>
#include <utility>

#include "ftxui/component/animation.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/dom/elements.hpp"

void ReiniciarAnimacionPasos(EstadoAnimacionPasos& estado) {
    ++estado.revision_pasos;
    estado.al_terminar = {};
    estado.pasos.clear();
    estado.pasos_visibles = 0;
    estado.pagina_actual = 0;
    estado.paginacion_automatica = true;
}

namespace {
/** Revela y pagina la parte disponible de la explicación paso a paso. */
class PasosAnimados : public ftxui::ComponentBase {
public:
    explicit PasosAnimados(std::shared_ptr<EstadoAnimacionPasos> estado)
        : estado_(std::move(estado)) {
        selector_ = SelectorPaginasNumerico(
            [this] { return estado_->pagina_actual; },
            [this] { return CantidadPaginasActuales(); },
            [this](std::size_t pagina) {
                estado_->pagina_actual = pagina;
                estado_->paginacion_automatica = false;
            });
        Add(selector_);
    }

    /** Representa únicamente la parte de la explicación ya revelada. */
    ftxui::Element OnRender() override {
        const auto cantidad = std::min(estado_->pasos_visibles, estado_->pasos.size());
        const auto paginas = cache_.CantidadPaginas(
            std::span<const PasoExplicativo>(estado_->pasos).first(cantidad),
            estado_->revision_pasos);
        return cache_.Render(
            std::span<const PasoExplicativo>(estado_->pasos).first(cantidad),
            estado_->pagina_actual,
            estado_->revision_pasos,
            paginas > 1 ? selector_->Render() : ftxui::text(""));
    }

    /**
     * Navega entre páginas y desactiva el seguimiento automático al intervenir.
     * @return true si cambia o alcanza el selector de página.
     */
    bool OnEvent(ftxui::Event event) override {
        if (event.is_mouse() && selector_->OnEvent(event)) {
            estado_->paginacion_automatica = false;
            return true;
        }
        if (event != ftxui::Event::PageDown && event != ftxui::Event::PageUp &&
            event != ftxui::Event::ArrowRight && event != ftxui::Event::ArrowLeft) {
            return false;
        }

        const auto cantidad = std::min(estado_->pasos_visibles, estado_->pasos.size());
        const auto paginas = cache_.CantidadPaginas(
            std::span<const PasoExplicativo>(estado_->pasos).first(cantidad),
            estado_->revision_pasos);
        const bool flecha = event == ftxui::Event::ArrowRight ||
            event == ftxui::Event::ArrowLeft;
        if (flecha && paginas <= 1) return false;
        estado_->pagina_actual = std::min(estado_->pagina_actual, paginas - 1);
        if ((event == ftxui::Event::PageDown || event == ftxui::Event::ArrowRight) &&
            estado_->pagina_actual + 1 < paginas) {
            ++estado_->pagina_actual;
        } else if ((event == ftxui::Event::PageUp || event == ftxui::Event::ArrowLeft) &&
                   estado_->pagina_actual > 0) {
            --estado_->pagina_actual;
        }
        estado_->paginacion_automatica = false;
        return true;
    }

    /**
     * Revela pasos según el intervalo y la velocidad configurados.
     * Conserva el tiempo sobrante entre actualizaciones y avisa al terminar.
     */
    void OnAnimation(ftxui::animation::Params& params) override {
        if (estado_->pasos_visibles >= estado_->pasos.size()) {
            NotificarFin();
            return;
        }
        const auto ajustes = CalcularVelocidadAnimacion(estado_->velocidad);
        // Se conserva el tiempo sobrante para que las actualizaciones lentas no cambien la velocidad.
        tiempo_transcurrido_ += params.duration();
        while (tiempo_transcurrido_ >= ajustes.intervalo &&
               estado_->pasos_visibles < estado_->pasos.size()) {
            const auto nuevos_pasos = std::min<std::size_t>(
                ajustes.elementos_por_actualizacion,
                estado_->pasos.size() - estado_->pasos_visibles);
            estado_->pasos_visibles += nuevos_pasos;
            tiempo_transcurrido_ -= ajustes.intervalo;
        }
        if (estado_->paginacion_automatica) {
            const auto cantidad = std::min(estado_->pasos_visibles, estado_->pasos.size());
            const auto paginas = cache_.CantidadPaginas(
                std::span<const PasoExplicativo>(estado_->pasos).first(cantidad),
                estado_->revision_pasos);
            estado_->pagina_actual = paginas - 1;
        }
        if (estado_->pasos_visibles < estado_->pasos.size()) {
            ftxui::animation::RequestAnimationFrame();
        } else {
            NotificarFin();
        }
    }

    /** Solo solicita el foco cuando hay pasos y la navegación por páginas es útil. */
    bool Focusable() const override { return !estado_->pasos.empty(); }

private:
    std::size_t CantidadPaginasActuales() {
        const auto cantidad = std::min(estado_->pasos_visibles, estado_->pasos.size());
        return cache_.CantidadPaginas(
            std::span<const PasoExplicativo>(estado_->pasos).first(cantidad),
            estado_->revision_pasos);
    }

    /** Retira la función de aviso antes de ejecutarla para evitar repetirla. */
    void NotificarFin() {
        auto al_terminar = std::move(estado_->al_terminar);
        if (al_terminar) al_terminar();
    }

    std::shared_ptr<EstadoAnimacionPasos> estado_;
    CacheVistaPasos cache_;
    ftxui::Component selector_;
    ftxui::animation::Duration tiempo_transcurrido_{};
};
}

/**
 * Construye la vista animada y su control de velocidad.
 * @param estado Estado compartido que la pantalla debe mantener vivo.
 * @return Contenedor FTXUI con el control de velocidad y la explicación animada.
 */
ftxui::Component AnimacionPasos(std::shared_ptr<EstadoAnimacionPasos> estado) {
    auto pasos = ftxui::Make<PasosAnimados>(estado);
    auto velocidad = ControlVelocidadAnimacion(&estado->velocidad);
    return ftxui::Container::Vertical({velocidad, pasos});
}
