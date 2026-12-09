/**
 * @file NumberTheory.cpp
 * @brief Implementa comprobación elemental de primalidad y potencia modular.
 *
 * Para calcular una potencia sin crear números enormes, el método va cuadrando
 * la base y reduciendo el exponente a la mitad. La variante explicativa muestra
 * las mismas operaciones y restos.
 */
#include "../../include/algorithms/NumberTheory.h"

#include <string>
#include <stdexcept>

namespace {
/** Producto sin reducir y resto modular de una multiplicación interna. */
struct ResultadoProductoModular {
    unsigned long long producto; ///< Producto exacto antes de aplicar el módulo.
    unsigned int resto;           ///< Resto del producto al dividir entre modulo.
};

/**
 * Comprueba que el divisor sea válido antes de calcular una potencia modular.
 * @param modulo Divisor del resto.
 * @throws std::invalid_argument si modulo es cero.
 */
void ValidarModulo(unsigned int modulo) {
    if (modulo == 0) {
        throw std::invalid_argument("El módulo debe ser mayor que cero.");
    }
}

/**
 * Multiplica operandos de hasta 32 bits y conserva el producto y su resto.
 * Ese límite permite guardar el producto exacto en unsigned long long.
 * @param izquierda Primer operando.
 * @param derecha Segundo operando.
 * @param modulo Divisor positivo.
 * @return Producto exacto y resto modular.
 */
ResultadoProductoModular MultiplicarModulo(
    unsigned long long izquierda,
    unsigned long long derecha,
    unsigned int modulo) {
    const unsigned long long producto = izquierda * derecha;
    return {producto, static_cast<unsigned int>(producto % modulo)};
}

/**
 * Calcula una potencia modular por cuadrados sucesivos.
 * Si pasos no es nulo, añade al vector la explicación de cada operación.
 * @param base Base de la potencia.
 * @param exponente Exponente que se reduce a la mitad en cada iteración.
 * @param modulo Divisor positivo; se valida antes de iterar.
 * @param pasos Vector opcional que recibe la explicación; no se limpia.
 * @return Resto entre 0 y modulo-1.
 * @throws std::invalid_argument si modulo es cero.
 */
unsigned int PotenciaModularInterna(
    unsigned int base,
    unsigned int exponente,
    unsigned int modulo,
    std::vector<PasoExplicativo>* pasos) {
    ValidarModulo(modulo);
    unsigned long long resultado = 1 % modulo;
    unsigned int iteracion = 1;

    if (pasos) {
        pasos->push_back({"Calculamos " + std::to_string(base) + "^" +
                          std::to_string(exponente) + " mod " +
                          std::to_string(modulo), TipoPaso::Texto});
    }

    while (exponente > 0) {
        if (pasos) {
            pasos->push_back({"Iteración de exponenciación modular " +
                              std::to_string(iteracion) + " (exponente = " +
                              std::to_string(exponente) + ")", TipoPaso::Iteracion});
        }

        if (exponente % 2 == 1) {
            const unsigned long long anterior = resultado;
            const auto multiplicacion = MultiplicarModulo(anterior, base, modulo);
            resultado = multiplicacion.resto;
            if (pasos) {
                pasos->push_back({"El exponente es impar, multiplicamos:", TipoPaso::Texto});
                pasos->push_back({"Producto: " + std::to_string(anterior) + " × " +
                                  std::to_string(base) + " = " +
                                  std::to_string(multiplicacion.producto), TipoPaso::Calculo});
                pasos->push_back({"Resto: " + std::to_string(multiplicacion.producto) + " ÷ " +
                                  std::to_string(modulo) + " deja " +
                                  std::to_string(resultado), TipoPaso::Calculo});
            }
        }

        const unsigned int exponente_anterior = exponente;
        exponente /= 2;
        if (pasos) {
            pasos->push_back({"Dividimos el exponente entre 2: " +
                              std::to_string(exponente_anterior) + " / 2 = " +
                              std::to_string(exponente), TipoPaso::Calculo});
        }

        if (exponente > 0) {
            const unsigned int base_anterior = base;
            const auto cuadrado = MultiplicarModulo(base, base, modulo);
            base = cuadrado.resto;
            if (pasos) {
                pasos->push_back({"Cuadrado: " + std::to_string(base_anterior) + "² = " +
                                  std::to_string(cuadrado.producto) +
                                  "; resto al dividir entre " + std::to_string(modulo) +
                                  " = " + std::to_string(base), TipoPaso::Calculo});
            }
        }
        if (pasos) ++iteracion;
    }

    if (pasos) {
        pasos->push_back({"El exponente ha llegado a 0. Finaliza la exponenciación modular.",
                          TipoPaso::Texto});
        pasos->push_back({"Resultado final: " + std::to_string(resultado), TipoPaso::Calculo});
    }
    return static_cast<unsigned int>(resultado);
}
}

/**
 * Comprueba la primalidad por divisiones hasta la raíz cuadrada.
 * @param numero Valor que se clasifica; los valores menores que 2 no son primos.
 * @return true si no tiene divisores propios.
 */
bool EsPrimo(unsigned long numero) {
    if (numero < 2) return false;

    if (numero % 2 == 0) return numero == 2;

    for (unsigned long divisor = 3; divisor <= numero / divisor; divisor += 2) {
        if (numero % divisor == 0) {
            return false;
        }
    }
    return true;
}

/**
 * Calcula base^exponente y devuelve el resto al dividir entre modulo.
 * En cada paso cuadra la base y reduce el exponente a la mitad para evitar
 * que los productos crezcan demasiado.
 *
 * @param base Base de la potencia.
 * @param exponente Exponente no negativo.
 * @param modulo Módulo positivo.
 * @return Resto entre 0 y modulo-1.
 * @throws std::invalid_argument si modulo es cero.
 */
unsigned int PotenciaModular(unsigned int base, unsigned int exponente, unsigned int modulo) {
    return PotenciaModularInterna(base, exponente, modulo, nullptr);
}

/**
 * Calcula base^exponente y devuelve el resto al dividir entre modulo; también
 * añade a pasos las operaciones realizadas.
 *
 * pasos conserva su contenido previo y recibe al final de este una entrada por
 * cada explicación; en el cálculo se usa el resto de dividir base entre modulo,
 * sin cambiar el valor recibido.
 *
 * @param base Base de la potencia.
 * @param exponente Exponente no negativo.
 * @param modulo Divisor positivo usado para calcular el resto.
 * @param pasos Recibe los cálculos añadidos; no se limpia al entrar.
 * @return Resto entre 0 y modulo-1.
 * @throws std::invalid_argument si modulo es cero.
 */
unsigned int PotenciaModular(unsigned int base, unsigned int exponente, unsigned int modulo,
                             std::vector<PasoExplicativo>& pasos) {
    return PotenciaModularInterna(base, exponente, modulo, &pasos);
}
