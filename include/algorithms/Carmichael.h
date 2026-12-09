/**
 * @file Carmichael.h
 * @brief Estado y operaciones para analizar progresivamente números de Carmichael.
 *
 * Las funciones permiten preparar el análisis, comprobar una base cada vez
 * y obtener la clasificación final para que la pantalla pueda mostrar el avance.
 */
#ifndef PRIMOS_CARMICHAEL_H
#define PRIMOS_CARMICHAEL_H

#include <cstddef>
#include <vector>

/**
 * Datos reunidos al comprobar todas las bases que no comparten divisores con
 * el número salvo el 1 (bases coprimas).
 * PrepararAnalisisCarmichael inicializa los datos y cada llamada a
 * AvanzarAnalisisCarmichael procesa como máximo una base.
 */
struct AnalisisCarmichael {
    unsigned int numero = 0;                       ///< Número que se está clasificando.
    std::vector<unsigned int> bases_coprimas;      ///< Bases válidas que se probarán, en orden ascendente.
    std::size_t indice_base = 0;                   ///< Siguiente base pendiente; también cuenta las ya revisadas.
    unsigned int base_actual = 0;                  ///< Base procesada más recientemente.
    unsigned int bases_superadas = 0;              ///< Bases cuyo resto de Fermat fue 1.
    unsigned int bases_fallidas = 0;               ///< Bases cuyo resto de Fermat no fue 1.
    unsigned int base_testigo = 0;                  ///< Primera base que hace fallar la prueba de Carmichael.
    unsigned int resto_testigo = 0;                 ///< Resto de dividir base_testigo^(numero-1) entre numero.
    unsigned int ultimo_resto = 0;                  ///< Resto de dividir base_actual^(numero-1) entre numero.
    unsigned int factor_primo = 0;                  ///< Primer divisor encontrado; cero si es primo.
    bool es_primo = false;                           ///< Resultado de la búsqueda de divisores.
    bool terminado = false;                          ///< Si ya no quedan bases por probar.
};

/**
 * Reinicia el análisis y reúne las bases válidas que se probarán.
 * @param analisis Estado que se inicializa.
 * @param numero Número que se analizará; precondición: debe ser mayor o igual que 2.
 */
void PrepararAnalisisCarmichael(AnalisisCarmichael& analisis, unsigned int numero);
/**
 * Procesa la siguiente base y actualiza los contadores y la primera base que
 * haga fallar la prueba.
 * @param analisis Estado inicializado previamente.
 * @return true si procesó una base; false si no quedaba trabajo y marcó el análisis terminado.
 */
bool AvanzarAnalisisCarmichael(AnalisisCarmichael& analisis);
/**
 * Comprueba que el número es compuesto y que todas las bases válidas dan resto 1
 * en la prueba de Fermat.
 * @param analisis Estado del análisis.
 * @return true solo cuando el análisis terminó y cumple la definición de Carmichael.
 */
bool EsNumeroCarmichael(const AnalisisCarmichael& analisis);

#endif
