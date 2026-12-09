/**
 * @file StepsView.cpp
 * @brief Agrupa, pagina y dibuja pasos sin exceder el espacio visible.
 *
 * Las iteraciones se mantienen juntas cuando caben; los pasos altos se
 * segmentan y el diseño se cachea por datos, revisión y tamaño del terminal.
 */
#include "../../../include/ui/animation/StepsView.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/TextLayout.h"

#include <algorithm>
#include <string>
#include <vector>

#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;
using GrupoPasos = std::vector<const PasoExplicativo*>;

namespace {
constexpr char texto_desarrollo_vacio[] = "Desarrollo paso a paso:";
constexpr char texto_sin_pasos[] = "Todavía no hay pasos que mostrar.";
constexpr char texto_pasos[] = "Pasos";

}

struct SegmentoPaso {
    TipoPaso tipo;                    ///< Categoría que determina el estilo del bloque.
    std::vector<std::string> lineas;  ///< Fragmento del paso que cabe en esta página.
    std::size_t sangria;              ///< Espacios reservados antes de cada línea.
    bool separador;                   ///< Indica si el bloque comienza con una línea divisoria.
};
using PaginaPasos = std::vector<SegmentoPaso>;

static std::size_t AnchoDisponiblePasos(Dimensions terminal);

/**
 * Separa la introducción de las iteraciones sin copiar los pasos.
 * Cada paso TipoPaso::Iteracion inicia un grupo que se mantiene unido al
 * repartirlo entre páginas, siempre que quepa.
 */
static std::vector<GrupoPasos> SepararIteraciones(
    std::span<const PasoExplicativo> pasos, GrupoPasos& introduccion) {
    std::vector<GrupoPasos> iteraciones;
    for (const auto& paso : pasos) {
        if (paso.tipo == TipoPaso::Iteracion) iteraciones.emplace_back();
        (iteraciones.empty() ? introduccion : iteraciones.back()).push_back(&paso);
    }
    return iteraciones;
}

/**
 * Reparte los grupos entre páginas y divide los pasos que no caben en una.
 * Reserva espacio para separadores y evita dejar títulos solos al final.
 */
static std::vector<PaginaPasos> CrearPaginas(
    const std::vector<GrupoPasos>& grupos, std::size_t ancho, std::size_t altura) {
    std::vector<PaginaPasos> paginas(1);
    std::size_t filas_usadas = 0;

    for (const auto& grupo : grupos) {
        for (const auto* paso : grupo) {
            const std::size_t sangria =
                paso->tipo == TipoPaso::Calculo && ancho >= 8 ? 2 : 0;
            const auto lineas = AjustarTexto(paso->texto, ancho - sangria);
            const bool es_encabezado =
                paso->tipo == TipoPaso::Encabezado || paso->tipo == TipoPaso::Iteracion;
            std::size_t primera_linea = 0;

            while (primera_linea < lineas.size()) {
                std::size_t espacio = altura - filas_usadas;
                bool separador = es_encabezado && primera_linea == 0;
                // Un encabezado y su separador no se dejan aislados al final de una página.
                if (separador && espacio <= 1) {
                    if (!paginas.back().empty()) {
                        paginas.emplace_back();
                        filas_usadas = 0;
                        continue;
                    }
                    separador = false;
                }

                if (espacio == 0 || (separador && espacio == 1)) {
                    paginas.emplace_back();
                    filas_usadas = 0;
                    continue;
                }

                const std::size_t filas_separador = separador ? 1 : 0;
                const std::size_t cantidad_lineas =
                    std::max<std::size_t>(1, espacio - filas_separador);
                const std::size_t fin_lineas =
                    std::min(lineas.size(), primera_linea + cantidad_lineas);
                std::vector<std::string> segmento(
                    lineas.begin() + static_cast<std::ptrdiff_t>(primera_linea),
                    lineas.begin() + static_cast<std::ptrdiff_t>(fin_lineas));
                paginas.back().push_back(
                    {paso->tipo, std::move(segmento), sangria, separador});
                filas_usadas += filas_separador + (fin_lineas - primera_linea);
                primera_linea = fin_lineas;

                if (primera_linea < lineas.size()) {
                    // Si un paso ocupa más que el espacio restante, continúa en la página siguiente.
                    paginas.emplace_back();
                    filas_usadas = 0;
                }
            }
        }
    }

    return paginas;
}

/** Reserva las filas comunes, la cabecera y el control antes de medir los pasos. */
static std::size_t AltoDisponiblePasos(Dimensions terminal) {
    const std::size_t chrome = static_cast<std::size_t>(FilasChromeComun(terminal) + 1);
    const std::size_t cabecera = terminal.dimx < 30 ? 1 : 2;
    const bool compacto = PantallaReducida(terminal);
    const std::size_t control_velocidad = compacto ? 1 : 3;
    return static_cast<std::size_t>(std::max(1, terminal.dimy -
        static_cast<int>(chrome + cabecera + control_velocidad + 2)));
}

/** Calcula el ancho interior y descuenta el marco cuando el terminal lo muestra. */
static std::size_t AnchoDisponiblePasos(Dimensions terminal) {
    return static_cast<std::size_t>(AnchoContenidoPantalla(terminal));
}

static std::vector<PaginaPasos> CrearPaginasVista(
    std::span<const PasoExplicativo> pasos, std::size_t ancho, std::size_t alto) {
    // Mantiene la introducción separada y agrupa cada iteración para distribuirlas de forma coherente.
    GrupoPasos introduccion;
    const auto iteraciones = SepararIteraciones(pasos, introduccion);
    std::vector<GrupoPasos> grupos;
    if (!introduccion.empty()) grupos.push_back(std::move(introduccion));
    grupos.insert(grupos.end(), iteraciones.begin(), iteraciones.end());
    if (grupos.empty()) grupos.emplace_back();
    return CrearPaginas(grupos, ancho, alto);
}

/** Representa una página ya dividida para no exceder el alto disponible. */
static Element RepresentarPagina(const PaginaPasos& pagina) {
    Elements contenido;
    for (const auto& segmento : pagina) {
        Elements lineas;
        if (segmento.separador) lineas.push_back(separator());
        const bool encabezado =
            segmento.tipo == TipoPaso::Encabezado || segmento.tipo == TipoPaso::Iteracion;
        const Color color_encabezado = segmento.tipo == TipoPaso::Iteracion
            ? Color::Cyan
            : Color::Blue;
        for (const auto& linea : segmento.lineas) {
            lineas.push_back(text(std::string(segmento.sangria, ' ') + linea) |
                (encabezado ? bold | color(color_encabezado) :
                 segmento.tipo == TipoPaso::Calculo ? color(Color::White) :
                 color(Color::GrayLight)));
        }
        contenido.push_back(vbox(std::move(lineas)));
    }
    return vbox(std::move(contenido));
}

struct CacheVistaPasos::Impl {
    const PasoExplicativo* inicio = nullptr;
    std::size_t cantidad_pasos = 0;
    std::size_t revision = 0;
    int ancho_terminal = -1;
    int alto_terminal = -1;
    bool inicializado = false;
    std::vector<PaginaPasos> paginas;

    /**
     * Reutiliza las páginas si no han cambiado los pasos, su número de
     * versión o el tamaño del terminal; si cambian, las prepara de nuevo.
     */
    void Actualizar(
        std::span<const PasoExplicativo> pasos,
        std::size_t revision_actual,
        Dimensions terminal) {
        // El número de versión detecta pasos nuevos del mismo tamaño; las dimensiones detectan cambios de ventana.
        if (inicializado && inicio == pasos.data() && cantidad_pasos == pasos.size() &&
            revision == revision_actual && ancho_terminal == terminal.dimx &&
            alto_terminal == terminal.dimy) {
            return;
        }
        inicio = pasos.data();
        cantidad_pasos = pasos.size();
        revision = revision_actual;
        ancho_terminal = terminal.dimx;
        alto_terminal = terminal.dimy;
        inicializado = true;
        // Solo se preparan las páginas de nuevo si cambian los pasos o el tamaño del terminal.
        paginas = CrearPaginasVista(
            pasos, AnchoDisponiblePasos(terminal), AltoDisponiblePasos(terminal));
    }
};

CacheVistaPasos::CacheVistaPasos() : impl_(std::make_unique<Impl>()) {}
CacheVistaPasos::~CacheVistaPasos() = default;

std::size_t CacheVistaPasos::CantidadPaginas(
    std::span<const PasoExplicativo> pasos, std::size_t revision) {
    if (pasos.empty()) return 1;
    impl_->Actualizar(pasos, revision, Terminal::Size());
    return impl_->paginas.size();
}

/** Presenta una sola página para que los pasos no se recorten en terminales pequeños. */
ftxui::Element CacheVistaPasos::Render(
    std::span<const PasoExplicativo> pasos,
    std::size_t& pagina_actual,
    std::size_t revision,
    Element selector) {
    if (pasos.empty()) {
        return vbox({text(texto_desarrollo_vacio) | bold, separator(),
                     text(texto_sin_pasos)});
    }
    const auto terminal = Terminal::Size();
    impl_->Actualizar(pasos, revision, terminal);
    const auto& paginas = impl_->paginas;
    pagina_actual = std::min(pagina_actual, paginas.size() - 1);
    Elements contenido;
    if (terminal.dimx < 30) {
        contenido.push_back(text(texto_pasos) | bold);
    } else {
        contenido.push_back(text(texto_desarrollo_vacio) | bold);
        contenido.push_back(separator());
    }
    if (paginas.size() > 1) {
        contenido.push_back(std::move(selector));
        contenido.push_back(separator());
    }
    contenido.push_back(RepresentarPagina(paginas[pagina_actual]));
    return vbox(std::move(contenido));
}
