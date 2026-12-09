/**
 * @file MillerRabinUI.cpp
 * @brief Configura la ronda de Miller-Rabin y traduce sus pasos a la interfaz.
 *
 * La pantalla permite elegir una base manual o aleatoria y evita presentar
 * una ronda superada como una demostración de primalidad.
 */
#include "../../../include/ui/pages/MillerRabinUI.h"
#include "../../../include/algorithms/MillerRabin.h"

#include "../../../include/ui/common/ResultView.h"
#include "../../../include/ui/animation/StepsAnimation.h"
#include "../../../include/ui/common/ExplanationView.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/InputSection.h"
#include "../../../include/ui/common/RandomBaseControl.h"
#include "../../../include/ui/common/AnimatedResult.h"

#include "../../../include/utils/InputUtils.h"
#include "../../../include/utils/RandomUtils.h"

#include <exception>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ftxui/component/component.hpp"
#include "ftxui/component/animation.hpp"

using namespace ftxui;

namespace {
constexpr char texto_numero[] = "Introduce n";
constexpr char texto_base[] = "Introduce la base";
constexpr char texto_entrada_incompleta[] = "Introduce el número y la base.";
constexpr char texto_entrada_invalida[] = "Introduce números enteros válidos.";
constexpr char texto_supera_ronda[] =
    "El número supera esta ronda de Miller-Rabin; esto no demuestra que sea primo.";
constexpr char texto_compuesto[] =
    "El número es compuesto: no ha superado la ronda de Miller-Rabin.";
constexpr char titulo_pantalla[] = "Test de Miller-Rabin";
constexpr char descripcion_pantalla[] = "Comprobación de primalidad mediante una base.";
const std::vector<std::string> explicacion = {
    "Miller-Rabin busca testigos de que un número impar n > 2 es compuesto.",
    "Se descompone n - 1 = 2^s · d, con d impar, y se calcula x = base^d mod n.",
    "Si x es 1 o n - 1, la base supera la ronda.",
    "Si no, se eleva x al cuadrado módulo n hasta s - 1 veces. Obtener n - 1 hace que la ronda se supere.",
    "Si no aparece n - 1, la base demuestra que n es compuesto; obtener 1 antes también lo demuestra.",
    "Ejemplo: para n = 561 y base 2, la secuencia llega a 1 sin pasar antes por 560; la ronda detecta que es compuesto.",
    "Superar una ronda solo indica que la base no encontró un testigo; no demuestra que n sea primo."
};
}

/**
 * Entrada editable y resultado de la ronda junto a su explicación animada.
 * La selección aleatoria pertenece al control de entrada; el algoritmo valida
 * la base resultante y prepara los pasos.
 */
struct EstadoMillerRabin {
    std::string n = "561";
    std::string base = "2";
    bool base_aleatoria = false;

    std::string resultado;
    std::shared_ptr<EstadoAnimacionPasos> animacion = std::make_shared<EstadoAnimacionPasos>();

    TipoResultado tipo_resultado = TipoResultado::Informacion;
    std::shared_ptr<int> seccion_actual = std::make_shared<int>(0);
};

/**
 * Construye la pantalla y conecta validación, elección de base y ronda.
 * El resultado definitivo se publica al terminar la animación explicativa.
 */
Component CrearPantallaMillerRabin() {
    auto estado = std::make_shared<EstadoMillerRabin>();

    auto entrada_n = Input(&estado->n, texto_numero);
    auto entrada_base = Input(&estado->base, texto_base);

    auto boton = Button(TextoBotonCalcular, [estado] {
        ReiniciarAnimacionPasos(*estado->animacion);

        // La base puede quedar vacía cuando se activa la selección aleatoria.
        if (estado->n.empty() || (estado->base.empty() && !estado->base_aleatoria)) {
            estado->resultado = texto_entrada_incompleta;
            estado->tipo_resultado = TipoResultado::Error;

            return;
        }


        unsigned int valor_n;
        unsigned int valor_base;

        if (!ConvertirAEnteroSinSigno(estado->n, valor_n) ||
            (!estado->base_aleatoria && !ConvertirAEnteroSinSigno(estado->base, valor_base))) {
            estado->resultado = texto_entrada_invalida;
            estado->tipo_resultado = TipoResultado::Error;

            return;
        }


        try {
            // Para n >= 5 se muestrea el intervalo válido [2, n-2]; en casos pequeños se usa 2.
            if (estado->base_aleatoria) {
                valor_base = valor_n < 5 ? 2 : EnteroAleatorio(2, valor_n - 2);
                estado->base = std::to_string(valor_base);
            }
            const auto resultado_ronda = MillerRabin(
                valor_n,
                valor_base,
                estado->animacion->pasos
            );

            // Superar una ronda solo significa que esta base no detectó que n sea compuesto.
            const bool superada = resultado_ronda == ResultadoMillerRabin::SuperaRonda;
            std::string resultado_final = superada
                ? texto_supera_ronda
                : texto_compuesto;

            // Superar una ronda no demuestra primalidad; evita presentarlo como éxito definitivo.
            const auto tipo_final = superada ? TipoResultado::Informacion : TipoResultado::Error;

            // Si hay pasos, se muestra la conclusión cuando termina la explicación.
            MostrarResultadoTrasAnimacion(estado, std::move(resultado_final), tipo_final);
            *estado->seccion_actual = 2;
            animation::RequestAnimationFrame();
        } catch (const std::exception &e) {
            estado->resultado = e.what();
            estado->tipo_resultado = TipoResultado::Error;
            ReiniciarAnimacionPasos(*estado->animacion);
        }
    });


    auto entradas = SeccionEntrada(
        TituloDatosEntrada,
        {entrada_n, entrada_base},
        boton,
        ControlBaseAleatoria(&estado->base_aleatoria)
    );
    return DisenoPantalla(
        titulo_pantalla,
        descripcion_pantalla,

        entradas,

        VistaExplicacion(
                TituloExplicacionComun,
                explicacion
            ),

        AnimacionPasos(estado->animacion),

        VistaResultadoPaginado(&estado->resultado, &estado->tipo_resultado),
        estado->seccion_actual
    );
}
