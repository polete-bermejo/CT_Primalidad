/**
 * @file AnimationSpeed.h
 * @brief Convierte la velocidad elegida en intervalos y tamaños de lote.
 *
 * La curva compartida mantiene coherentes las animaciones de pasos y de
 * algoritmos progresivos.
 */
#ifndef PRIMOS_ANIMATIONSPEED_H
#define PRIMOS_ANIMATIONSPEED_H

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>

/** Parámetros temporales comunes para revelar pasos o procesar lotes animados. */
struct AjustesVelocidadAnimacion {
    std::chrono::milliseconds intervalo;         ///< Tiempo entre actualizaciones.
    unsigned int elementos_por_actualizacion;    ///< Elementos procesados en cada actualización.
};

/**
 * Calcula intervalo y tamaño de lote con la misma curva para todas las animaciones.
 * @param velocidad Preferencia del usuario; se limita al intervalo [1, 100].
 * @return Intervalo y cantidad de elementos por actualización. Hasta 70 el lote
 *         es de uno; después aumenta gradualmente hasta 10 000 en velocidad 100.
 */
inline AjustesVelocidadAnimacion CalcularVelocidadAnimacion(int velocidad) {
    static const std::array<AjustesVelocidadAnimacion, 100> ajustes_por_velocidad = [] {
        std::array<AjustesVelocidadAnimacion, 100> ajustes{};
        for (int valor = 1; valor <= 100; ++valor) {
            // Hasta 70 se acelera reduciendo el intervalo; por encima se procesan lotes mayores.
            const int velocidad_temporal = std::min(valor, 70);
            const double exponente = 3.0 - 1.52 * (velocidad_temporal - 1) / 69.0;
            const auto milisegundos = static_cast<long long>(std::round(std::pow(10.0, exponente)));
            const unsigned int lote = valor <= 70
                ? 1u
                : static_cast<unsigned int>(std::round(
                    std::pow(10000.0, static_cast<double>(valor - 70) / 30.0)));
            ajustes[static_cast<std::size_t>(valor - 1)] = {
                std::chrono::milliseconds(milisegundos), lote};
        }
        return ajustes;
    }();

    const int indice = std::clamp(velocidad, 1, 100) - 1;
    return ajustes_por_velocidad[static_cast<std::size_t>(indice)];
}

#endif
