/**
 * @file PrimesChart.cpp
 * @brief Representa el recuento π(x) y la aproximación x/ln(x) sobre ejes comunes.
 *
 * Cambia escala, etiquetas y dimensiones según el espacio disponible, sin
 * alterar los datos calculados por el algoritmo.
 */
#include "../../../include/ui/charts/PrimesChart.h"

#include "../../../include/ui/common/ScreenLayout.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

namespace {
constexpr char texto_sin_datos[] = "Sin datos";
constexpr char texto_calcular_grafico[] = "Calcula un límite para ver la comparación gráfica.";
constexpr char titulo_grafico[] = "π(x) frente a x / ln(x)";
constexpr char titulo_grafico_compacto[] = "π(x) frente a x/ln(x)";
constexpr char etiqueta_pi_compacta[] = "V:π";
constexpr char etiqueta_aproximacion_compacta[] = " A:x/ln(x)";
constexpr char leyenda_pi[] = "━ π(x), recuento real";
constexpr char leyenda_aproximacion[] = "━ x / ln(x), aproximación";
constexpr char prefijo_escala_pi[] = "π:0-";
constexpr char prefijo_escala_x[] = " x:2-";
constexpr char prefijo_eje_pi[] = "π(x): 0–";
constexpr char prefijo_eje_x[] = "x: 2 → ";
}

/**
 * Traza ambas series en ejes comunes y adapta etiquetas y escala al terminal.
 *
 * La escala vertical se comparte entre el recuento y la aproximación para que
 * su distancia visual represente directamente la diferencia entre valores.
 *
 * @param puntos Serie ordenada por x y calculada previamente.
 * @param ancho_disponible Ancho en columnas; negativo selecciona el ancho terminal.
 * @param mostrar_en_linea Indica que el gráfico comparte fila con otra vista.
 * @return Elemento FTXUI adaptable o texto de estado cuando la serie está vacía.
 */
Element GraficoComparacionPrimos(const std::vector<PuntoComparacionPrimos>& puntos,
                                 int ancho_disponible,
                                 bool mostrar_en_linea) {
    const auto terminal = Terminal::Size();
    if (puntos.empty()) {
        return terminal.dimx < 24
            ? text(texto_sin_datos) | color(Color::GrayLight)
            : paragraph(texto_calcular_grafico) | color(Color::GrayLight);
    }

    const bool compacto = terminal.dimx < 50 || terminal.dimy < 18;
    const int columnas = std::clamp(
        ancho_disponible >= 0
            ? ancho_disponible
            : AnchoContenidoPantalla(terminal),
        1,
        240);
    const int chrome = FilasChromeComun(terminal) +
        (mostrar_en_linea ? 0 : (terminal.dimx < 260 || terminal.dimy < 30 ? 1 : 0));
    const int filas_informativas = compacto ? 4 : 5;
    const int filas = std::max(1, terminal.dimy - chrome - filas_informativas);
    const int ancho = std::clamp(columnas * 2, 40, 240);
    const int alto = std::clamp(filas * 4, 16, 224);
    // Ambas curvas comparten una escala vertical para que la comparación visual sea directa.
    const double valor_maximo = std::max({
        static_cast<double>(puntos.back().cantidad_primos),
        puntos.front().aproximacion,
        puntos.back().aproximacion
    });
    const double escala = valor_maximo > 0 ? valor_maximo : 1.0;
    const unsigned int limite = puntos.back().x;

    auto grafico = canvas(ancho, alto, [&puntos, escala, limite](Canvas& dibujo) {
        const int x_eje = std::min(8, std::max(1, dibujo.width() / 5));
        const int y_eje = dibujo.height() - 1;
        const int ancho_util = std::max(1, dibujo.width() - x_eje - 1);
        const int alto_util = std::max(1, y_eje - 1);

        for (int marca = 1; marca <= 3; ++marca) {
            const int y = y_eje - alto_util * marca / 4;
            dibujo.DrawPointLine(x_eje, y, dibujo.width() - 2, y, Color::GrayDark);
        }
        dibujo.DrawPointLine(x_eje, 1, x_eje, y_eje, Color::GrayLight);
        dibujo.DrawPointLine(x_eje, y_eje, dibujo.width() - 2, y_eje, Color::GrayLight);

        // Convierte el rango x=[2, límite] y el valor vertical a coordenadas del lienzo.
        const auto coordenadas = [=](unsigned int x, double valor) {
            const double proporcion_x = limite == 2 ? 0.0 :
                static_cast<double>(x - 2) / (limite - 2);
            const double proporcion_y = std::clamp(valor / escala, 0.0, 1.0);
            return std::pair{
                x_eje + static_cast<int>(std::round(proporcion_x * ancho_util)),
                y_eje - static_cast<int>(std::round(proporcion_y * alto_util))
            };
        };

        auto anterior_real = coordenadas(
            puntos.front().x, static_cast<double>(puntos.front().cantidad_primos));
        auto anterior_aproximacion = coordenadas(puntos.front().x, puntos.front().aproximacion);
        dibujo.DrawPoint(anterior_real.first, anterior_real.second, true, Color::Green);
        dibujo.DrawPoint(anterior_aproximacion.first, anterior_aproximacion.second, true, Color::Yellow);
        for (std::size_t indice = 1; indice < puntos.size(); ++indice) {
            const auto real = coordenadas(
                puntos[indice].x, static_cast<double>(puntos[indice].cantidad_primos));
            const auto aproximacion = coordenadas(puntos[indice].x, puntos[indice].aproximacion);
            dibujo.DrawPointLine(
                anterior_real.first, anterior_real.second, real.first, real.second, Color::Green);
            if (anterior_aproximacion.first != aproximacion.first) {
                dibujo.DrawPointLine(
                    anterior_aproximacion.first, anterior_aproximacion.second,
                    aproximacion.first, aproximacion.second, Color::Yellow);
            }
            anterior_real = real;
            anterior_aproximacion = aproximacion;
        }
    });

    if (compacto) {
        const std::string escala_compacta =
            std::string(prefijo_escala_pi) +
            std::to_string(static_cast<unsigned int>(std::ceil(escala))) +
            prefijo_escala_x + std::to_string(limite);
        return vbox({
            text(titulo_grafico_compacto) | bold,
            grafico,
            paragraph(escala_compacta) | color(Color::GrayLight),
            hbox({
                text(etiqueta_pi_compacta) | color(Color::Green),
                text(etiqueta_aproximacion_compacta) | color(Color::Yellow)
            })
        });
    }
    return vbox({
        text(titulo_grafico) | bold,
        text(std::string(prefijo_eje_pi) +
            std::to_string(static_cast<unsigned int>(std::ceil(escala)))) |
            color(Color::GrayLight),
        grafico,
        text(std::string(prefijo_eje_x) + std::to_string(limite)) | color(Color::GrayLight),
        text(leyenda_pi) | color(Color::Green),
        text(leyenda_aproximacion) | color(Color::Yellow)
    });
}
