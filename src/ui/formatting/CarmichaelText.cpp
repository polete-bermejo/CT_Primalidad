/**
 * @file CarmichaelText.cpp
 * @brief Convierte el estado de análisis de Carmichael en explicaciones legibles.
 *
 * Incluye el caso primo, el caso Carmichael y la primera base que hace fallar la prueba;
 * los porcentajes se formatean con una cifra decimal.
 */
#include "../../../include/ui/formatting/CarmichaelText.h"

#include <format>

namespace {
constexpr char texto_sin_bases[] = "No hay bases en el rango 2..n-1 que probar.";
constexpr char texto_sin_superar[] = "No supera todas las bases coprimas probadas.";
}

/**
 * Resume la base examinada, el resultado de Fermat y el contador de progreso.
 * @param analisis Estado actualizado tras procesar una base.
 * @return Texto para mostrar junto con la animación.
 */
std::string TextoProgresoCarmichael(const AnalisisCarmichael& analisis) {
    // Se muestra el último resto junto al contador para que se vea el avance de la prueba.
    const bool supera = analisis.ultimo_resto == 1;
    return std::format(
        "Base {}{} Fermat. Progreso: {} de {} bases coprimas. {}^({}-1) mod {} = {}{}",
        analisis.base_actual,
        supera ? " supera" : " falla",
        analisis.indice_base,
        analisis.bases_coprimas.size(),
        analisis.base_actual,
        analisis.numero,
        analisis.numero,
        analisis.ultimo_resto,
        supera ? " = 1, supera." : " ≠ 1, falla.");
}

/**
 * Da formato fijo al porcentaje para que la configuración regional no cambie su escritura.
 * @param valor Porcentaje que se mostrará.
 * @return Número con una cifra decimal, sin símbolo de porcentaje.
 */
std::string FormatearPorcentajeCarmichael(double valor) {
    return std::format("{:.1f}", valor);
}

/**
 * Explica si el número es primo, de Carmichael o compuesto, e indica la primera
 * base que hace fallar la prueba cuando la hay.
 * @param analisis Resultado de probar las bases que no comparten divisores con n salvo 1.
 * @return Conclusión y proporción de bases que superaron Fermat.
 */
std::string TextoResultadoCarmichael(const AnalisisCarmichael& analisis) {
    // Solo se cuentan las bases que no comparten divisores con n salvo el 1; las demás no sirven para Fermat.
    const double porcentaje = analisis.bases_coprimas.empty() ? 0.0 :
        100.0 * analisis.bases_superadas / analisis.bases_coprimas.size();
    const auto porcentaje_formateado = FormatearPorcentajeCarmichael(porcentaje);

    if (analisis.es_primo) {
        const auto mensaje = std::format(
            "{} es primo, no de Carmichael: no es compuesto y no tiene divisores primos hasta su raíz cuadrada. ",
            analisis.numero);
        if (analisis.bases_coprimas.empty()) return mensaje + texto_sin_bases;
        return std::format(
            "{}Por el pequeño teorema de Fermat, pasan {} de {} bases coprimas ({}%).",
            mensaje,
            analisis.bases_superadas,
            analisis.bases_coprimas.size(),
            porcentaje_formateado);
    }

    // Para un compuesto, el divisor encontrado y su cociente dan una factorización explicativa.
    const auto factor = analisis.factor_primo;
    const auto otro_factor = analisis.numero / analisis.factor_primo;
    if (EsNumeroCarmichael(analisis)) {
        return std::format(
            "{} es compuesto ({} = {} × {}) y Fermat pasa para las {} de {} bases coprimas ({}%). "
            "Por definición, es de Carmichael.",
            analisis.numero,
            analisis.numero,
            factor,
            otro_factor,
            analisis.bases_superadas,
            analisis.bases_coprimas.size(),
            porcentaje_formateado);
    }

    const auto mensaje = std::format(
        "{} no es de Carmichael: es compuesto ({} = {} × {}). ",
        analisis.numero,
        analisis.numero,
        factor,
        otro_factor);
    if (analisis.base_testigo == 0) return mensaje + texto_sin_superar;

    return std::format(
        "{}Contraejemplo: con la base coprima {}, {}^({}-1) mod {} = {} ≠ 1. "
        "Solo pasan {} de {} bases coprimas ({}%).",
        mensaje,
        analisis.base_testigo,
        analisis.base_testigo,
        analisis.numero,
        analisis.numero,
        analisis.resto_testigo,
        analisis.bases_superadas,
        analisis.bases_coprimas.size(),
        porcentaje_formateado);
}
