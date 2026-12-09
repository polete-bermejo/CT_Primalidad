/**
 * @file Fermat.cpp
 * @brief Ejecuta una ronda del test de Fermat y guarda sus pasos explicativos.
 *
 * Los pasos explican cómo se calcula la potencia y su resto.
 */
#include "../../include/algorithms/Fermat.h"
#include "../../include/algorithms/NumberTheory.h"
#include "../../include/utils/RandomUtils.h"

#include <numeric>
#include <stdexcept>
#include <string>

/**
 * Ejecuta una ronda del test y guarda los pasos que explican el cálculo.
 *
 * La base aleatoria no comparte divisores con n salvo el 1; esta condición es
 * necesaria para usar la regla de Fermat.
 *
 * @param n Número que se comprueba; la ronda admite hasta 10 000.
 * @param base Base manual o, en modo aleatorio, destino de la base elegida.
 * @param pasos Se reemplaza por los pasos de esta ejecución.
 * @param base_aleatoria Si es true, elige una base coprima aleatoria.
 * @return true si n=2 o si la base satisface a^(n-1) ≡ 1 (mod n); no demuestra
 *         que n sea primo.
 * @throws std::invalid_argument si n supera 10 000 o la base manual no es válida.
 */
bool Fermat(unsigned int n, unsigned int& base, std::vector<PasoExplicativo>& pasos, bool base_aleatoria) {
    constexpr unsigned int limite = limite_pruebas_primalidad;
    pasos.clear();
    if (n > limite)
        throw std::invalid_argument("El test de Fermat está limitado a n ≤ " + std::to_string(limite) + ".");

    pasos.push_back({"Comprobando el número n = " + std::to_string(n), TipoPaso::Texto});
    // 2 y 3 son primos. Para 3 solo se puede usar la base 2.
    if (n < 2) return false;
    if (n == 2) return true;
    if (n == 3) {
        if (base_aleatoria) base = 2;
        else if (base != 2) throw std::invalid_argument("Para n = 3, la única base válida es 2.");
        pasos.push_back({"El número 3 es primo; se usa la única base válida 2.", TipoPaso::Texto});
        return true;
    }

    // Elegimos una base que no comparta divisores con n.
    if (base_aleatoria) {
        do { base = EnteroAleatorio(2, n - 1); }
        while (std::gcd(base, n) != 1);
    } else {
        if (base < 2 || base >= n)
            throw std::invalid_argument("La base debe estar entre 2 y n - 1.");
        if (std::gcd(base, n) != 1) {
            pasos.push_back({"La base y el número tienen un divisor común.", TipoPaso::Texto});
            return false;
        }
    }

    pasos.push_back({"Base utilizada: " + std::to_string(base), TipoPaso::Encabezado});
    const unsigned int resultado = PotenciaModular(base, n - 1, n, pasos);
    pasos.push_back({std::to_string(base) + "^" + std::to_string(n - 1) + " mod " +
                     std::to_string(n) + " = " + std::to_string(resultado),
                     TipoPaso::Calculo});
    return resultado == 1;
}
