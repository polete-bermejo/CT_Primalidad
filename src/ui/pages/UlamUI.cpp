/**
 * @file UlamUI.cpp
 * @brief Coordina el cálculo de la espiral de Ulam y sus controles de vista.
 *
 * El cálculo pesado de preparar posiciones se delega a UlamGridData; la
 * cuadrícula recibe datos listos para mostrar y navegar.
 */
#include "../../../include/ui/pages/UlamUI.h"
#include "../../../include/ui/grids/UlamGrid.h"
#include "../../../include/ui/grids/UlamGridData.h"

#include "../../../include/ui/common/ExplanationView.h"
#include "../../../include/ui/common/InputSection.h"
#include "../../../include/ui/common/ResultView.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/utils/InputUtils.h"

#include <exception>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ftxui/component/component.hpp"

using namespace ftxui;

namespace {
const std::string titulo_espiral = "Espiral de Ulam";
const std::string descripcion_espiral = "Explora la espiral completa por zonas, sin omitir números.";
const std::string texto_ver_numeros = "Ver números";
const std::string texto_limite_invalido = "Introduce un entero mayor que 0.";
const std::string texto_resultado_hasta = "Hasta ";
const std::string texto_primos = " primos y ";
const std::string texto_compuestos = " compuestos; ";
const std::string texto_primos_diagonales = " primos en las diagonales. Centro: 1 no es primo.";
const std::vector<std::string> explicacion_espiral = {
    "1. Se escribe el 1 en el centro de la cuadrícula.",
    "2. Se avanza hacia la derecha y se añade el 2; después se gira y se forman vueltas cuadradas con los números siguientes.",
    "3. Para cada número se aplica la criba hasta el límite y se obtiene su carácter primo o compuesto.",
    "4. Las posiciones que forman las diagonales principales se indican en cian; el resto de primos se indica en verde.",
    "5. El recuento cuenta ambas diagonales geométricas. El 1 central no se cuenta como primo.",
    "Si la espiral no cabe, las zonas permiten recorrerla con flechas o PageUp y PageDown."
};

struct EstadoUlam {
    std::string limite = "200";
    std::string resultado = MensajeInicialLimite;
    std::shared_ptr<EstadoCuadriculaUlam> cuadricula = std::make_shared<EstadoCuadriculaUlam>();
    unsigned int primos = 0;
    unsigned int compuestos = 0;
    unsigned int primos_diagonales = 0;
    TipoResultado tipo_resultado = TipoResultado::Informacion;
    std::shared_ptr<int> seccion_actual = std::make_shared<int>(0);
};
}

/**
 * Construye la pantalla interactiva y conecta cálculo, cuadrícula y estadísticas.
 * La espiral se calcula al solicitarla y permite alternar entre números y primos resaltados.
 */
Component CrearPantallaUlam() {
    auto estado = std::make_shared<EstadoUlam>();
    auto entrada_limite = Input(&estado->limite, EtiquetaLimiteEntrada);
    auto mostrar_numeros = Checkbox(texto_ver_numeros, &estado->cuadricula->mostrar_numeros);

    auto calcular = Button(TextoBotonCalcular, [estado] {
        auto& cuadricula = *estado->cuadricula;
        // Oculta los datos anteriores mientras se valida y prepara una nueva espiral.
        cuadricula.calculado = false;
        cuadricula.puntos.clear();
        cuadricula.punto_por_celda.clear();
        cuadricula.es_primo.clear();

        unsigned int limite;
        if (!ConvertirAEnteroSinSigno(estado->limite, limite) || limite == 0) {
            estado->resultado = texto_limite_invalido;
            estado->tipo_resultado = TipoResultado::Error;
            return;
        }
        try {
            // Calcula posiciones, tabla de celdas y estadísticas antes de dibujar la cuadrícula.
            auto datos = PrepararDatosCuadriculaUlam(limite);
            cuadricula.puntos = std::move(datos.puntos);
            cuadricula.punto_por_celda = std::move(datos.punto_por_celda);
            cuadricula.es_primo = std::move(datos.es_primo);
            cuadricula.lado = datos.lado;
            estado->primos = datos.primos;
            estado->compuestos = datos.compuestos;
            estado->primos_diagonales = datos.primos_diagonales;

            // La nueva espiral empieza en la primera zona y publica el resumen del cálculo.
            cuadricula.pagina = 0;
            cuadricula.calculado = true;
            estado->resultado = texto_resultado_hasta + std::to_string(limite) + ": " +
                std::to_string(estado->primos) + texto_primos +
                std::to_string(estado->compuestos) + texto_compuestos +
                std::to_string(estado->primos_diagonales) +
                texto_primos_diagonales;
            estado->tipo_resultado = TipoResultado::Exito;
            *estado->seccion_actual = 2;
        } catch (const std::exception& error) {
            estado->resultado = error.what();
            estado->tipo_resultado = TipoResultado::Error;
        }
    });

    auto entradas = SeccionEntrada(TituloDatosEntrada, {entrada_limite}, calcular);
    auto cuadricula = CuadriculaUlam(estado->cuadricula);
    auto desarrollo = Container::Vertical({mostrar_numeros, cuadricula});

    return DisenoPantalla(
        titulo_espiral,
        descripcion_espiral,
        entradas,
        VistaExplicacion(TituloExplicacionComun, explicacion_espiral),
        desarrollo,
        VistaResultadoPaginado(&estado->resultado, &estado->tipo_resultado),
        estado->seccion_actual
    );
}
