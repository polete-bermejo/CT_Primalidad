/**
 * @file RsaPrimeGenerator.cpp
 * @brief Genera candidatos grandes y los filtra con factores pequeños y Miller-Rabin.
 *
 * La rutina devuelve un primo probable junto a métricas del filtrado; no es un
 * generador criptográfico para producción.
 */
#include "../../include/algorithms/RsaPrimeGenerator.h"

#include <boost/multiprecision/miller_rabin.hpp>
#include <array>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>

using boost::multiprecision::cpp_int;

/**
 * Construye un candidato aleatorio de longitud exacta y lo fuerza a ser impar.
 *
 * Se consumen bloques de la fuente por partes para admitir tamaños mayores
 * que el bloque de random_device.
 * @param bits Cantidad de bits solicitada; debe ser mayor que cero.
 * @param fuente Fuente de aleatoriedad compartida durante la generación.
 * @return Entero impar cuyo bit más significativo está activo.
 */
static cpp_int GenerarCandidato(unsigned int bits, std::random_device& fuente) {
    cpp_int candidato = 0;
    const unsigned int bits_por_bloque = std::numeric_limits<std::random_device::result_type>::digits;

    for (unsigned int bits_restantes = bits; bits_restantes > 0;) {
        const unsigned int bits_actuales =
            bits_restantes < bits_por_bloque ? bits_restantes : bits_por_bloque;
        auto bloque = fuente();
        if (bits_actuales < bits_por_bloque) {
            bloque &= (std::random_device::result_type{1} << bits_actuales) - 1;
        }
        candidato <<= bits_actuales;
        candidato |= bloque;
        bits_restantes -= bits_actuales;
    }
    candidato |= cpp_int(1) << (bits - 1);
    // El bit superior fija el tamaño solicitado y el inferior garantiza que el candidato sea impar.
    candidato |= 1;
    return candidato;
}

/**
 * Aplica el filtro rápido de divisibilidad por primos pequeños.
 * @param candidato Número impar que se quiere filtrar.
 * @return true si tiene como factor uno de los primos de la lista.
 */
static bool TieneFactorPequeno(const cpp_int& candidato) {
    constexpr std::array<unsigned int, 14> factores = {
        3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47
    };
    for (const auto factor : factores) {
        if (candidato % factor == 0) return true;
    }
    return false;
}

/**
 * Genera candidatos hasta que uno supera ambos filtros de primalidad.
 *
 * Los candidatos divisibles por primos pequeños se descartan antes de ejecutar
 * Miller-Rabin. El candidato devuelto es un primo probable, no una prueba
 * determinista; esta rutina está destinada a la demostración del proceso y no
 * a generar claves criptográficas de producción.
 *
 * @param bits Longitud exacta del candidato, entre 16 y 4 096 bits.
 * @param rondas Número de rondas de Miller-Rabin, entre 1 y 64.
 * @return Candidato aceptado y contadores de los candidatos y filtros.
 * @throws std::invalid_argument si bits o rondas están fuera de sus rangos.
 */
PrimoRsaGenerado GenerarPrimoTamanoRsa(unsigned int bits, unsigned int rondas) {
    constexpr unsigned int limite_maximo_bits = 4'096;
    if (bits < 16 || bits > limite_maximo_bits)
        throw std::invalid_argument("El tamaño debe estar entre 16 y " + std::to_string(limite_maximo_bits) + " bits.");
    if (rondas == 0 || rondas > 64) throw std::invalid_argument("Usa entre 1 y 64 rondas.");

    std::random_device rd;
    PrimoRsaGenerado resultado;
    for (;;) {
        ++resultado.candidatos_probados;
        cpp_int candidato = GenerarCandidato(bits, rd);
        if (TieneFactorPequeno(candidato)) {
            ++resultado.descartados_por_factor_pequeno;
            continue;
        }
        if (!boost::multiprecision::miller_rabin_test(candidato, rondas, rd)) {
            ++resultado.descartados_por_miller_rabin;
            continue;
        }
        resultado.primo = std::move(candidato);
        return resultado;
    }
}
