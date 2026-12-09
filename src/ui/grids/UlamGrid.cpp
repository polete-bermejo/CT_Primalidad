/**
 * @file UlamGrid.cpp
 * @brief Renderiza las celdas de Ulam y sus modos numérico y de resaltado.
 *
 * La navegación y el cálculo de las zonas se delegan a UlamGridLayout.
 */
#include "../../../include/ui/grids/UlamGrid.h"
#include "../../../include/ui/grids/UlamGridLayout.h"

#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/PageSelector.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "ftxui/component/component_base.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/dom/table.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

namespace {
constexpr char texto_generar[] = "Pulsa Calcular para generar.";
constexpr char texto_generar_espiral[] = "Pulsa Calcular para generar la espiral.";
constexpr char titulo_espiral[] = "Espiral de Ulam";
constexpr char titulo_cuadricula[] = "Ulam ";
constexpr char texto_modo_separador[] = " · ";
constexpr char texto_zona[] = "Zona ";
constexpr char texto_numerada[] = "Numerada";
constexpr char texto_primos_resaltados[] = "Primos resaltados";
constexpr char texto_flechas[] = " · Flechas recorren la cuadrícula";
constexpr char texto_primos_fuera_diagonales[] = "Primos fuera de diagonales";
constexpr char texto_primos_en_diagonales[] = "Primos en diagonales";
constexpr char texto_compuestos[] = "Compuestos";
constexpr char texto_otros_sin_marcar[] = "Otros números sin marcar";
constexpr char texto_diagonal[] = "Cian: diagonal";
constexpr char texto_compuesto[] = "Gris: compuesto ";
constexpr char texto_primo[] = "Verde: primo ";
constexpr char texto_primo_compacto[] = "V:primo ";
constexpr char texto_diagonal_compacta[] = "C:diag";
constexpr char texto_compuesto_compacto[] = "G:comp ";
constexpr char texto_uno[] = "1";
constexpr char texto_uno_compacto[] = "R:1";
constexpr char texto_uno_rojo[] = "Rojo: 1";

class ComponenteCuadriculaUlam : public ComponentBase {
public:
    explicit ComponenteCuadriculaUlam(std::shared_ptr<EstadoCuadriculaUlam> estado)
        : estado_(std::move(estado)) {
        selector_ = SelectorPaginasNumerico(
            [this] { return static_cast<std::size_t>(estado_->pagina); },
            [this] {
                if (!estado_->calculado || estado_->puntos.empty()) return std::size_t{1};
                return static_cast<std::size_t>(
                    ObtenerDisenoPaginaUlam(*estado_, Terminal::Size()).paginas_totales);
            },
            [this](std::size_t pagina) { estado_->pagina = static_cast<unsigned int>(pagina); });
        Add(selector_);
    }

    /**
     * Renderiza la zona actual con todos sus números y el resaltado de primos.
     * Si aún no hay datos calculados, muestra la indicación para generarlos.
     */
    Element OnRender() override {
        const auto terminal = Terminal::Size();
        if (!estado_->calculado) {
            return terminal.dimy < 10
                ? text(texto_generar)
                : vbox({text(titulo_espiral) | bold,
                        text(texto_generar_espiral) | color(Color::GrayDark)});
        }

        auto pagina = ObtenerDisenoPaginaUlam(*estado_, terminal);
        estado_->pagina = std::min(estado_->pagina, pagina.paginas_totales - 1);
        const unsigned int primer_x = pagina.x * pagina.celdas;
        const unsigned int primer_y = pagina.y * pagina.celdas;
        const unsigned int ultimo_x = std::min(estado_->lado, primer_x + pagina.celdas);
        const unsigned int ultimo_y = std::min(estado_->lado, primer_y + pagina.celdas);

        std::vector<std::vector<Element>> filas;
        for (unsigned int y = primer_y; y < ultimo_y; ++y) {
            std::vector<Element> celdas_fila;
            for (unsigned int x = primer_x; x < ultimo_x; ++x) {
                // La tabla permite encontrar el número de una celda directamente, sin buscarlo en toda la lista.
                const int indice_punto = estado_->punto_por_celda[y * estado_->lado + x];
                if (indice_punto < 0) {
                    celdas_fila.push_back(
                        text(estado_->mostrar_numeros ? "" : "  ") |
                        size(WIDTH, EQUAL, static_cast<int>(pagina.ancho_celda)));
                    continue;
                }
                const unsigned int numero = estado_->puntos[indice_punto].numero;
                const bool es_primo = numero > 1 && estado_->es_primo[numero];
                const auto& punto = estado_->puntos[indice_punto];
                const bool esta_en_diagonal = punto.x == punto.y || punto.x == -punto.y;
                const Color color_numero = numero == 1 ? Color::Red :
                    es_primo ? (esta_en_diagonal ? Color::Cyan : Color::Green) : Color::GrayDark;
                if (!estado_->mostrar_numeros && numero != 1 && !es_primo) {
                    celdas_fila.push_back(
                        text("  ") | size(WIDTH, EQUAL, static_cast<int>(pagina.ancho_celda)));
                } else if (estado_->mostrar_numeros) {
                    const std::string texto_numero = std::to_string(numero);
                    celdas_fila.push_back(text(texto_numero) |
                        color(color_numero) | ((es_primo || numero == 1) ? bold : dim) |
                        size(WIDTH, EQUAL, static_cast<int>(pagina.ancho_celda)));
                } else {
                    celdas_fila.push_back(text("██") | color(color_numero) | bold |
                        size(WIDTH, EQUAL, static_cast<int>(pagina.ancho_celda)));
                }
            }
            filas.push_back(std::move(celdas_fila));
        }

        const unsigned int paginas_totales = pagina.paginas_totales;
        Table tabla(std::move(filas));
        if (estado_->mostrar_numeros) tabla.SelectAll().DecorateCells(align_right);
        Elements contenido;
        if (terminal.dimy >= 12) {
            const std::string modo = estado_->mostrar_numeros
                ? texto_numerada
                : texto_primos_resaltados;
            contenido.push_back(text(std::string(titulo_cuadricula) +
                std::to_string(estado_->puntos.size()) + texto_modo_separador + modo) | bold);
        }
        if (paginas_totales > 1) {
            const std::string indicador = std::string(texto_zona) +
                std::to_string(estado_->pagina + 1) + "/" + std::to_string(paginas_totales);
            contenido.push_back(hbox({
                selector_->Render(),
                text(terminal.dimx < 60 ? indicador : indicador + texto_flechas) |
                    color(Color::GrayLight)
            }));
        }
        if (terminal.dimy >= 12 && terminal.dimx >= pagina.ancho_celda + 2) {
            tabla.SelectAll().Border();
        }
        contenido.push_back(tabla.Render() | center);
        if (terminal.dimy >= 18 && terminal.dimx >= 36) {
            const char* etiqueta_compuestos = estado_->mostrar_numeros
                ? texto_compuestos
                : texto_otros_sin_marcar;
            contenido.push_back(terminal.dimx >= 90
                ? hbox({text(texto_primos_fuera_diagonales) | bold,
                        text(std::string("   ") + texto_primos_en_diagonales) | bold,
                        text(std::string("   ") + etiqueta_compuestos) | color(Color::GrayLight),
                        text(std::string("   ") + texto_uno) | color(Color::Red) | bold})
                : vbox({text(texto_primos_fuera_diagonales) | bold,
                        text(texto_primos_en_diagonales) | bold,
                        text(etiqueta_compuestos) | color(Color::GrayLight),
                        text(texto_uno) | color(Color::Red) | bold}));
        } else if (terminal.dimy >= 12) {
            const bool muy_estrecha = terminal.dimx < 24;
            contenido.push_back(vbox({
                hbox({
                    text(muy_estrecha ? texto_primo_compacto : texto_primo),
                    text(muy_estrecha ? texto_diagonal_compacta : texto_diagonal)
                }),
                hbox({
                    text(texto_compuesto_compacto) | color(Color::GrayLight),
                    text(muy_estrecha ? texto_uno_compacto : texto_uno_rojo) | color(Color::Red)
                })
            }));
        }
        return vbox(std::move(contenido));
    }

    /** Delega las flechas y teclas de página al cálculo común de navegación. */
    bool OnEvent(Event event) override {
        if (event.is_mouse() && selector_->OnEvent(event)) return true;
        return NavegarPaginaUlam(*estado_, event);
    }

    /** Habilita el foco solo cuando existe una cuadrícula que navegar. */
    bool Focusable() const override { return estado_->calculado; }

private:
    std::shared_ptr<EstadoCuadriculaUlam> estado_;
    Component selector_;
};
}

/** Crea la cuadrícula visual enlazada al estado precalculado de Ulam. */
Component CuadriculaUlam(std::shared_ptr<EstadoCuadriculaUlam> estado) {
    return Make<ComponenteCuadriculaUlam>(std::move(estado));
}
