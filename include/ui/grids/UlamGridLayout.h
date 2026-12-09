/**
 * @file UlamGridLayout.h
 * @brief Cálculo de zonas visibles y navegación de la espiral de Ulam.
 *
 * Separa las reglas de espacio y paginación de la representación de celdas.
 */
#ifndef PRIMOS_ULAMGRIDLAYOUT_H
#define PRIMOS_ULAMGRIDLAYOUT_H

#include "UlamGrid.h"

#include "ftxui/component/event.hpp"
#include "ftxui/screen/terminal.hpp"

/** Geometría de la zona visible y su posición dentro del mosaico de páginas. */
struct DisenoPaginaUlam {
    unsigned int celdas;            ///< Celdas por lado de la zona visible.
    unsigned int ancho_celda;       ///< Columnas necesarias para mostrar el número de cada celda.
    unsigned int paginas_por_eje;   ///< Cantidad de zonas en cada dirección.
    unsigned int paginas_totales;  ///< Total de zonas en la cuadrícula.
    unsigned int x;                 ///< Columna de la zona actual.
    unsigned int y;                 ///< Fila de la zona actual.
};

/**
 * Calcula la zona visible según las dimensiones actuales del terminal.
 * @param estado Datos de la espiral y tamaño completo de la cuadrícula.
 * @param terminal Dimensiones usadas para calcular la capacidad.
 * @return Capacidad por lado, cantidad de zonas y coordenadas de la página actual.
 */
DisenoPaginaUlam ObtenerDisenoPaginaUlam(
    const EstadoCuadriculaUlam& estado,
    ftxui::Dimensions terminal);

/**
 * Actualiza la página según flechas o PageUp/PageDown.
 * @param estado Estado de navegación que puede modificarse.
 * @param evento Evento recibido del componente.
 * @return true si el evento cambió la página; false si no se pudo consumir.
 */
bool NavegarPaginaUlam(EstadoCuadriculaUlam& estado, ftxui::Event evento);

#endif
