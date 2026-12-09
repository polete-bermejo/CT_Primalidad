/**
 * @file Carmichael.cpp
 * @brief Prepara, avanza y clasifica la comprobación completa de Carmichael.
 *
 * Cada avance prueba una base que no comparte divisores con el número salvo 1.
 * Se conserva la primera base que haga fallar la prueba para poder explicarlo.
 */
#include "../../include/algorithms/Carmichael.h"

#include "../../include/algorithms/NumberTheory.h"

#include <numeric>

namespace {

/**
 * Busca un divisor de n hasta su raíz cuadrada y actualiza la clasificación.
 *
 * Al recorrer los candidatos en orden ascendente, el primer divisor encontrado
 * es primo. Se deja factor_primo en cero cuando no aparece ningún divisor.
 *
 * @pre analisis.numero debe ser mayor o igual que 2.
 */
void BuscarFactorPrimo(AnalisisCarmichael& analisis) {
    if (analisis.numero > 2 && analisis.numero % 2 == 0) {
        analisis.factor_primo = 2;
    } else {
        // Esta forma de la condición evita desbordar al calcular factor * factor.
        for (unsigned int factor = 3; factor <= analisis.numero / factor; factor += 2) {
            if (analisis.numero % factor == 0) {
                analisis.factor_primo = factor;
                break;
            }
        }
    }
    analisis.es_primo = analisis.factor_primo == 0;
}
}

/**
 * Reinicia los datos y reúne todas las bases válidas para el test de Fermat.
 *
 * Se prueban los números desde 2 hasta numero - 1. Se omiten los que comparten
 * un divisor con numero aparte del 1, porque Fermat solo se aplica a esas bases.
 *
 * @param analisis Estado que se reemplaza por uno nuevo.
 * @param numero Número que se analizará; debe ser mayor o igual que 2.
 */
void PrepararAnalisisCarmichael(AnalisisCarmichael& analisis, unsigned int numero) {
    analisis = {};
    analisis.numero = numero;
    BuscarFactorPrimo(analisis);
    for (unsigned int base = 2; base < numero; ++base) {
        if (std::gcd(base, numero) == 1) analisis.bases_coprimas.push_back(base);
    }
}

/**
 * Evalúa una base y acumula el resultado en el estado del análisis.
 *
 * Una base supera la prueba si base^(numero - 1), al dividirlo entre numero,
 * deja resto 1. Se guarda la primera base cuyo resto sea distinto.
 *
 * @param analisis Estado preparado mediante PrepararAnalisisCarmichael.
 * @return true si se procesó una base; false si no quedaban bases. En ese caso
 *         también marca el análisis como terminado.
 */
bool AvanzarAnalisisCarmichael(AnalisisCarmichael& analisis) {
    if (analisis.terminado) return false;
    if (analisis.indice_base >= analisis.bases_coprimas.size()) {
        analisis.terminado = true;
        return false;
    }

    // Consumir el índice aquí garantiza que cada llamada procese una base distinta.
    const unsigned int base = analisis.bases_coprimas[analisis.indice_base++];
    const unsigned int resto = PotenciaModular(base, analisis.numero - 1, analisis.numero);
    analisis.base_actual = base;
    analisis.ultimo_resto = resto;
    if (resto == 1) {
        ++analisis.bases_superadas;
    } else {
        ++analisis.bases_fallidas;
        if (analisis.base_testigo == 0) {
            // Conservar solo el primero basta para explicar por qué no es Carmichael.
            analisis.base_testigo = base;
            analisis.resto_testigo = resto;
        }
    }
    return true;
}

/**
 * Decide si la comprobación completa cumple la definición de número de Carmichael.
 *
 * El número debe ser compuesto y todas sus bases válidas deben haber dejado
 * resto 1. La comprobación debe haber terminado para no clasificar un resultado
 * parcial como Carmichael.
 *
 * @param analisis Estado que se quiere clasificar.
 * @return true si se comprobaron todas las bases válidas y todas dieron resto 1.
 */
bool EsNumeroCarmichael(const AnalisisCarmichael& analisis) {
    // 561 es el menor número de Carmichael; los menores no pueden pertenecer a esta categoría.
    return analisis.terminado &&
           analisis.numero >= 561 &&
           !analisis.es_primo &&
           !analisis.bases_coprimas.empty() &&
           analisis.bases_fallidas == 0;
}
