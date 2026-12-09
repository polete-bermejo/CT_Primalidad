/**
 * @file CarmichaelText.h
 * @brief Formatea resultados y mensajes de progreso del análisis de Carmichael.
 *
 * Mantiene la construcción del texto explicativo fuera de la pantalla y del
 * componente de animación.
 */
#ifndef PRIMOS_CARMICHAELTEXT_H
#define PRIMOS_CARMICHAELTEXT_H

#include "../../algorithms/Carmichael.h"

#include <string>

/**
 * Construye la explicación final a partir de la clasificación y de las bases que hacen fallar la prueba.
 * @param analisis Análisis terminado que se desea describir.
 * @return Mensaje explicativo en español.
 */
std::string TextoResultadoCarmichael(const AnalisisCarmichael& analisis);

/**
 * Describe la última base procesada y el avance acumulado.
 * @param analisis Estado de análisis con el último resto calculado.
 * @return Mensaje de progreso con el resto obtenido en la prueba de Fermat.
 */
std::string TextoProgresoCarmichael(const AnalisisCarmichael& analisis);

/**
 * Representa un porcentaje con una cifra decimal y sin depender de la locale.
 * @param valor Valor porcentual que se formatea.
 * @return Texto decimal con un decimal.
 */
std::string FormatearPorcentajeCarmichael(double valor);

#endif
