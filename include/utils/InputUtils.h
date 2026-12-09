/**
 * @file InputUtils.h
 * @brief Conversión estricta de enteros sin signo introducidos como texto.
 */
#ifndef PRIMOS_INPUTUTILS_H
#define PRIMOS_INPUTUTILS_H

#include <string>

/**
 * Convierte texto decimal estricto en un entero sin signo.
 * No admite espacios, signos ni caracteres sobrantes.
 * @param texto Cadena que debe representar por completo un unsigned int decimal.
 * @param numero Solo se modifica si la conversión tiene éxito.
 * @return true si la entrada es válida y representable.
 */
bool ConvertirAEnteroSinSigno(const std::string& texto, unsigned int& numero);

#endif //PRIMOS_INPUTUTILS_H
