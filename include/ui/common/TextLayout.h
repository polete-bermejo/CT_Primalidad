/**
 * @file TextLayout.h
 * @brief Declara el ajuste de texto UTF-8 según el ancho visible en terminal.
 */
#ifndef PRIMOS_TEXTLAYOUT_H
#define PRIMOS_TEXTLAYOUT_H

#include <cstddef>
#include <string>
#include <vector>

/** Líneas de texto agrupadas por página, en el orden en que deben mostrarse. */
using PaginasTexto = std::vector<std::vector<std::string>>;

/**
 * Ajusta texto UTF-8 a un máximo de columnas visibles.
 * Conserva los saltos de línea entre párrafos y divide palabras demasiado largas.
 * @param texto Texto que se ajustará.
 * @param ancho Ancho máximo, limitado a una columna como mínimo.
 * @return Líneas que caben en el ancho visible indicado.
 */
std::vector<std::string> AjustarTexto(const std::string& texto, std::size_t ancho);

/**
 * Ajusta párrafos separados y conserva una línea vacía entre ellos.
 * @param parrafos Textos en el orden en que deben mostrarse.
 * @param ancho Ancho visible máximo, limitado a una columna como mínimo.
 * @return Líneas ajustadas con un separador vacío entre párrafos.
 */
std::vector<std::string> AjustarParrafos(
    const std::vector<std::string>& parrafos,
    std::size_t ancho
);

/**
 * Divide líneas ya ajustadas en páginas de hasta `alto` líneas.
 * @param lineas Líneas en orden; pueden estar vacías.
 * @param alto Capacidad de cada página; se ajusta a un mínimo de una línea.
 * @return Páginas consecutivas; devuelve una página vacía si no hay líneas.
 */
PaginasTexto PaginarLineas(const std::vector<std::string>& lineas, std::size_t alto);

#endif
