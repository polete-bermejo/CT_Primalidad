/**
 * @file Eratosthenes.h
 * @brief Funciones para usar la criba de Eratóstenes de una vez o paso a paso.
 *
 * ProgresoCribaEratostenes conserva suficiente estado para reanudar la criba
 * marcando un múltiplo por llamada.
 */
#ifndef PRIMOS_ERATOSTENES_H
#define PRIMOS_ERATOSTENES_H

#include <vector>

/** Límite inclusivo máximo admitido por las funciones de la criba. */
inline constexpr unsigned int limite_maximo_criba = 10'000;

/**
 * Estado necesario para avanzar una criba de Eratóstenes un múltiplo cada vez.
 * Los múltiplos pendientes del primo_actual se recorren desde multiplo_actual.
 */
struct ProgresoCribaEratostenes {
    unsigned int limite = 0;                 ///< Mayor número que se incluye en la criba.
    std::vector<bool> compuesto;             ///< Marca los índices que ya se sabe que no son primos.
    unsigned int primo_actual = 2;           ///< Primo cuyos múltiplos se están procesando.
    unsigned int multiplo_actual = 0;        ///< Siguiente múltiplo; cero indica que comienza otro primo.
    bool terminada = false;                  ///< Señala que no quedan factores hasta la raíz del límite.
};

/** Resultado de marcar un múltiplo o detectar que la criba terminó. */
struct PasoCribaEratostenes {
    unsigned int primo = 0;          ///< Primo asociado al múltiplo marcado; cero al terminar.
    unsigned int multiplo = 0;       ///< Compuesto recién marcado; cero al terminar.
    bool cambio_primo = false;       ///< Indica que este paso inicia el marcado de otro primo.
    bool terminada = false;          ///< Indica que la criba ya no tiene más múltiplos por marcar.
};

/**
 * Encuentra todos los números primos menores o iguales que el límite.
 *
 * @param limite Límite superior de la búsqueda.
 * @return Lista ordenada de primos entre 2 y limite; vacía si el límite es menor que 2.
 * @throws std::invalid_argument si el límite supera el máximo permitido.
 */
std::vector<int> CribaEratostenes(unsigned int limite);

/**
 * Inicializa el estado de una criba que se ejecutará progresivamente.
 * @param progreso Estado que se reinicializará.
 * @param limite Extremo superior inclusivo; admite valores entre 0 y 10 000.
 * @throws std::invalid_argument si el límite supera el máximo permitido.
 */
void IniciarCribaEratostenes(ProgresoCribaEratostenes& progreso, unsigned int limite);

/**
 * Marca un múltiplo del primo actual o informa que la criba terminó.
 * Llamar repetidamente hasta recibir terminada=true completa el algoritmo.
 * @param progreso Estado previamente inicializado.
 * @return Primo y múltiplo procesados, o ceros si no queda trabajo.
 */
PasoCribaEratostenes AvanzarCribaEratostenes(ProgresoCribaEratostenes& progreso);

/**
 * Extrae los números que siguen sin marcar en el estado actual de la criba.
 * En un estado parcial, algunos compuestos todavía podrían no haberse marcado.
 * @param progreso Estado de la criba.
 * @return Valores no marcados entre 2 y el límite, en orden ascendente.
 */
std::vector<int> ObtenerPrimosCriba(const ProgresoCribaEratostenes& progreso);

#endif //PRIMOS_ERATOSTENES_H
