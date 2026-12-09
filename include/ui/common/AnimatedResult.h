/**
 * @file AnimatedResult.h
 * @brief Publica el resultado final cuando termina la animación explicativa.
 */
#ifndef PRIMOS_ANIMATEDRESULT_H
#define PRIMOS_ANIMATEDRESULT_H

#include "ResultView.h"
#include "../animation/StepsAnimation.h"

#include <memory>
#include <string>
#include <utility>

/** Mensaje provisional mientras se muestran los pasos del cálculo. */
inline constexpr char texto_calculo_en_curso[] = "Cálculo en curso...";

/**
 * Muestra el resultado ahora o lo aplaza hasta que termina la animación.
 * Estado debe ofrecer `animacion->pasos`, `animacion->al_terminar`, `resultado`
 * y `tipo_resultado`, como los estados de las pantallas con pasos animados.
 * Si el estado deja de existir antes del aviso, el resultado pendiente se descarta.
 * @param estado Estado compartido que conserva los datos y la animación.
 * @param resultado_final Texto que se publicará al terminar.
 * @param tipo_final Categoría visual del resultado final.
 */
template <typename Estado>
void MostrarResultadoTrasAnimacion(
    const std::shared_ptr<Estado>& estado,
    std::string resultado_final,
    TipoResultado tipo_final) {
    if (estado->animacion->pasos.empty()) {
        estado->resultado = std::move(resultado_final);
        estado->tipo_resultado = tipo_final;
        return;
    }

    estado->resultado = texto_calculo_en_curso;
    estado->tipo_resultado = TipoResultado::Informacion;
    const std::weak_ptr<Estado> estado_debil = estado;
    estado->animacion->al_terminar =
        [estado_debil, resultado_final = std::move(resultado_final), tipo_final] {
            if (const auto actual = estado_debil.lock()) {
                actual->resultado = resultado_final;
                actual->tipo_resultado = tipo_final;
            }
        };
}

#endif
