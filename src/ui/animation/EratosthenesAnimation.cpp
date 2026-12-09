/**
 * @file EratosthenesAnimation.cpp
 * @brief Controla el ritmo de la criba y comunica cada múltiplo a la cuadrícula.
 *
 * Convierte cada paso matemático en un mensaje visible, actualiza la página
 * cuando corresponde y obtiene la lista final al terminar.
 */
#include "../../../include/ui/animation/EratosthenesAnimation.h"
#include "../../../include/ui/animation/AnimationSpeed.h"
#include "../../../include/ui/grids/EratosthenesGrid.h"

#include <string>
#include <utility>

#include "ftxui/component/animation.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/dom/elements.hpp"

namespace {
constexpr char texto_nuevo_primo[] = "Nuevo primo ";
constexpr char texto_primo[] = "Primo ";
constexpr char texto_cuadrado[] = ": p² = ";
constexpr char texto_tachamos[] = "; tachamos ";
constexpr char texto_tachamos_primo[] = ": tachamos ";
constexpr char texto_multiplicacion[] = " × ";
constexpr char texto_igual[] = " = ";

class ControladorAnimacionEratostenes : public ftxui::ComponentBase {
public:
    explicit ControladorAnimacionEratostenes(
        std::shared_ptr<EstadoAnimacionEratostenes> estado)
        : estado_(std::move(estado)) {}

    /** No tiene contenido visual propio; la cuadrícula representa el progreso. */
    ftxui::Element OnRender() override { return ftxui::emptyElement(); }

    /**
     * Avanza los múltiplos conforme al intervalo actual y actualiza la explicación.
     * El tiempo sobrante se conserva para mantener estable el ritmo entre actualizaciones.
     */
    void OnAnimation(ftxui::animation::Params& params) override {
        if (!estado_->animando) return;
        tiempo_transcurrido_ += params.duration();
        const auto ajustes = CalcularVelocidadAnimacion(estado_->velocidad);
        unsigned int tamano_pagina = 0;
        bool hubo_multiplo = false;
        bool ultimo_cambio_primo = false;

        while (tiempo_transcurrido_ >= ajustes.intervalo && estado_->animando) {
            tiempo_transcurrido_ -= ajustes.intervalo;
            for (unsigned int indice = 0;
                 indice < ajustes.elementos_por_actualizacion && estado_->animando; ++indice) {
                const auto paso = AvanzarCribaEratostenes(estado_->progreso);
                if (paso.terminada) {
                    Completar();
                    break;
                }

                ++estado_->numero_paso;
                estado_->ultimo_primo = paso.primo;
                estado_->ultimo_multiplo = paso.multiplo;
                hubo_multiplo = true;
                ultimo_cambio_primo = paso.cambio_primo;
                if (paso.cambio_primo && estado_->al_cambiar_primo)
                    estado_->al_cambiar_primo(paso.primo);
                if (estado_->paginacion_automatica) {
                    if (tamano_pagina == 0) tamano_pagina = TamanoPaginaCriba(*estado_);
                    const unsigned int pagina_marcada =
                        PaginaCribaParaNumero(*estado_, paso.multiplo, tamano_pagina);
                    if (pagina_marcada != estado_->pagina_actual) {
                        estado_->pagina_actual = pagina_marcada;
                    }
                }
            }
        }
        if (hubo_multiplo) {
            const unsigned int primo = estado_->ultimo_primo;
            const unsigned int multiplo = estado_->ultimo_multiplo;
            const unsigned int factor = multiplo / primo;
            if (ultimo_cambio_primo) {
                estado_->paso_actual =
                    std::string(texto_nuevo_primo) + std::to_string(primo) +
                    texto_cuadrado + std::to_string(primo * primo) +
                    texto_tachamos + std::to_string(primo) + texto_multiplicacion +
                    std::to_string(factor) + texto_igual + std::to_string(multiplo) + ".";
            } else {
                estado_->paso_actual =
                    std::string(texto_primo) + std::to_string(primo) +
                    texto_tachamos_primo + std::to_string(primo) +
                    texto_multiplicacion + std::to_string(factor) +
                    texto_igual + std::to_string(multiplo) + ".";
            }
        }
        if (estado_->animando) ftxui::animation::RequestAnimationFrame();
    }

    /** El controlador solo actualiza estado; los eventos de usuario pertenecen a la cuadrícula. */
    bool Focusable() const override { return false; }

private:
    /** Marca el proceso como terminado y entrega a la pantalla los primos resultantes. */
    void Completar() {
        estado_->animando = false;
        const auto primos = ObtenerPrimosCriba(estado_->progreso);
        if (estado_->al_terminar) estado_->al_terminar(primos);
    }

    std::shared_ptr<EstadoAnimacionEratostenes> estado_;
    ftxui::animation::Duration tiempo_transcurrido_{};
};
}

ftxui::Component AnimacionEratostenes(
    std::shared_ptr<EstadoAnimacionEratostenes> estado) {
    auto cuadricula = CuadriculaEratostenes(estado);
    auto controlador = ftxui::Make<ControladorAnimacionEratostenes>(std::move(estado));
    return ftxui::Container::Vertical({controlador, cuadricula});
}
