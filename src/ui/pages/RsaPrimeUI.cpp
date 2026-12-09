/**
 * @file RsaPrimeUI.cpp
 * @brief Conecta la entrada de tamaño con el generador educativo de primos RSA.
 *
 * Presenta el candidato probable y el recuento de candidatos rechazados.
 */
#include "../../../include/ui/pages/RsaPrimeUI.h"
#include "../../../include/algorithms/RsaPrimeGenerator.h"
#include "../../../include/utils/InputUtils.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/InputSection.h"
#include "../../../include/ui/common/ExplanationView.h"
#include "../../../include/ui/common/ResultView.h"
#include <memory>
#include <string>
#include <vector>
#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"
using namespace ftxui;

namespace {
constexpr unsigned int tamano_inicial = 512;
constexpr char texto_resultado_inicial[] = "Elige el tamaño y pulsa Generar.";
constexpr char texto_entrada[] = "Bits";
constexpr char texto_generar[] = "Generar";
constexpr char texto_entrada_invalida[] = "Introduce un tamaño válido.";
constexpr char texto_primo_probable[] = "Primo probable de ";
constexpr char texto_bits[] = " bits:\n";
constexpr char texto_candidatos_probados[] = "\nCandidatos probados: ";
constexpr char texto_descartados_factor[] = " | descartados por factor pequeño: ";
constexpr char texto_descartados_miller_rabin[] = " | descartados por Miller-Rabin: ";
constexpr char texto_proceso[] =
    "\nProceso: impar aleatorio → factores pequeños → 16 rondas Miller-Rabin → candidato aceptado.";
constexpr char texto_generacion[] = "Generación";
constexpr char texto_sin_resultado[] = "El resultado de la generación aparecerá aquí.";
constexpr char titulo_pantalla[] = "Generador de primos tamaño RSA";
constexpr char descripcion_pantalla[] =
    "Genera un probable primo aleatorio con el tamaño indicado y contabiliza los candidatos descartados.";
const std::vector<std::string> explicacion = {
    "1. Se genera un candidato aleatorio con el bit más significativo activo para conservar el tamaño solicitado.",
    "2. También se activa el bit menos significativo para que el candidato sea impar.",
    "3. Se prueban factores pequeños y se descarta el candidato si algún resto es cero.",
    "4. Los candidatos restantes pasan 16 rondas de Miller-Rabin con bases aleatorias.",
    "5. Si aparece un testigo compuesto, se rechaza; si ninguna ronda encuentra testigo, se acepta como primo probable.",
    "El recuento final separa candidatos descartados por factores pequeños y por Miller-Rabin. Este generador es educativo y no sirve para claves RSA reales."
};
}

/**
 * Construye la pantalla educativa para generar y explicar un primo probable.
 * Al activar el botón, la pantalla espera a que termine la generación.
 */
Component CrearPantallaGeneradorRsa() {
    // Los elementos de la pantalla y sus funciones de aviso usan estos mismos datos.
    auto cantidad_bits = std::make_shared<std::string>(std::to_string(tamano_inicial));
    auto resultado = std::make_shared<std::string>(texto_resultado_inicial);
    auto tipo_resultado = std::make_shared<TipoResultado>(TipoResultado::Informacion);
    auto seccion = std::make_shared<int>(0);
    auto entrada = Input(&*cantidad_bits, texto_entrada);
    // El generador se ejecuta al activar el botón y conserva el recuento de candidatos en el resultado.
    auto generar = Button(texto_generar, [cantidad_bits, resultado, tipo_resultado, seccion] {
        unsigned int tamano;
        if (!ConvertirAEnteroSinSigno(*cantidad_bits, tamano)) {
            *resultado = texto_entrada_invalida;
            *tipo_resultado = TipoResultado::Error;
            return;
        }
        try {
            // Los contadores separan los descartes por factores pequeños de los descartes por Miller-Rabin.
            // La pantalla no se actualiza hasta que termina la generación.
            const auto generado = GenerarPrimoTamanoRsa(tamano);
            *resultado = texto_primo_probable + std::to_string(tamano) + texto_bits +
                generado.primo.convert_to<std::string>() + texto_candidatos_probados +
                std::to_string(generado.candidatos_probados) + texto_descartados_factor +
                std::to_string(generado.descartados_por_factor_pequeno) +
                texto_descartados_miller_rabin +
                std::to_string(generado.descartados_por_miller_rabin) + texto_proceso;
            *tipo_resultado = TipoResultado::Exito;
            *seccion = 2;
        } catch (const std::exception& error) {
            *resultado = error.what();
            *tipo_resultado = TipoResultado::Error;
        }
    });
    auto entradas = SeccionEntrada(texto_generacion, {entrada}, generar);
    // El desarrollo principal es estático; el candidato y sus contadores se muestran en el resultado.
    auto desarrollo = Renderer([] { return text(texto_sin_resultado); });
    return DisenoPantalla(titulo_pantalla,
        descripcion_pantalla,
        entradas,
        VistaExplicacion(TituloExplicacionComun, explicacion), desarrollo,
        VistaResultadoPaginado(resultado.get(), tipo_resultado.get()), seccion);
}
