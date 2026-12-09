/**
 * @file EratosthenesGrid.cpp
 * @brief Dibuja y pagina los enteros según el estado actual de la criba.
 *
 * Las dimensiones determinan columnas y capacidad de página; la animación
 * puede seguir automáticamente el múltiplo recién marcado.
 */
#include "../../../include/ui/grids/EratosthenesGrid.h"

#include "../../../include/ui/common/ScreenLayout.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

using namespace ftxui;

namespace {
constexpr char texto_paso[] = "Paso ";
constexpr char separador_paso[] = ": ";
constexpr char texto_multiplicacion[] = " × ";
constexpr char texto_igual[] = " = ";
constexpr char titulo_criba[] = "Eratóstenes ";
constexpr char leyenda[] = "Verde: primos | Rojo: compuestos";
constexpr char leyenda_con_uno[] = "Verde: primos | Rojo: compuestos y 1";

/** Usa un rango de muestra antes del cálculo y el límite real después. */
unsigned int NumerosMostrados(const EstadoAnimacionEratostenes& estado) {
    return estado.calculado ? estado.progreso.limite : 30u;
}

/** Elige una anchura que permita leer las celdas sin desperdiciar columnas. */
unsigned int AnchoCelda(bool compacto, unsigned int digitos, Dimensions terminal) {
    if (!compacto) return 5;
    const unsigned int ancho_util = static_cast<unsigned int>(AnchoContenidoPantalla(terminal));
    const unsigned int ancho_con_separacion = digitos + 1;
    return ancho_util >= ancho_con_separacion * 2
        ? ancho_con_separacion
        : digitos;
}

/** Calcula el número de columnas a partir del modo y el ancho disponible. */
unsigned int Columnas(
    Dimensions terminal,
    unsigned int ancho_celda) {
    if (PantallaReducida(terminal)) {
        const int ancho_util = AnchoContenidoPantalla(terminal);
        return static_cast<unsigned int>(
            std::clamp(ancho_util / static_cast<int>(ancho_celda), 1, 30));
    }
    return static_cast<unsigned int>(std::clamp((terminal.dimx - 8) / 7, 1, 30));
}

/** Reserva las filas de controles y leyendas antes de fijar la capacidad de página. */
unsigned int TamanoPagina(
    unsigned int columnas,
    Dimensions terminal) {
    if (PantallaReducida(terminal)) {
        // En terminales bajos se limita el número de filas para dejar sitio a controles y contador.
        const int controles = 1;
        const int detalles = terminal.dimy >= 14 ? 3 : 0;
        const int filas_disponibles = std::max(1,
            terminal.dimy - FilasChromeComun(terminal) - controles - detalles);
        return columnas * static_cast<unsigned int>(std::min(filas_disponibles, 6));
    }
    const int cabecera = (terminal.dimy >= 12 ? 1 : 0) +
        (terminal.dimy >= 10 ? 2 : 0) + 2;
    const auto filas = static_cast<unsigned int>(std::max(1,
        std::min(8, terminal.dimy - FilasChromeComun(terminal) - 3 - cabecera)));
    return columnas * filas;
}

/** Calcula al menos una página, incluso cuando aún no se ha generado la criba. */
unsigned int CantidadPaginas(unsigned int mostrados, unsigned int tamano_pagina) {
    return std::max(1u, (mostrados + tamano_pagina - 1) / tamano_pagina);
}

class ComponenteCuadriculaEratostenes : public ComponentBase {
public:
    explicit ComponenteCuadriculaEratostenes(
        std::shared_ptr<EstadoAnimacionEratostenes> estado)
        : estado_(std::move(estado)) {
        auto opciones = MenuOption::HorizontalAnimated();
        opciones.on_change = [this] {
            estado_->pagina_actual = pagina_inicial_menu_ +
                static_cast<unsigned int>(pagina_seleccionada_);
            estado_->paginacion_automatica = false;
        };
        menu_paginas_ = Menu(&opciones_paginas_, &pagina_seleccionada_, std::move(opciones));
        Add(menu_paginas_);
    }

    /** Dibuja el rango de la página y colorea candidatos ya clasificados. */
    Element OnRender() override {
        const auto terminal = Terminal::Size();
        const unsigned int mostrados = NumerosMostrados(*estado_);
        const bool compacto = PantallaReducida(terminal);
        const unsigned int digitos = static_cast<unsigned int>(std::to_string(mostrados).size());
        const unsigned int ancho_celda = AnchoCelda(compacto, digitos, terminal);
        const unsigned int columnas = Columnas(terminal, ancho_celda);
        const unsigned int tamano_pagina = TamanoPagina(columnas, terminal);
        const unsigned int cantidad_paginas = CantidadPaginas(mostrados, tamano_pagina);
        estado_->pagina_actual = std::min(estado_->pagina_actual, cantidad_paginas - 1);
        const unsigned int primero = estado_->pagina_actual * tamano_pagina + 1;
        const unsigned int ultimo = std::min(mostrados, primero + tamano_pagina - 1);

        Elements filas;
        // Alinear la primera fila al inicio de su grupo evita que una página desplace las columnas.
        const unsigned int primera_fila = ((primero - 1) / columnas) * columnas + 1;
        for (unsigned int fila = primera_fila; fila <= ultimo; fila += columnas) {
            Elements celdas;
            for (unsigned int numero = fila;
                 numero < fila + columnas && numero <= ultimo; ++numero) {
                Element celda = compacto
                    ? text(std::to_string(numero)) | center |
                        size(WIDTH, EQUAL, static_cast<int>(ancho_celda))
                    : text(std::to_string(numero)) | center |
                        size(WIDTH, EQUAL, 5) | border;
                if (estado_->calculado && numero < estado_->progreso.compuesto.size()) {
                    // El 1 también se colorea como no primo aunque no pertenezca a la criba.
                    if (numero == 1 || estado_->progreso.compuesto[numero])
                        celda |= color(Color::Red);
                    else if (numero >= 2)
                        celda |= color(Color::Green) | bold;
                }
                celdas.push_back(celda);
            }
            filas.push_back(hbox(std::move(celdas)));
        }

        Elements contenido;
        if (estado_->calculado && estado_->numero_paso > 0) {
            const std::string paso = terminal.dimx < 50
                ? std::string(texto_paso) + std::to_string(estado_->numero_paso) +
                    separador_paso + std::to_string(estado_->ultimo_primo) + texto_multiplicacion +
                    std::to_string(estado_->ultimo_multiplo / estado_->ultimo_primo) +
                    texto_igual + std::to_string(estado_->ultimo_multiplo)
                : std::string(texto_paso) + std::to_string(estado_->numero_paso) +
                    separador_paso + estado_->paso_actual;
            contenido.push_back(text(paso) | bold);
        }
        if (!compacto && terminal.dimy >= 12) {
            contenido.push_back(text(std::string(titulo_criba) + std::to_string(primero) + "-" +
                std::to_string(ultimo) + "/" + std::to_string(mostrados)) | bold);
        }
        if (compacto && terminal.dimy >= 14 && cantidad_paginas > 1) {
            ActualizarMenuPaginas(cantidad_paginas, terminal);
            contenido.push_back(menu_paginas_->Render());
            contenido.push_back(separator());
        }
        if (!compacto && cantidad_paginas > 1 && terminal.dimy >= 10) {
            ActualizarMenuPaginas(cantidad_paginas, terminal);
            contenido.push_back(menu_paginas_->Render());
            contenido.push_back(separator());
        }
        if (compacto && terminal.dimy >= 14) {
            contenido.push_back(text(leyenda));
        } else if (!compacto && terminal.dimy >= 14 && terminal.dimx >= 24) {
            contenido.push_back(separator());
            contenido.push_back(paragraph(leyenda_con_uno));
        }
        contenido.push_back(vbox(std::move(filas)));
        return vbox(std::move(contenido));
    }

    /**
     * Cambia de página manualmente y desactiva el seguimiento de la animación.
     * @return true si controla la navegación por páginas, incluso en los extremos.
     */
    bool OnEvent(Event event) override {
        const auto terminal = Terminal::Size();
        const unsigned int mostrados = NumerosMostrados(*estado_);
        const bool compacto = PantallaReducida(terminal);
        const unsigned int digitos = static_cast<unsigned int>(std::to_string(mostrados).size());
        const unsigned int ancho_celda = AnchoCelda(compacto, digitos, terminal);
        const unsigned int tamano_pagina =
            TamanoPagina(Columnas(terminal, ancho_celda), terminal);
        const unsigned int cantidad_paginas = CantidadPaginas(mostrados, tamano_pagina);
        if (event == Event::PageDown) {
            estado_->paginacion_automatica = false;
            if (estado_->pagina_actual + 1 < cantidad_paginas) ++estado_->pagina_actual;
            return true;
        }
        if (event == Event::PageUp) {
            estado_->paginacion_automatica = false;
            if (estado_->pagina_actual > 0) --estado_->pagina_actual;
            return true;
        }
        const bool selector_visible = cantidad_paginas > 1 &&
            terminal.dimy >= (compacto ? 14 : 10);
        if (selector_visible && (event == Event::ArrowRight || event == Event::ArrowLeft)) {
            estado_->paginacion_automatica = false;
            if (event == Event::ArrowRight && estado_->pagina_actual + 1 < cantidad_paginas)
                ++estado_->pagina_actual;
            if (event == Event::ArrowLeft && estado_->pagina_actual > 0)
                --estado_->pagina_actual;
            return true;
        }
        if (selector_visible && event.is_mouse() && menu_paginas_->OnEvent(event))
            return true;
        return false;
    }

    /** Permite que la pantalla dirija aquí las teclas de navegación por página. */
    bool Focusable() const override { return true; }

private:
    /** Mantiene visibles los números que caben alrededor de la página actual. */
    void ActualizarMenuPaginas(
        unsigned int cantidad_paginas,
        Dimensions terminal) {
        const unsigned int digitos = static_cast<unsigned int>(
            std::to_string(cantidad_paginas).size());
        const unsigned int ancho_opcion = digitos + 1;
        const unsigned int ancho_util = static_cast<unsigned int>(std::max(
            1, AnchoContenidoPantalla(terminal)));
        const unsigned int visibles = std::min(cantidad_paginas,
            std::max(1u, ancho_util / ancho_opcion));
        const unsigned int antes = visibles / 2;
        pagina_inicial_menu_ = estado_->pagina_actual > antes
            ? estado_->pagina_actual - antes
            : 0;
        pagina_inicial_menu_ = std::min(pagina_inicial_menu_, cantidad_paginas - visibles);
        opciones_paginas_.clear();
        opciones_paginas_.reserve(visibles);
        for (unsigned int pagina = pagina_inicial_menu_;
             pagina < pagina_inicial_menu_ + visibles; ++pagina) {
            opciones_paginas_.push_back(std::to_string(pagina + 1));
        }
        pagina_seleccionada_ = static_cast<int>(estado_->pagina_actual - pagina_inicial_menu_);
    }

    std::shared_ptr<EstadoAnimacionEratostenes> estado_;
    std::vector<std::string> opciones_paginas_;
    int pagina_seleccionada_ = 0;
    unsigned int pagina_inicial_menu_ = 0;
    Component menu_paginas_;
};
}

unsigned int PaginaCribaParaNumero(
    const EstadoAnimacionEratostenes& estado,
    unsigned int numero,
    unsigned int tamano_pagina) {
    if (numero == 0) return 0;
    if (tamano_pagina == 0) return 0;
    const unsigned int mostrados = NumerosMostrados(estado);
    const unsigned int pagina = (numero - 1) / tamano_pagina;
    return std::min(pagina, CantidadPaginas(mostrados, tamano_pagina) - 1);
}

unsigned int TamanoPaginaCriba(const EstadoAnimacionEratostenes& estado) {
    const auto terminal = Terminal::Size();
    const unsigned int mostrados = NumerosMostrados(estado);
    const bool compacto = PantallaReducida(terminal);
    const unsigned int digitos = static_cast<unsigned int>(std::to_string(mostrados).size());
    const unsigned int ancho_celda = AnchoCelda(compacto, digitos, terminal);
    return TamanoPagina(Columnas(terminal, ancho_celda), terminal);
}

/** Construye el componente de cuadrícula enlazado al estado de la animación. */
Component CuadriculaEratostenes(std::shared_ptr<EstadoAnimacionEratostenes> estado) {
    return Make<ComponenteCuadriculaEratostenes>(std::move(estado));
}
