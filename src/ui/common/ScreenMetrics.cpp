/**
 * @file ScreenMetrics.cpp
 * @brief Centraliza el cálculo de las filas que ocupan los elementos fijos de pantalla.
 *
 * Los gráficos, las explicaciones y las animaciones usan estos datos para saber
 * cuánto espacio les queda debajo de la cabecera y el resultado.
 */
#include "../../../include/ui/common/ScreenLayout.h"

#include <algorithm>

using namespace ftxui;

/**
 * Decide si conviene reducir etiquetas y contenido de la interfaz.
 * @param terminal Dimensiones actuales del terminal.
 * @return true si falta ancho (menos de 90 columnas) o altura (menos de 18 filas).
 */
bool PantallaCompacta(Dimensions terminal) {
    // La interfaz compacta evita textos extensos cuando falta ancho o altura.
    return terminal.dimx < 90 || terminal.dimy < 18;
}

bool PantallaReducida(Dimensions terminal) {
    // Las vistas de desarrollo necesitan más margen vertical que el resto de
    // la interfaz: la cabecera y el resultado reducen mucho el área útil.
    return PantallaCompacta(terminal) || terminal.dimy < 60;
}

bool BordePantallaVisible(Dimensions terminal) {
    return terminal.dimx >= 24 && terminal.dimy >= 9;
}

int AnchoContenidoPantalla(Dimensions terminal) {
    return std::max(1, terminal.dimx - (BordePantallaVisible(terminal) ? 4 : 0));
}

/**
 * Calcula el alto reservado al resultado según el alto del terminal.
 * @param terminal Dimensiones actuales del terminal.
 * @return Una reserva de entre 3 y 7 filas.
 */
int FilasResultadoEnLinea(Dimensions terminal) {
    // Se reserva un mínimo para mensajes cortos y se limita el máximo para no desplazar el desarrollo.
    return std::clamp(terminal.dimy / 5, 3, 7);
}

/**
 * Calcula el espacio vertical que ocupan los elementos comunes de pantalla.
 * @param terminal Dimensiones actuales del terminal.
 * @return Filas ocupadas por la cabecera, el borde, la descripción y el resultado.
 */
int FilasChromeComun(Dimensions terminal) {
    // Cuenta cabecera, márgenes y resultado para que las vistas calculen su espacio restante.
    const bool borde = BordePantallaVisible(terminal);
    return 2 + (borde ? 2 : 0) +
        (terminal.dimy >= 10 ? 1 : 0) +
        (terminal.dimy >= 20 && terminal.dimx >= 90 ? 5 : 0) +
        FilasResultadoEnLinea(terminal);
}
