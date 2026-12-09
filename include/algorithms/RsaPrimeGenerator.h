/**
 * @file RsaPrimeGenerator.h
 * @brief Contrato del generador educativo de primos probables de tamaño RSA.
 *
 * El resultado incluye el candidato y contadores de los filtros aplicados;
 * superar Miller-Rabin no equivale a una demostración matemática de primalidad.
 */
#ifndef PRIMOS_RSA_PRIME_GENERATOR_H
#define PRIMOS_RSA_PRIME_GENERATOR_H

#include <boost/multiprecision/cpp_int.hpp>

/**
 * Primo probable generado y resumen de cómo se filtraron los candidatos.
 * Los contadores separan los descartes rápidos de los rechazados por Miller-Rabin.
 */
struct PrimoRsaGenerado {
    boost::multiprecision::cpp_int primo;                    ///< Candidato que superó las pruebas probabilísticas.
    unsigned long long candidatos_probados = 0;              ///< Total de candidatos examinados.
    unsigned long long descartados_por_factor_pequeno = 0;   ///< Descartados antes de Miller-Rabin.
    unsigned long long descartados_por_miller_rabin = 0;     ///< Rechazados por las rondas probabilísticas.
};

/**
 * Genera un primo probable del tamaño indicado tras las rondas de Miller-Rabin.
 * No es una prueba determinista ni un generador criptográfico para producción.
 * @param bits Tamaño exacto solicitado, entre 16 y 4 096 bits.
 * @param rondas Cantidad de rondas probabilísticas, entre 1 y 64.
 * @return Candidato aceptado y métricas de los filtros aplicados.
 * @throws std::invalid_argument si bits o rondas están fuera de sus rangos permitidos.
 */
PrimoRsaGenerado GenerarPrimoTamanoRsa(unsigned int bits, unsigned int rondas = 16);

#endif
