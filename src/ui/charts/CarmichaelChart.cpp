/**
 * @file CarmichaelChart.cpp
 * @brief Dibuja la proporción de bases que superan, fallan o faltan por revisar.
 *
 * Adapta el tamaño y la leyenda al terminal y reutiliza ángulos precalculados
 * para pintar el gráfico circular.
 */
#include "../../../include/ui/charts/CarmichaelChart.h"

#include "../../../include/ui/formatting/CarmichaelText.h"
#include "../../../include/ui/common/ScreenLayout.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

namespace {
constexpr char texto_sin_bases[] = "No hay bases coprimas que probar para n = ";
constexpr char texto_calcular[] = "Calcula un número para ver el análisis.";
constexpr char texto_calcular_bases[] = "Calcula un número para ver el análisis de sus bases coprimas.";
constexpr char titulo_grafico[] = "Bases coprimas: resultado de Fermat";
constexpr char texto_superan[] = "Superan: ";
constexpr char texto_fallan[] = "Fallan: ";
constexpr char texto_pendientes[] = "Pendientes: ";
constexpr char texto_revisadas[] = "Revisadas: ";
constexpr char texto_fallan_compacto[] = " | Fallan: ";
constexpr char simbolo_superan[] = "+";
constexpr char simbolo_fallan[] = " -";
constexpr char simbolo_pendientes[] = " ?";
constexpr char leyenda_compacta[] = "V:pasa R:falla G:pend.";
constexpr char leyenda[] = "Verde: supera | Rojo: falla | Gris: pendiente";
constexpr char texto_intervalo[] = "Se analizan las bases coprimas del intervalo 2..n-1.";

const std::array<double, 48 * 40>& AngulosGrafico() {
    // La geometría base se calcula una sola vez; cada render solo reescala estos ángulos.
    static const std::array<double, 48 * 40> angulos = [] {
        std::array<double, 48 * 40> resultado{};
        constexpr int centro_x = 48 / 2;
        constexpr int centro_y = 40 / 2;
        for (int y = 0; y < 40; ++y) {
            for (int x = 0; x < 48; ++x) {
                const double dx = x - centro_x;
                const double dy = y - centro_y;
                double angulo = std::atan2(-dy, dx);
                if (angulo < 0) angulo += 2.0 * std::numbers::pi;
                resultado[y * 48 + x] = angulo;
            }
        }
        return resultado;
    }();
    return angulos;
}
}

/**
 * Construye un gráfico circular del avance de la comprobación de todas las bases.
 * Los sectores verde, rojo y gris representan bases superadas, fallidas y pendientes.
 */
Component GraficoCarmichael(std::shared_ptr<AnalisisCarmichael> analisis) {
    return Renderer([analisis = std::move(analisis)] {
        const auto terminal = Terminal::Size();
        const auto total = analisis->bases_coprimas.size();
        const bool compacto = terminal.dimx < 100 || terminal.dimy < 30;
        if (total == 0) {
            const std::string mensaje = analisis->terminado
                ? std::string(texto_sin_bases) +
                    std::to_string(analisis->numero) + "."
                : texto_calcular;
            return compacto
                ? text(mensaje)
                : vbox({
                    text(titulo_grafico) | bold,
                    text(analisis->terminado
                        ? mensaje
                        : texto_calcular_bases) |
                            color(Color::GrayLight)
                });
        }
        const double total_double = static_cast<double>(total);
        // Las fracciones determinan los sectores; la parte aún no revisada permanece en gris.
        const double proporciones[3] = {
            analisis->bases_superadas / total_double,
            analisis->bases_fallidas / total_double,
            (total - analisis->indice_base) / total_double
        };
        const int alto_contenido = std::max(1, terminal.dimy - FilasChromeComun(terminal));
        const int ancho_grafico = std::clamp(AnchoContenidoPantalla(terminal), 1, 48);
        const int alto_grafico = std::clamp(alto_contenido - (compacto ? 5 : 2), 1, 40);
        auto tarta = canvas(ancho_grafico, alto_grafico, [proporciones](Canvas& dibujo) {
            const int centro_x = dibujo.width() / 2;
            const int centro_y = dibujo.height() / 2;
            const int radio = std::max(1, std::min(centro_x, centro_y) - 2);
            const double limite_verde = 2.0 * std::numbers::pi * proporciones[0];
            const double limite_rojo =
                2.0 * std::numbers::pi * (proporciones[0] + proporciones[1]);
            const auto& angulos = AngulosGrafico();
            for (int y = 0; y < dibujo.height(); ++y) {
                for (int x = 0; x < dibujo.width(); ++x) {
                    const double dx = x - centro_x;
                    const double dy = y - centro_y;
                    if (dx * dx + dy * dy > radio * radio) continue;
                    const int indice_x = x * 48 / dibujo.width();
                    const int indice_y = y * 40 / dibujo.height();
                    const double angulo = angulos[indice_y * 48 + indice_x];
                    const Color color_sector = angulo < limite_verde ? Color::Green :
                        angulo < limite_rojo ? Color::Red : Color::GrayDark;
                    dibujo.DrawPoint(x, y, true, color_sector);
                }
            }
            dibujo.DrawPointCircle(centro_x, centro_y, radio, Color::White);
        });

        const double porcentaje_superadas =
            100.0 * analisis->bases_superadas / total_double;
        const double porcentaje_fallidas =
            100.0 * analisis->bases_fallidas / total_double;
        const double porcentaje_pendientes =
            100.0 * (total - analisis->indice_base) / total_double;
        const auto pendientes = total - analisis->indice_base;
        if (compacto) {
            const bool muy_estrecha = terminal.dimx < 40;
            const std::string resumen = muy_estrecha
                ? std::string(simbolo_superan) + std::to_string(analisis->bases_superadas) +
                    simbolo_fallan + std::to_string(analisis->bases_fallidas) +
                    simbolo_pendientes + std::to_string(pendientes)
                : std::string(texto_superan) + std::to_string(analisis->bases_superadas) +
                    texto_fallan_compacto + std::to_string(analisis->bases_fallidas) +
                    " | " + std::string(texto_pendientes) + std::to_string(pendientes);
            return vbox({
                tarta,
                paragraph(resumen),
                paragraph(muy_estrecha
                    ? leyenda_compacta
                    : leyenda) | color(Color::GrayLight)
            });
        }

        Elements detalles{
            text(std::string(texto_superan) + std::to_string(analisis->bases_superadas) + " (" +
                FormatearPorcentajeCarmichael(porcentaje_superadas) + "%)") |
                color(Color::Green) | bold,
            text(std::string(texto_fallan) + std::to_string(analisis->bases_fallidas) + " (" +
                FormatearPorcentajeCarmichael(porcentaje_fallidas) + "%)") |
                color(Color::Red) | bold,
            text(std::string(texto_pendientes) + std::to_string(pendientes) + " (" +
                FormatearPorcentajeCarmichael(porcentaje_pendientes) + "%)") |
                color(Color::GrayLight),
            text(std::string(texto_revisadas) + std::to_string(analisis->indice_base) + "/" +
                std::to_string(total)),
            text(leyenda) | color(Color::GrayLight)
        };
        return vbox({
            text(titulo_grafico) | bold,
            hbox({tarta, vbox(std::move(detalles))}),
            text(texto_intervalo) |
                color(Color::GrayLight)
        });
    });
}
