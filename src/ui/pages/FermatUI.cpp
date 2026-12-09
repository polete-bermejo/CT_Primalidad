/**
 * @file FermatUI.cpp
 * @brief Valida los datos de una ronda de Fermat y presenta sus pasos.
 *
 * Una ronda superada se presenta como información, no como prueba de
 * primalidad; el caso n=2 se resuelve y clasifica por separado.
 */
#include "../../../include/ui/pages/FermatUI.h"
#include "../../../include/algorithms/Fermat.h"

#include "../../../include/ui/animation/StepsAnimation.h"
#include "../../../include/ui/common/ResultView.h"
#include "../../../include/ui/common/ExplanationView.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/InputSection.h"
#include "../../../include/ui/common/RandomBaseControl.h"
#include "../../../include/ui/common/AnimatedResult.h"
#include "../../../include/utils/InputUtils.h"

#include <exception>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ftxui/component/component.hpp"
#include "ftxui/component/animation.hpp"

using namespace ftxui;

namespace {
constexpr char texto_entrada_inicial[] = "Introduce un número y una base.";
constexpr char texto_base[] = "Base";
constexpr char texto_base_invalida[] = "La base debe estar entre 2 y n - 1.";
constexpr char texto_resultado_dos[] = "2 es primo y supera el caso especial del test de Fermat.";
constexpr char texto_supera_base[] = " supera el test de Fermat para la base ";
constexpr char texto_falla_base[] = " es compuesto para la base ";
constexpr char texto_fin_frase[] = ".";
constexpr char titulo_pantalla[] = "Test de Fermat";
constexpr char descripcion_pantalla[] =
    "Comprobación de primalidad mediante el pequeño teorema de Fermat.";
const std::vector<std::string> explicacion = {
    "El pequeño teorema de Fermat dice que, si p es primo y p no divide a a, entonces a^(p-1) ≡ 1 (mod p).",
    "El test aplica la condición a un número n: para una base a coprima con n, calcula a^(n-1) mod n.",
    "Si el resto no es 1, n es compuesto. Si es 1, solo supera la prueba para esa base: no demuestra que sea primo.",
    "Ejemplo: 561 es compuesto, pero con la base 2 se obtiene 2^560 ≡ 1 (mod 561), así que esa ronda no lo detecta.",
    "Los números de Carmichael, como 561, superan la congruencia para todas las bases coprimas con ellos."
};

/**
 * Datos editables y estado de animación propios de la pantalla de Fermat.
 * El resultado final se conserva aparte de los pasos para publicarlo al terminar.
 */
struct EstadoFermat {
    std::string numero = "561";
    std::string base = "2";
    bool base_aleatoria = false;
    std::string resultado = texto_entrada_inicial;
    TipoResultado tipo_resultado = TipoResultado::Informacion;
    std::shared_ptr<EstadoAnimacionPasos> animacion = std::make_shared<EstadoAnimacionPasos>();
    std::shared_ptr<int> seccion_actual = std::make_shared<int>(0);
};
}

/**
 * Construye la pantalla y coordina validación, ronda y animación de pasos.
 * El resultado aparece al instante si no hay pasos; de lo contrario, aparece
 * cuando termina la animación explicativa.
 */
Component CrearPantallaFermat() {
    auto estado = std::make_shared<EstadoFermat>();
    auto entrada_numero = Input(&estado->numero, EtiquetaNumeroEntrada);
    auto entrada_base = Input(&estado->base, texto_base);

    auto ejecutar = Button(TextoBotonCalcular, [estado] {
        ReiniciarAnimacionPasos(*estado->animacion);

        // Valida n y la base manual; el modo aleatorio elige una base al calcular.
        unsigned int n;
        unsigned int base = 0;
        if (!ConvertirAEnteroSinSigno(estado->numero, n) || n < 2) {
            estado->resultado = MensajeNumeroMinimo;
            estado->tipo_resultado = TipoResultado::Error;
            return;
        }
        if (n != 2 && !estado->base_aleatoria &&
            (!ConvertirAEnteroSinSigno(estado->base, base) || base < 2 || base >= n)) {
            estado->resultado = texto_base_invalida;
            estado->tipo_resultado = TipoResultado::Error;
            return;
        }

        try {
            const bool superado = Fermat(
                n, base, estado->animacion->pasos, estado->base_aleatoria);
            if (base != 0) estado->base = std::to_string(base);

            // Prepara el mensaje y su categoría antes de decidir si se muestran de inmediato o al final.
            // Para n = 2 no existe una base en el intervalo permitido; el algoritmo resuelve ese caso directamente.
            std::string resultado_final;
            if (n == 2) {
                resultado_final = texto_resultado_dos;
            } else {
                resultado_final = std::to_string(n) +
                    (superado ? texto_supera_base : texto_falla_base) +
                    std::to_string(base) + texto_fin_frase;
            }
            // Una ronda que falla prueba composición; una que pasa no certifica que n sea primo.
            const auto tipo_final = n == 2
                ? TipoResultado::Exito
                : (superado ? TipoResultado::Informacion : TipoResultado::Error);

            // Si hay pasos, se muestra el resultado final cuando termina la explicación.
            MostrarResultadoTrasAnimacion(estado, std::move(resultado_final), tipo_final);
            *estado->seccion_actual = 2;
            animation::RequestAnimationFrame();
        } catch (const std::exception& e) {
            estado->resultado = e.what();
            estado->tipo_resultado = TipoResultado::Error;
            ReiniciarAnimacionPasos(*estado->animacion);
        }
    });

    auto entradas = SeccionEntrada(
        TituloDatosEntrada,
        {entrada_numero, entrada_base},
        ejecutar,
        ControlBaseAleatoria(&estado->base_aleatoria)
    );
    return DisenoPantalla(
        titulo_pantalla,
        descripcion_pantalla,
        entradas,
        VistaExplicacion(TituloExplicacionComun, explicacion),
        AnimacionPasos(estado->animacion),
        VistaResultadoPaginado(&estado->resultado, &estado->tipo_resultado),
        estado->seccion_actual
    );
}
