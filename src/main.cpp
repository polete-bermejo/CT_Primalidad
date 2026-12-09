/**
 * @file main.cpp
 * @brief Ensambla el menú de herramientas y ejecuta el bucle de FTXUI.
 *
 * Cada pantalla se crea una sola vez para conservar su estado al cambiar de pestaña.
 */
#include <string>
#include <vector>
#include "ftxui/component/app.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/terminal.hpp"

#include <algorithm>

#include "../include/ui/pages/EratosthenesUI.h"
#include "../include/ui/pages/FermatUI.h"
#include "../include/ui/pages/CarmichaelUI.h"
#include "../include/ui/pages/MillerRabinUI.h"
#include "../include/ui/pages/PrimesUI.h"
#include "../include/ui/pages/UlamUI.h"
#include "../include/ui/pages/RsaPrimeUI.h"
#include "../include/ui/common/ScreenLayout.h"

using namespace ftxui;

namespace {
const std::vector<std::string> nombres_pantallas = {
    "Eratóstenes", "Test de Fermat", "Carmichael", "Miller Rabin",
    "Proporción de primos", "Ulam", "Generador RSA"
};
const std::vector<std::string> nombres_cortos = {
    "Era", "Fer", "Car", "MR", "Pr", "U", "RSA"
};
const std::vector<std::string> nombres_medios = {
    "Era", "Fer", "Car", "MR", "Pri", "Ula", "RSA"
};
}

// Configuración de ejecución en CLion:
// 1. Abrir Run > Edit Configurations.
// 2. Seleccionar la configuración de ejecución del proyecto (Primos).
// 3. Activar la opción «Run in external console».
// 4. Pulsar Apply y después OK.
//
// Esto permite visualizar correctamente la interfaz de FTXUI
// en una consola externa.

/**
 * Construye y ejecuta la interfaz de pestañas de la aplicación.
 *
 * Las pantallas se crean antes del contenedor para conservar su estado
 * al cambiar de pestaña. Las tres listas de nombres comparten el mismo orden,
 * que debe coincidir con las opciones de Container::Tab.
 *
 * @return Código de salida de la aplicación.
 */
int main() {
    // Cada pantalla conserva su propio estado mientras permanezca abierta.
    Component pantalla_eratostenes{CrearPantallaEratostenes()};
    Component pantalla_fermat{CrearPantallaFermat()};
    Component pantalla_carmichael{CrearPantallaCarmichael()};
    Component pantalla_miller_rabin{CrearPantallaMillerRabin()};
    Component pantalla_proporcion_primos{CrearPantallaProporcionPrimos()};
    Component pantalla_ulam{CrearPantallaUlam()};
    Component pantalla_generador_rsa{CrearPantallaGeneradorRsa()};

    // El orden del menú debe coincidir con el de las pantallas de Container::Tab.
    std::vector<std::string> opciones = nombres_pantallas;
    int seleccion = 0;

    auto menu_principal = Menu(&opciones, &seleccion, OpcionesMenuHorizontal());

    auto contenido = Container::Tab({
        pantalla_eratostenes,
        pantalla_fermat,
        pantalla_carmichael,
        pantalla_miller_rabin,
        pantalla_proporcion_primos,
        pantalla_ulam,
        pantalla_generador_rsa
    }, &seleccion);

    auto contenido_aplicacion = Container::Vertical({
        menu_principal,
        contenido
    });
    int modo_ancho_actual = -1;
    // Acorta las etiquetas según el ancho disponible y mantiene visible la pestaña activa.
    auto componente = Renderer(contenido_aplicacion,
        [menu_principal, contenido, &opciones, &seleccion, &modo_ancho_actual] {
        const auto terminal = Terminal::Size();
        const int ancho = terminal.dimx;
        const int modo_ancho = ancho < 24 ? 0 : ancho < 120 ? 1 : 2;
        if (modo_ancho != modo_ancho_actual) {
            opciones = modo_ancho == 0 ? nombres_cortos :
                modo_ancho == 1 ? nombres_medios : nombres_pantallas;
            modo_ancho_actual = modo_ancho;
        }
        Element menu;
        if (ancho < 40) {
            if (ancho < 4) {
                menu = text(std::to_string(seleccion + 1));
            } else {
                const std::string indicador_pestana = std::to_string(seleccion + 1) + "/" +
                    std::to_string(opciones.size());
                if (ancho < 7) {
                    menu = text(indicador_pestana);
                } else {
                    const auto indice_visible = static_cast<std::size_t>(std::clamp(seleccion, 0,
                        static_cast<int>(opciones.size()) - 1));
                    menu = text(ancho < 12
                        ? opciones[indice_visible].substr(0, 1) + indicador_pestana + "<>"
                        : opciones[indice_visible] + " " + indicador_pestana + "  <>");
                }
            }
        } else {
            menu = menu_principal->Render();
        }
        return vbox({menu, contenido->Render()});
    });

    auto aplicacion = App::TerminalOutput().Fullscreen();
    aplicacion.Loop(componente);

    return 0;
}
