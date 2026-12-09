/**
 * @file CarmichaelAnimation.cpp
 * @brief Avanza poco a poco el análisis de Carmichael y muestra su progreso.
 *
 * Acumula el tiempo entre actualizaciones para comprobar bases a un ritmo
 * estable y avisar una sola vez cuando termina.
 */
#include "../../../include/ui/animation/CarmichaelAnimation.h"

#include <chrono>
#include <utility>

#include "ftxui/component/animation.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/dom/elements.hpp"

using namespace ftxui;

/** Componente que avanza el análisis; otra parte de la pantalla muestra el contenido. */
class ComponenteAnimacionCarmichael : public ComponentBase {
public:
    explicit ComponenteAnimacionCarmichael(std::shared_ptr<EstadoAnimacionCarmichael> estado)
        : estado_(std::move(estado)) {}

    /** Este componente solo avanza el análisis; la pantalla se encarga de mostrarlo. */
    Element OnRender() override { return emptyElement(); }

    /**
     * Comprueba bases a intervalos regulares y conserva el tiempo sobrante.
     * Pide otra actualización solo mientras queden bases por comprobar.
     */
    void OnAnimation(animation::Params& params) override {
        if (!estado_->animando) return;
        tiempo_transcurrido_ += params.duration();
        constexpr auto intervalo = std::chrono::milliseconds(35);
        while (tiempo_transcurrido_ >= intervalo && estado_->animando) {
            tiempo_transcurrido_ -= intervalo;
            ProcesarSiguienteBase();
        }
        if (estado_->animando) animation::RequestAnimationFrame();
    }

    /** El componente controla el cálculo y no necesita responder al teclado. */
    bool Focusable() const override { return false; }

private:
    /** Comprueba una base, avisa del avance o termina si no quedan bases. */
    void ProcesarSiguienteBase() {
        if (!AvanzarAnalisisCarmichael(*estado_->analisis)) {
            Terminar();
            return;
        }
        if (estado_->al_progresar) estado_->al_progresar();
    }

    /** Detiene la animación y avisa a la pantalla de que el análisis ha terminado. */
    void Terminar() {
        estado_->animando = false;
        if (estado_->al_terminar) estado_->al_terminar();
    }

    std::shared_ptr<EstadoAnimacionCarmichael> estado_;
    animation::Duration tiempo_transcurrido_{};
};

/**
 * Crea el componente que prueba poco a poco las bases que no comparten divisores
 * con el número salvo 1.
 * @param estado Estado compartido configurado antes de activar la animación.
 * @return Componente FTXUI que avanza el análisis en cada actualización.
 */
Component AnimacionCarmichael(std::shared_ptr<EstadoAnimacionCarmichael> estado) {
    return Make<ComponenteAnimacionCarmichael>(std::move(estado));
}
