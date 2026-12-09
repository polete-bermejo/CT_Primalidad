/**
 * @file ScreenLayout.h
 * @brief Funciones para organizar las pantallas y calcular el espacio disponible.
 *
 * La distribución estándar organiza teoría, entrada y desarrollo; las
 * métricas permiten a las vistas internas reservar filas de forma coherente.
 */
#ifndef PRIMOS_SCREENLAYOUT_H
#define PRIMOS_SCREENLAYOUT_H

#include <string>
#include <memory>
#include "ftxui/component/component.hpp"
#include "ftxui/screen/terminal.hpp"

/**
 * Devuelve el estilo horizontal compartido por el menú principal y las secciones.
 * @return Opciones FTXUI con colores coherentes para la pestaña activa y enfocada.
 */
ftxui::MenuOption OpcionesMenuHorizontal();

/**
 * Construye una pantalla uniforme con pestañas de teoría, entrada y desarrollo.
 * El resultado se muestra al pie del desarrollo.
 * @param titulo Título principal de la pantalla.
 * @param descripcion Resumen del algoritmo o herramienta.
 * @param entradas Componente con los campos y acciones de entrada.
 * @param explicacion Componente con el fundamento teórico.
 * @param desarrollo Componente de visualización o animación.
 * @param resultado Componente que muestra el resultado actual al pie del desarrollo.
 * @param seccion_actual Índice compartido de sección seleccionada; si es nulo,
 *        la pantalla crea y administra uno propio.
 * @return Componente FTXUI con la cabecera y la navegación de secciones.
 */
ftxui::Component DisenoPantalla(
    const std::string& titulo,
    const std::string& descripcion,
    ftxui::Component entradas,
    ftxui::Component explicacion,
    ftxui::Component desarrollo,
    ftxui::Component resultado,
    std::shared_ptr<int> seccion_actual = nullptr
);

/**
 * Indica si las dimensiones requieren una disposición compacta.
 * La interfaz se considera compacta si el terminal mide menos de 90 columnas
 * o menos de 18 filas.
 * @param terminal Dimensiones actuales del terminal.
 * @return true si se cumple cualquiera de los dos límites.
 */
bool PantallaCompacta(ftxui::Dimensions terminal);

/**
 * Indica si las vistas deben usar su distribución más reducida.
 * @param terminal Dimensiones actuales del terminal.
 * @return true si es compacta o el alto es menor que 60 filas.
 */
bool PantallaReducida(ftxui::Dimensions terminal);

/**
 * Indica si las dimensiones permiten dibujar el borde exterior.
 * @param terminal Dimensiones actuales del terminal.
 * @return true desde 24 columnas y 9 filas.
 */
bool BordePantallaVisible(ftxui::Dimensions terminal);

/**
 * Devuelve el ancho interior disponible después de descontar el borde.
 * @param terminal Dimensiones actuales del terminal.
 * @return Ancho útil en columnas, con un mínimo de una.
 */
int AnchoContenidoPantalla(ftxui::Dimensions terminal);

/**
 * Estima las filas reservadas para el resultado en línea.
 * @param terminal Dimensiones actuales del terminal.
 * @return Valor entre 3 y 7 filas.
 */
int FilasResultadoEnLinea(ftxui::Dimensions terminal);

/**
 * Estima las filas ocupadas por elementos compartidos de la pantalla.
 * Incluye borde, cabecera, descripción cuando corresponde y resultado.
 * @param terminal Dimensiones actuales del terminal.
 * @return Filas que las vistas deben descontar de su área de contenido.
 */
int FilasChromeComun(ftxui::Dimensions terminal);

#endif //PRIMOS_SCREENLAYOUT_H
