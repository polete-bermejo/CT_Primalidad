/**
 * @file RandomUtils.cpp
 * @brief Genera enteros uniformes con un motor de números pseudoaleatorios por hilo.
 */
#include "../../include/utils/RandomUtils.h"

#include <random>
#include <stdexcept>

/**
 * Devuelve un entero del rango indicado; todos tienen la misma probabilidad de salir.
 *
 * El motor pseudoaleatorio se conserva por hilo para reutilizar su estado;
 * esta función no está diseñada para usos criptográficos.
 *
 * @param minimo Extremo inferior del intervalo.
 * @param maximo Extremo superior del intervalo.
 * @return Muestra uniforme en [minimo, maximo].
 * @throws std::invalid_argument si minimo es mayor que maximo.
 */
unsigned int EnteroAleatorio(unsigned int minimo, unsigned int maximo) {
    if (minimo > maximo) throw std::invalid_argument("El rango aleatorio no es válido.");
    // Se reutiliza un generador por hilo para no inicializarlo en cada llamada.
    static thread_local std::mt19937 generador(std::random_device{}());
    return std::uniform_int_distribution<unsigned int>(minimo, maximo)(generador);
}
