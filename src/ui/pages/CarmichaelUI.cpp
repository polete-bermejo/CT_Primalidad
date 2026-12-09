/**
 * @file CarmichaelUI.cpp
 * @brief Conecta la entrada, el análisis incremental y las vistas de Carmichael.
 *
 * Las funciones de aviso actualizan el progreso y el resultado mientras la
 * pantalla siga abierta; no impiden que esta se cierre.
 */
#include "../../../include/ui/pages/CarmichaelUI.h"

#include "../../../include/ui/animation/CarmichaelAnimation.h"
#include "../../../include/ui/charts/CarmichaelChart.h"
#include "../../../include/ui/formatting/CarmichaelText.h"
#include "../../../include/ui/common/ExplanationView.h"
#include "../../../include/ui/common/InputSection.h"
#include "../../../include/ui/common/ResultView.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/algorithms/Carmichael.h"
#include "../../../include/utils/InputUtils.h"

#include <memory>
#include <string>
#include <vector>

#include "ftxui/component/animation.hpp"
#include "ftxui/component/component.hpp"

using namespace ftxui;

namespace {
constexpr char texto_numero_inicial[] = "561";
constexpr char texto_resultado_inicial[] = "Introduce un número y pulsa Calcular.";
constexpr char texto_limite[] = "La comprobación exhaustiva está limitada a n ≤ ";
constexpr unsigned int limite_analisis = 2'000;
constexpr char texto_iniciando[] = "Iniciando comprobación de las bases coprimas...";
constexpr char titulo_pantalla[] = "Números de Carmichael";
constexpr char descripcion_pantalla[] =
    "Comprueba progresivamente qué bases coprimas engañan al test de Fermat.";
const std::vector<std::string> explicacion = {
    "1. Buscamos el primer divisor primo de n. Si existe, n es compuesto.",
    "2. Construimos las bases entre 2 y n-1 que son coprimas con n: mcd(a,n) = 1.",
    "3. Para cada base calculamos a^(n-1) mod n mediante exponenciación modular.",
    "4. Si el resto es 1, la base supera Fermat; si no, guardamos la base como testigo.",
    "5. Al terminar, un compuesto que supera todas las bases coprimas es de Carmichael.",
    "Ejemplo: 561 = 3 × 11 × 17 es compuesto y 2^560 mod 561 = 1, aunque otra base puede fallar."
};

/**
 * Entrada y datos que conserva la pantalla.
 * Las funciones de aviso de la animación actualizan resultado y tipo_resultado.
 */
struct EstadoCarmichael {
    std::string numero = texto_numero_inicial;
    std::string resultado = texto_resultado_inicial;
    TipoResultado tipo_resultado = TipoResultado::Informacion;
    std::shared_ptr<AnalisisCarmichael> analisis = std::make_shared<AnalisisCarmichael>();
    std::shared_ptr<EstadoAnimacionCarmichael> animacion = std::make_shared<EstadoAnimacionCarmichael>();
    std::shared_ptr<int> seccion_actual = std::make_shared<int>(0);
};
}

/**
 * Conecta la entrada con el análisis incremental y sus vistas.
 * Al iniciar, se abre automáticamente la sección Desarrollo para mostrar el avance.
 */
Component CrearPantallaCarmichael() {
    auto estado = std::make_shared<EstadoCarmichael>();
    estado->animacion->analisis = estado->analisis;
    auto entrada_numero = Input(&estado->numero, EtiquetaNumeroEntrada);

    const std::weak_ptr<EstadoCarmichael> estado_debil = estado;
    estado->animacion->al_progresar = [estado_debil] {
        const auto actual = estado_debil.lock();
        if (!actual) return;
        actual->resultado = TextoProgresoCarmichael(*actual->analisis);
        actual->tipo_resultado = TipoResultado::Informacion;
    };
    estado->animacion->al_terminar = [estado_debil] {
        const auto actual = estado_debil.lock();
        if (!actual) return;
        actual->resultado = TextoResultadoCarmichael(*actual->analisis);
        actual->tipo_resultado = EsNumeroCarmichael(*actual->analisis)
            ? TipoResultado::Exito
            : TipoResultado::Informacion;
    };

    auto calcular = Button(TextoBotonCalcular, [estado] {
        // Cancela una ejecución anterior antes de validar y preparar la nueva.
        estado->animacion->animando = false;

        unsigned int n;
        // Rechaza la entrada antes de construir la lista de bases.
        if (!ConvertirAEnteroSinSigno(estado->numero, n) || n < 2) {
            *estado->analisis = {};
            estado->resultado = MensajeNumeroMinimo;
            estado->tipo_resultado = TipoResultado::Error;
            return;
        }

        // El límite reduce el tiempo de cálculo y el número de pasos que se muestran.
        if (n > limite_analisis) {
            *estado->analisis = {};
            estado->resultado = std::string(texto_limite) +
                std::to_string(limite_analisis) + ".";
            estado->tipo_resultado = TipoResultado::Error;
            return;
        }

        // Prepara el modelo y deja que la animación procese una base por actualización.
        PrepararAnalisisCarmichael(*estado->analisis, n);
        estado->resultado = texto_iniciando;
        estado->tipo_resultado = TipoResultado::Informacion;
        estado->animacion->animando = true;
        *estado->seccion_actual = 2;
        animation::RequestAnimationFrame();
    });

    auto entradas = SeccionEntrada(TituloDatosEntrada, {entrada_numero}, calcular);
    auto grafico = GraficoCarmichael(estado->analisis);
    auto desarrollo = Container::Vertical({
        AnimacionCarmichael(estado->animacion),
        grafico
    });

    return DisenoPantalla(
        titulo_pantalla,
        descripcion_pantalla,
        entradas,
        VistaExplicacion(TituloExplicacionComun, explicacion),
        desarrollo,
        VistaResultadoPaginado(&estado->resultado, &estado->tipo_resultado),
        estado->seccion_actual
    );
}
