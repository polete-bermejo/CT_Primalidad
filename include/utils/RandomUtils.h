/**
 * @file RandomUtils.h
 * @brief Declara la generación de enteros aleatorios con los dos extremos incluidos.
 */
#ifndef PRIMOS_RANDOMUTILS_H
#define PRIMOS_RANDOMUTILS_H

/**
 * Genera un entero aleatorio dentro del rango indicado, incluyendo ambos extremos.
 * Cada entero del rango tiene la misma probabilidad de salir.
 * Usa un motor pseudoaleatorio, no apto para generación criptográfica.
 * @param minimo Extremo inferior del intervalo.
 * @param maximo Extremo superior del intervalo.
 * @return Entero aleatorio entre ambos extremos, ambos incluidos.
 * @throws std::invalid_argument si minimo es mayor que maximo.
 */
unsigned int EnteroAleatorio(unsigned int minimo, unsigned int maximo);

#endif
