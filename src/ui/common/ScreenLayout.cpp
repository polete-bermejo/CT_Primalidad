/**
 * @file ScreenLayout.cpp
 * @brief Compone las secciones estándar y adapta sus etiquetas al terminal.
 *
 * También enruta las teclas de paginación hacia la explicación cuando esa
 * sección está activa.
 */
#include "../../../include/ui/common/ScreenLayout.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

namespace {
constexpr char titulo_aplicacion[] = "Primos";
const std::vector<std::string> secciones_completas = {"Teoría", "Entrada", "Desarrollo"};
const std::vector<std::string> secciones_cortas = {"Teo", "Ent", "Des"};
const std::vector<std::string> secciones_minimas = {"T", "E", "D"};
}

namespace {
/**
 * Conserva el menú adaptable y el índice compartido entre sus vistas.
 * El índice común mantiene sincronizados el menú y el contenido de la pestaña.
 */
struct EstadoDisenoPantalla {
    std::vector<std::string> nombres_secciones = secciones_completas;
    std::shared_ptr<int> seccion_actual;
    int modo_ancho = -1;
};
}

ftxui::MenuOption OpcionesMenuHorizontal() {
    return ftxui::MenuOption::HorizontalAnimated();
}

/**
 * Compone la cabecera, el menú y el contenido de cada sección.
 *
 * El orden de pestañas es Teoría, Entrada y Desarrollo, igual al índice del
 * menú. PageUp/PageDown se reservan para la paginación teórica cuando esa
 * pestaña está seleccionada.
 *
 * @param titulo Nombre de la herramienta para la cabecera.
 * @param descripcion Resumen mostrado en terminales amplios y altos.
 * @param entradas Contenido de la sección de entrada.
 * @param explicacion Contenido teórico, que recibe las teclas de paginación.
 * @param desarrollo Visualización principal del algoritmo.
 * @param resultado Resultado fijado bajo el desarrollo.
 * @param seccion_actual Índice de pestaña compartido opcional.
 * @return Pantalla FTXUI adaptable al tamaño actual del terminal.
 */
Component DisenoPantalla(
    const std::string& titulo,
    const std::string& descripcion,
    Component entradas,
    Component explicacion,
    Component desarrollo,
    Component resultado,
    std::shared_ptr<int> seccion_actual
) {
    auto estado = std::make_shared<EstadoDisenoPantalla>();
    estado->seccion_actual = seccion_actual ? std::move(seccion_actual) : std::make_shared<int>(0);
    auto menu_secciones = Menu(
        &estado->nombres_secciones,
        estado->seccion_actual.get(),
        OpcionesMenuHorizontal());
    auto contenido_desarrollo = Container::Vertical({desarrollo, resultado});
    auto pagina_desarrollo = Renderer(contenido_desarrollo, [desarrollo, resultado] {
        return vbox({
            desarrollo->Render(),
            separator(),
            resultado->Render()
        });
    });
    // El orden debe corresponder a Teoría, Entrada y Desarrollo, los índices usados por el menú.
    auto secciones = Container::Tab(
        {explicacion, entradas, pagina_desarrollo},
        estado->seccion_actual.get()
    );
    auto contenido = CatchEvent(
        Container::Vertical({menu_secciones, secciones}),
        [explicacion, estado](Event event) {
            // La vista de teoría tiene su propia paginación con las mismas teclas que el cambio de sección.
            if (*estado->seccion_actual != 0 ||
                (event != Event::PageUp && event != Event::PageDown)) {
                return false;
            }
            explicacion->OnEvent(event);
            return true;
        }
    );

    auto pantalla = Renderer(contenido, [titulo, descripcion, menu_secciones, secciones, estado] {
        const auto terminal = Terminal::Size();
        Elements elementos;
        if (terminal.dimy >= 10) {
            elementos.push_back(text(terminal.dimx < 40 ? titulo_aplicacion : titulo) | bold | center);
        }
        if (terminal.dimy >= 20 && terminal.dimx >= 90) {
            elementos.push_back(paragraph(descripcion));
            elementos.push_back(separator());
        }
        const int modo_ancho = terminal.dimx < 24 ? 0 : terminal.dimx < 90 ? 1 : 2;
        if (modo_ancho != estado->modo_ancho) {
            estado->nombres_secciones = modo_ancho == 0 ? secciones_minimas :
                modo_ancho == 1 ? secciones_cortas : secciones_completas;
            estado->modo_ancho = modo_ancho;
        }
        if (terminal.dimx < 8) {
            const auto indice = static_cast<std::size_t>(std::clamp(
                *estado->seccion_actual, 0,
                static_cast<int>(estado->nombres_secciones.size()) - 1));
            const std::string indicador = terminal.dimx < 4
                ? std::to_string(indice + 1)
                : std::string(1, estado->nombres_secciones[indice][0]) +
                    std::to_string(indice + 1) + "/" +
                    std::to_string(estado->nombres_secciones.size());
            elementos.push_back(text(indicador));
        } else {
            elementos.push_back(menu_secciones->Render());
        }
        elementos.push_back(secciones->Render() | flex);
        auto pantalla = vbox(std::move(elementos)) | flex;
        return BordePantallaVisible(terminal) ? pantalla | border : pantalla;
    });

    return pantalla;
}
