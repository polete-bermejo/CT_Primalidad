/**
 * @file Eratosthenes.cpp
 * @brief Implementa la criba clásica y su variante reanudable por múltiplos.
 *
 * La versión completa reutiliza la misma máquina de estados que consume la UI.
 */
#include "../../include/algorithms/Eratosthenes.h"
#include <vector>
#include <stdexcept>
#include <limits>
#include <algorithm>
#include <string>

namespace {
constexpr unsigned int limite_maximo = limite_maximo_criba;

/**
 * Comprueba que el límite respeta el coste y el tipo de salida de la criba.
 * @param limite Mayor valor que se incluirá.
 * @throws std::invalid_argument si supera el máximo admitido.
 */
void ValidarLimite(unsigned int limite) {
    if (limite > limite_maximo || limite > static_cast<unsigned int>(std::numeric_limits<int>::max())) {
        throw std::invalid_argument("El límite de Eratóstenes debe estar entre 0 y " +
                                    std::to_string(limite_maximo) + ".");
    }
}
}

/**
 * Devuelve los primos del intervalo [2, limite] en orden ascendente.
 *
 * Ejecuta la misma secuencia de pasos que la versión progresiva; así se
 * mantiene una sola implementación de las reglas de marcado.
 *
 * @param limite Extremo superior inclusivo; se admite desde 0 hasta 10 000.
 * @return Lista de primos; queda vacía si limite es menor que 2.
 * @throws std::invalid_argument si limite supera el máximo admitido.
 */
std::vector<int> CribaEratostenes(const unsigned int limite) {
    ProgresoCribaEratostenes progreso;
    IniciarCribaEratostenes(progreso, limite);
    while (!progreso.terminada) AvanzarCribaEratostenes(progreso);
    return ObtenerPrimosCriba(progreso);
}

/**
 * Reinicia el estado y prepara una criba que podrá avanzarse paso a paso.
 *
 * La tabla empieza sin compuestos marcados y el 1 se excluye explícitamente,
 * ya que no es primo. El 0 se reserva como índice, pero no se consulta.
 *
 * @param progreso Estado que se reemplazará por la nueva criba.
 * @param limite Extremo superior inclusivo; se admite desde 0 hasta 10 000.
 * @throws std::invalid_argument si limite supera el máximo admitido.
 */
void IniciarCribaEratostenes(ProgresoCribaEratostenes& progreso, unsigned int limite) {
    ValidarLimite(limite);
    // El índice cero nunca se consulta como candidato y el uno se marca como no primo.
    progreso.limite = limite;
    progreso.compuesto.assign(limite + 1, false);
    progreso.primo_actual = 2;
    progreso.multiplo_actual = 0;
    progreso.terminada = false;
    if (limite >= 1) progreso.compuesto[1] = true;
}

/**
 * Marca un múltiplo del primo actual y deja el estado listo para el siguiente paso.
 *
 * Si no quedan múltiplos del primo, busca el siguiente candidato sin marcar.
 * La criba termina cuando ese candidato supera la raíz del límite, pues todo
 * compuesto hasta el límite tiene al menos un factor no mayor que esa raíz.
 *
 * @param progreso Estado previamente inicializado con IniciarCribaEratostenes.
 * @return Datos del múltiplo marcado. Devuelve un paso con terminada=true y
 *         primo=multiplo=0 cuando ya no queda trabajo.
 */
PasoCribaEratostenes AvanzarCribaEratostenes(ProgresoCribaEratostenes& progreso) {
    if (progreso.terminada) return {0, 0, false, true};

    // No hace falta buscar divisores mayores que la raíz: todo compuesto tiene
    // al menos un factor no mayor que ella.
    while (progreso.primo_actual <= progreso.limite / progreso.primo_actual &&
           progreso.compuesto[progreso.primo_actual]) {
        ++progreso.primo_actual;
    }
    if (progreso.primo_actual > progreso.limite / progreso.primo_actual) {
        progreso.terminada = true;
        return {0, 0, false, true};
    }

    const bool cambio_primo = progreso.multiplo_actual == 0;
    if (cambio_primo) {
        // Los múltiplos menores que p² ya se marcaron con factores primos menores.
        progreso.multiplo_actual = progreso.primo_actual * progreso.primo_actual;
    }

    const unsigned int primo = progreso.primo_actual;
    const unsigned int marcado = progreso.multiplo_actual;
    progreso.compuesto[marcado] = true;
    // Comprueba antes de sumar para no desbordar cuando el siguiente múltiplo excedería el límite.
    if (progreso.limite - marcado < primo) {
        progreso.multiplo_actual = 0;
        ++progreso.primo_actual;
    } else {
        progreso.multiplo_actual += primo;
    }
    return {primo, marcado, cambio_primo, false};
}

/**
 * Extrae los valores que aún no están marcados como compuestos.
 *
 * En un estado parcial, la lista puede contener compuestos cuyos factores
 * todavía no se han procesado; para obtener el resultado definitivo, primero
 * se debe avanzar hasta que progreso.terminada sea true.
 *
 * @param progreso Estado actual de la criba.
 * @return Valores no marcados entre 2 y progreso.limite, en orden ascendente.
 */
std::vector<int> ObtenerPrimosCriba(const ProgresoCribaEratostenes& progreso) {
    std::vector<int> primos;
    // En una criba progresiva se devuelven los no marcados hasta el estado actual.
    for (unsigned int numero = 2; numero <= progreso.limite; ++numero) {
        if (!progreso.compuesto[numero]) primos.push_back(static_cast<int>(numero));
    }
    return primos;
}
