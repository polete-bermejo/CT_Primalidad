/**
 * @file RandomBaseControl.cpp
 * @brief Implementa la casilla compartida para activar una base aleatoria.
 */
#include "../../../include/ui/common/RandomBaseControl.h"

#include "ftxui/component/component.hpp"

using namespace ftxui;

namespace {
constexpr char texto_base_aleatoria[] = "Base aleatoria";
}

/**
 * Crea la casilla compartida para elegir una base aleatoria.
 * @param aleatoria Estado enlazado que Checkbox consulta y modifica.
 * @return Casilla FTXUI con su etiqueta común.
 */
Component ControlBaseAleatoria(bool* aleatoria) {
    return Checkbox(texto_base_aleatoria, aleatoria);
}
