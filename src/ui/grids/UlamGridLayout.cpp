/**
 * @file UlamGridLayout.cpp
 * @brief Calcula cuántas celdas caben y traduce eventos a cambios de página.
 *
 * La capacidad tiene en cuenta borde, leyenda y el ancho necesario para los números.
 */
#include "../../../include/ui/grids/UlamGridLayout.h"

#include "../../../include/ui/common/ScreenLayout.h"

#include <algorithm>
#include <string>

namespace {
/**
 * Determina el ancho de una celda según se muestren números o solo marcas.
 * @param estado Estado visual que indica el modo de la cuadrícula.
 * @return Dígitos más una columna con números, o dos columnas en modo de marcas.
 */
unsigned int AnchoCelda(const EstadoCuadriculaUlam& estado) {
    return estado.mostrar_numeros
        ? static_cast<unsigned int>(std::to_string(estado.puntos.back().numero).size()) + 1
        : 2;
}

/** Calcula la capacidad cuadrada tras reservar marco, controles y leyenda. */
unsigned int CeldasPorPagina(
    const EstadoCuadriculaUlam& estado,
    ftxui::Dimensions terminal,
    unsigned int ancho_celda) {
    const int chrome_global = FilasChromeComun(terminal);
    // La leyenda puede ocupar una fila en horizontal o cuatro en vertical; se reserva antes de medir la cuadrícula.
    const int leyenda = terminal.dimy >= 18 && terminal.dimx >= 36
        ? (terminal.dimx >= 90 ? 1 : 4)
        : (terminal.dimy >= 12 ? 2 : 0);
    const int ancho_disponible = std::max(1,
        AnchoContenidoPantalla(terminal) / static_cast<int>(ancho_celda));
    // Se descuentan cabecera, leyenda y márgenes; si la zona llenaría el alto, se deja una fila de respiro.
    int alto_disponible = std::max(1, terminal.dimy - chrome_global - 1 -
        (terminal.dimy >= 12 ? 1 : 0) - leyenda - 2);
    if (terminal.dimy >= 10 && estado.lado > static_cast<unsigned int>(
            std::min(ancho_disponible, alto_disponible))) {
        alto_disponible = std::max(1, alto_disponible - 1);
    }
    return static_cast<unsigned int>(std::max(1, std::min(ancho_disponible, alto_disponible)));
}
}

DisenoPaginaUlam ObtenerDisenoPaginaUlam(
    const EstadoCuadriculaUlam& estado,
    ftxui::Dimensions terminal) {
    const unsigned int ancho_celda = AnchoCelda(estado);
    const unsigned int celdas = CeldasPorPagina(estado, terminal, ancho_celda);
    const unsigned int paginas = (estado.lado + celdas - 1) / celdas;
    const unsigned int pagina_actual = std::min(estado.pagina, paginas * paginas - 1);
    // Las páginas se almacenan linealmente por filas: x es el resto e y el cociente.
    return {
        celdas,
        ancho_celda,
        paginas,
        paginas * paginas,
        pagina_actual % paginas,
        pagina_actual / paginas
    };
}

/**
 * Aplica la navegación por zonas y limita el índice si una redimensión
 * redujo la cantidad de páginas disponibles.
 */
bool NavegarPaginaUlam(EstadoCuadriculaUlam& estado, ftxui::Event evento) {
    if (evento != ftxui::Event::ArrowLeft && evento != ftxui::Event::ArrowRight &&
        evento != ftxui::Event::ArrowUp && evento != ftxui::Event::ArrowDown &&
        evento != ftxui::Event::PageUp && evento != ftxui::Event::PageDown) {
        return false;
    }
    if (!estado.calculado || estado.puntos.empty() || estado.lado == 0) return false;
    const auto terminal = ftxui::Terminal::Size();
    auto pagina = ObtenerDisenoPaginaUlam(estado, terminal);
    estado.pagina = std::min(estado.pagina, pagina.paginas_totales - 1);
    pagina.x = estado.pagina % pagina.paginas_por_eje;
    pagina.y = estado.pagina / pagina.paginas_por_eje;

    if (evento == ftxui::Event::ArrowLeft && pagina.x > 0) {
        estado.pagina = pagina.y * pagina.paginas_por_eje + pagina.x - 1;
        return true;
    }
    if (evento == ftxui::Event::ArrowRight && pagina.x + 1 < pagina.paginas_por_eje) {
        estado.pagina = pagina.y * pagina.paginas_por_eje + pagina.x + 1;
        return true;
    }
    if (evento == ftxui::Event::ArrowUp && pagina.y > 0) {
        estado.pagina = (pagina.y - 1) * pagina.paginas_por_eje + pagina.x;
        return true;
    }
    if (evento == ftxui::Event::ArrowDown && pagina.y + 1 < pagina.paginas_por_eje) {
        estado.pagina = (pagina.y + 1) * pagina.paginas_por_eje + pagina.x;
        return true;
    }
    if (evento == ftxui::Event::PageUp && estado.pagina > 0) {
        --estado.pagina;
        return true;
    }
    if (evento == ftxui::Event::PageDown && estado.pagina + 1 < pagina.paginas_totales) {
        ++estado.pagina;
        return true;
    }
    return false;
}
