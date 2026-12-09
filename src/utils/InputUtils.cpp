/**
 * @file InputUtils.cpp
 * @brief Implementa la conversión decimal estricta de entradas numéricas.
 *
 * La conversión exige consumir toda la cadena y no modifica el resultado de
 * salida cuando el texto está vacío, es inválido o excede el tipo.
 */
#include "../../include/utils/InputUtils.h"
#include <charconv>
#include <system_error>

/**
 * Convierte una entrada decimal completa en un unsigned int.
 * @param texto Cadena que debe contener únicamente un entero decimal completo.
 * @param numero Solo se actualiza cuando la conversión tiene éxito.
 * @return true si el valor cabe en unsigned int; false en cualquier otro caso.
 */
bool ConvertirAEnteroSinSigno(const std::string& texto, unsigned int& numero) {
    if (texto.empty()) return false;
    unsigned int valor;
    auto [ptr, ec] = std::from_chars(
        texto.data(),
        texto.data() + texto.size(),
        valor
    );
    if (ec != std::errc{} || ptr != texto.data() + texto.size()) return false;
    numero = valor;
    return true;
}
