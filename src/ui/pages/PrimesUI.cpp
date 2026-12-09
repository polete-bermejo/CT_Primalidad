/**
 * @file PrimesUI.cpp
 * @brief Coordina el cálculo de π(x), la aproximación, el gráfico y sus pasos.
 *
 * En terminales amplios muestra gráfico y desarrollo juntos; en espacios
 * menores los presenta como paneles alternables.
 */
#include "../../../include/ui/pages/PrimesUI.h"
#include "../../../include/ui/charts/PrimesChart.h"
#include "../../../include/algorithms/Prime.h"

#include "../../../include/ui/common/ResultView.h"
#include "../../../include/ui/animation/StepsAnimation.h"
#include "../../../include/ui/common/ExplanationView.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/InputSection.h"
#include "../../../include/ui/common/AnimatedResult.h"
#include "../../../include/utils/InputUtils.h"
#include "../../../include/algorithms/ExplanationStep.h"

#include <exception>
#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ftxui/component/component.hpp"
#include "ftxui/component/animation.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

namespace {
/**
 * Comprueba si hay espacio suficiente para mostrar ambas vistas lado a lado.
 * @param terminal Dimensiones actuales del terminal.
 * @return true desde 180 columnas y 24 filas.
 */
bool TerminalAmplio(Dimensions terminal) {
    return terminal.dimx >= 180 && terminal.dimy >= 24;
}

constexpr char texto_entrada_invalida[] = "Introduce un número entero válido.";
constexpr char texto_paso_criba[] = "1. Aplicamos la criba de Eratóstenes hasta N = ";
constexpr char texto_paso_recuento[] = "2. Contamos los primos encontrados: ";
constexpr char texto_paso_aproximacion[] = "3. Aproximación N / ln(N): ";
constexpr char texto_paso_sustitucion[] = "3b. Sustitución: ";
constexpr char texto_paso_diferencia[] = "4. Diferencia absoluta: ";
constexpr char texto_resultado_primos[] = "Primos reales: ";
constexpr char texto_resultado_aproximacion[] = " | Aproximación N / ln(N): ";
constexpr char texto_resultado_diferencia[] = " | Diferencia: ";
constexpr char etiqueta_grafico[] = "Gráfico";
constexpr char etiqueta_graficos[] = "Gráf.";
constexpr char etiqueta_pasos[] = "Pasos";
constexpr char etiqueta_grafico_corta[] = "G";
constexpr char etiqueta_pasos_corta[] = "P";
constexpr char titulo_pantalla[] = "Proporción de números primos";
constexpr char descripcion_pantalla[] =
    "Compara el recuento exacto con una aproximación teórica.";
const std::vector<std::string> explicacion = {
    "1. Generamos los números desde 2 hasta el límite N y aplicamos la criba de Eratóstenes.",
    "2. Los números que quedan sin tachar son primos. Contamos cuántos hay hasta cada x.",
    "3. Para ese mismo x calculamos el cociente x / ln(x). Por ejemplo, para N = 100: ln(100) ≈ 4,6052 y 100 / ln(100) ≈ 21,7147.",
    "4. Comparamos π(N), el recuento exacto de primos, con esa aproximación teórica.",
    "5. Calculamos la diferencia absoluta |π(N) − N / ln(N)| para medir cuánto se separan.",
    "La curva exacta aumenta de forma escalonada; la aproximación cambia de forma continua."
};
}

/**
 * Datos compartidos entre la entrada, el gráfico y la animación de pasos de π(N).
 * La serie se reemplaza en cada cálculo y alimenta la vista sin recalcularla.
 */
struct EstadoPrimos {
    std::string limite = "100";
    std::string resultado = MensajeInicialLimite;
    std::shared_ptr<EstadoAnimacionPasos> animacion = std::make_shared<EstadoAnimacionPasos>();
    std::vector<PuntoComparacionPrimos> puntos_grafico;
    TipoResultado tipo_resultado = TipoResultado::Informacion;
    std::shared_ptr<int> seccion_actual = std::make_shared<int>(0);
};

/**
 * Coordina el cálculo de la comparación y adapta el panel de desarrollo al terminal.
 * En pantallas anchas presenta gráfico y pasos a la vez; en las demás permite alternarlos.
 */
Component CrearPantallaProporcionPrimos() {
    auto estado = std::make_shared<EstadoPrimos>();

    auto entrada_limite = Input(&estado->limite, EtiquetaLimiteEntrada);

    auto ejecutar = Button(TextoBotonCalcular, [estado] {
        // Cada ejecución sustituye la serie y los pasos anteriores para evitar mezclar resultados.
        ReiniciarAnimacionPasos(*estado->animacion);
        estado->puntos_grafico.clear();
        unsigned int n;
        if (!ConvertirAEnteroSinSigno(estado->limite, n)) {
            estado->resultado = texto_entrada_invalida;
            estado->tipo_resultado = TipoResultado::Error;
            return;
        }

        try {
            // El cálculo devuelve juntos el resumen final y la serie que consumen las vistas.
            auto datos = CalcularPrimos(n);
            estado->puntos_grafico = std::move(datos.puntos_grafico);

            // La vista recibe pasos clasificados (texto o cálculo), no elementos ya dibujados.
            estado->animacion->pasos = {
                {std::string(texto_paso_criba) +
                     std::to_string(datos.limite) + ".", TipoPaso::Texto},
                {std::string(texto_paso_recuento) +
                     std::to_string(datos.cantidad_primos) + ".", TipoPaso::Texto},
                {std::string(texto_paso_aproximacion) +
                     std::to_string(datos.aproximacion) + ".", TipoPaso::Texto},
                {std::string(texto_paso_sustitucion) + std::to_string(datos.limite) + " / ln(" +
                     std::to_string(datos.limite) + ") = " +
                     std::to_string(datos.aproximacion) + ".", TipoPaso::Calculo},
                {std::string(texto_paso_diferencia) +
                     std::to_string(datos.diferencia) + ".", TipoPaso::Texto}
            };
            animation::RequestAnimationFrame();

            // El resumen aparece al completar la explicación para que coincida con su progreso visual.
            std::string resultado_final = std::string(texto_resultado_primos) +
                std::to_string(datos.cantidad_primos) + texto_resultado_aproximacion +
                std::to_string(datos.aproximacion) + texto_resultado_diferencia +
                std::to_string(datos.diferencia);
            MostrarResultadoTrasAnimacion(
                estado, std::move(resultado_final), TipoResultado::Exito);
            *estado->seccion_actual = 2;
        } catch (const std::exception& e) {
            ReiniciarAnimacionPasos(*estado->animacion);
            estado->puntos_grafico.clear();
            estado->resultado = e.what();
            estado->tipo_resultado = TipoResultado::Error;
        }
    });

    auto entradas = SeccionEntrada(TituloDatosEntrada, {entrada_limite}, ejecutar);
    auto grafico = Renderer([estado] {
        const auto terminal = Terminal::Size();
        if (!TerminalAmplio(terminal)) {
            return GraficoComparacionPrimos(estado->puntos_grafico);
        }

        // Si el gráfico comparte el panel con los pasos, limita su ancho a aproximadamente media pantalla.
        const int ancho_grafico = std::max(40,
            (AnchoContenidoPantalla(terminal) - 1) / 2);
        return GraficoComparacionPrimos(
            estado->puntos_grafico,
            ancho_grafico,
            true);
    });
    auto pasos = AnimacionPasos(estado->animacion);
    // En terminales normales el gráfico y los pasos comparten el panel mediante pestañas;
    // en terminales amplios se muestran simultáneamente.
    auto pestaña_desarrollo = std::make_shared<int>(0);
    auto modo_etiquetas = std::make_shared<int>(-1);
    auto opciones_desarrollo = std::make_shared<std::vector<std::string>>(
        std::vector<std::string>{etiqueta_grafico, etiqueta_pasos});
    auto menu_desarrollo = Menu(
        opciones_desarrollo.get(),
        pestaña_desarrollo.get(),
        OpcionesMenuHorizontal());
    auto panel_desarrollo = Container::Tab({grafico, pasos}, pestaña_desarrollo.get());
    auto controles_desarrollo = Container::Vertical({menu_desarrollo, panel_desarrollo});
    auto desarrollo = Renderer(controles_desarrollo, [grafico, pasos, menu_desarrollo, panel_desarrollo,
                                                         opciones_desarrollo, modo_etiquetas] {
        const auto terminal = Terminal::Size();
        if (!TerminalAmplio(terminal)) {
            const int modo = terminal.dimx < 24 ? 0 : 1;
            if (modo != *modo_etiquetas) {
                *opciones_desarrollo = modo == 0
                    ? std::vector<std::string>{etiqueta_grafico_corta, etiqueta_pasos_corta}
                    : std::vector<std::string>{etiqueta_graficos, etiqueta_pasos};
                *modo_etiquetas = modo;
            }
            return vbox({menu_desarrollo->Render(), panel_desarrollo->Render()});
        }
        return hbox({
            grafico->Render() | flex,
            separator(),
            pasos->Render() | flex
        });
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
