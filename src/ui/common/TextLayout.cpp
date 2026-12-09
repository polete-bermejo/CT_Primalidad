/**
 * @file TextLayout.cpp
 * @brief Divide párrafos por ancho de pantalla sin cortar caracteres UTF-8.
 *
 * Se usa el ancho visible medido por FTXUI, no el número de bytes de la cadena.
 */
#include "../../../include/ui/common/TextLayout.h"

#include <algorithm>
#include <iterator>
#include <sstream>
#include <utility>

#include "ftxui/screen/string.hpp"

namespace {
/**
 * Ajusta una línea de texto sin exceder el ancho visible.
 * Reduce los espacios repetidos a uno y divide las palabras que no caben en una línea.
 * @param parrafo Línea de entrada sin el salto final.
 * @param ancho Ancho visible máximo.
 * @return Líneas ajustadas; devuelve una línea vacía si no hay contenido.
 */
std::vector<std::string> AjustarParrafo(const std::string& parrafo, std::size_t ancho) {
    std::istringstream palabras(parrafo);
    std::vector<std::string> lineas;
    std::string palabra;
    std::string linea;
    std::size_t ancho_linea = 0;
    while (palabras >> palabra) {
        const auto ancho_palabra = static_cast<std::size_t>(ftxui::string_width(palabra));
        if (!linea.empty() && ancho_linea + 1 + ancho_palabra > ancho) {
            lineas.push_back(std::move(linea));
            linea.clear();
            ancho_linea = 0;
        }
        if (!linea.empty()) {
            linea += ' ';
            ++ancho_linea;
        }
        if (ancho_linea <= ancho && ancho_palabra <= ancho - ancho_linea) {
            linea += palabra;
            ancho_linea += ancho_palabra;
            continue;
        }
        for (const auto& glifo : ftxui::Utf8ToGlyphs(palabra)) {
            const auto ancho_glifo = static_cast<std::size_t>(ftxui::string_width(glifo));
            if (!linea.empty() && ancho_linea + ancho_glifo > ancho) {
                lineas.push_back(std::move(linea));
                linea.clear();
                ancho_linea = 0;
            }
            linea += glifo;
            ancho_linea += ancho_glifo;
        }
    }
    if (!linea.empty()) lineas.push_back(std::move(linea));
    if (lineas.empty()) lineas.emplace_back();
    return lineas;
}
}

/**
 * Ajusta el texto por líneas explícitas y mide el ancho con FTXUI.
 * Las palabras largas se dividen en glifos reconocidos por FTXUI.
 * @param texto Texto de entrada; los saltos de línea separan párrafos.
 * @param ancho Ancho visible máximo; si es menor que una columna, se usa una.
 * @return Líneas ajustadas en el mismo orden que el texto original.
 */
std::vector<std::string> AjustarTexto(const std::string& texto, std::size_t ancho) {
    ancho = std::max<std::size_t>(1, ancho);
    std::vector<std::string> lineas;
    std::istringstream parrafos(texto);
    std::string parrafo;
    while (std::getline(parrafos, parrafo)) {
        auto lineas_parrafo = AjustarParrafo(parrafo, ancho);
        lineas.insert(lineas.end(),
                      std::make_move_iterator(lineas_parrafo.begin()),
                      std::make_move_iterator(lineas_parrafo.end()));
    }
    if (lineas.empty()) lineas.emplace_back();
    return lineas;
}

std::vector<std::string> AjustarParrafos(
    const std::vector<std::string>& parrafos,
    std::size_t ancho) {
    std::vector<std::string> lineas;
    for (std::size_t indice = 0; indice < parrafos.size(); ++indice) {
        if (indice > 0) lineas.emplace_back();
        auto ajustadas = AjustarTexto(parrafos[indice], ancho);
        lineas.insert(lineas.end(),
                      std::make_move_iterator(ajustadas.begin()),
                      std::make_move_iterator(ajustadas.end()));
    }
    return lineas;
}

PaginasTexto PaginarLineas(const std::vector<std::string>& lineas, std::size_t alto) {
    alto = std::max<std::size_t>(1, alto);
    PaginasTexto paginas;
    if (lineas.empty()) return {std::vector<std::string>{}};

    for (std::size_t inicio = 0; inicio < lineas.size(); inicio += alto) {
        const auto fin = std::min(lineas.size(), inicio + alto);
        paginas.emplace_back(
            lineas.begin() + static_cast<std::ptrdiff_t>(inicio),
            lineas.begin() + static_cast<std::ptrdiff_t>(fin));
    }
    return paginas;
}
