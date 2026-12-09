/**
 * @file EratosthenesUI.cpp
 * @brief Configura la criba animada, sus controles y la explicación didáctica.
 *
 * La pantalla valida el límite y conecta las notificaciones de la animación
 * con los mensajes de progreso y la lista final de primos.
 */
#include "../../../include/ui/pages/EratosthenesUI.h"
#include "../../../include/ui/animation/EratosthenesAnimation.h"
#include "../../../include/ui/animation/AnimationSpeedControl.h"
#include "../../../include/ui/common/ResultView.h"
#include "../../../include/ui/common/ExplanationView.h"
#include "../../../include/ui/common/ScreenLayout.h"
#include "../../../include/ui/common/InputSection.h"
#include "../../../include/utils/InputUtils.h"
#include "../../../include/algorithms/Eratosthenes.h"

#include <memory>
#include <string>
#include <exception>
#include <vector>

#include "ftxui/component/component.hpp"

using namespace ftxui;

namespace {
constexpr char texto_entrada_invalida[] = "Introduce un número entero sin signo válido.";
constexpr char texto_sin_primos[] = "No se han encontrado primos.";
constexpr char texto_criba_en_curso[] = "Criba en curso... Descartando múltiplos del primo ";
constexpr char texto_punto[] = ".";
constexpr char titulo_pantalla[] = "Criba de Eratóstenes";
constexpr char descripcion_pantalla[] =
    "Obtención de números primos mediante la eliminación de múltiplos.";
const std::vector<std::string> explicacion = {
    "1. Escribimos todos los números desde 2 hasta el límite elegido.",
    "2. Tomamos el primer número que sigue sin tachar: 2. Es primo.",
    "3. Tachamos sus múltiplos a partir de 2² = 4: 4 = 2 × 2, 6 = 2 × 3, 8 = 2 × 4…",
    "4. Pasamos al siguiente número sin tachar: 3. Sus múltiplos menores que 3² = 9 ya fueron eliminados por 2. Tachamos 9 = 3 × 3, 12 = 3 × 4, 15 = 3 × 5…",
    "5. Repetimos con 5, 7 y los siguientes primos. Ya no hace falta seguir después de la raíz cuadrada del límite.",
    "6. Al terminar, los números todavía verdes no tienen divisores menores; por eso son primos.",
    "En la cuadrícula, cada operación muestra el primo activo y el cálculo del múltiplo que acaba de tacharse."
};
}

/**
 * Conserva la entrada y el estado visual mientras la pantalla está abierta.
 * La lógica de marcado se guarda en EstadoAnimacionEratostenes.
 */
struct EstadoEratostenes {
    std::string fin = "200";  ///< Límite editable que se convierte antes de iniciar la criba.
    std::string resultado = MensajeInicialLimite;  ///< Mensaje de progreso o lista final de primos.
    TipoResultado tipo_resultado = TipoResultado::Informacion;  ///< Estilo del mensaje actual.
    std::shared_ptr<EstadoAnimacionEratostenes> animacion =
        std::make_shared<EstadoAnimacionEratostenes>();  ///< Modelo y estado visual del cálculo.
    std::shared_ptr<int> seccion_actual = std::make_shared<int>(0);  ///< Índice de Teoría/Entrada/Desarrollo.
};

namespace {
/**
 * Reinicia la ejecución y valida el límite antes de iniciar la animación.
 * Para límites menores que 4 entrega inmediatamente la lista ya calculada.
 */
void IniciarCalculo(const std::shared_ptr<EstadoEratostenes>& estado) {
    auto& anim = *estado->animacion;
    // Descarta el progreso y el mensaje de la ejecución anterior antes de validar la nueva entrada.
    anim.animando = false;
    anim.calculado = false;
    anim.pagina_actual = 0;
    anim.paginacion_automatica = true;
    anim.paso_actual.clear();
    anim.ultimo_primo = 0;
    anim.ultimo_multiplo = 0;
    anim.numero_paso = 0;

    unsigned int fin;
    if (!ConvertirAEnteroSinSigno(estado->fin, fin)) {
        estado->resultado = texto_entrada_invalida;
        estado->tipo_resultado = TipoResultado::Error;
        return;
    }

    constexpr unsigned int limite = 1'000;
    if (fin > limite) {
        estado->resultado = "El límite de la criba animada es " + std::to_string(limite) + ".";
        estado->tipo_resultado = TipoResultado::Error;
        return;
    }

    try {
        IniciarCribaEratostenes(anim.progreso, fin);
        // Para límites hasta 3 no se marca ningún múltiplo; los candidatos iniciales ya son el resultado.
        anim.calculado = true;
        anim.animando = fin >= 4;
        estado->resultado.clear();
        estado->tipo_resultado = anim.animando ? TipoResultado::Informacion : TipoResultado::Exito;
        if (!anim.animando) {
            // La animación no generará un fotograma final, así que completa el estado y notifica aquí.
            anim.progreso.terminada = true;
            anim.al_terminar(ObtenerPrimosCriba(anim.progreso));
        } else {
            anim.al_cambiar_primo(anim.progreso.primo_actual);
        }
        *estado->seccion_actual = 2;
        animation::RequestAnimationFrame();
    } catch (const std::exception& e) {
        estado->resultado = e.what();
        estado->tipo_resultado = TipoResultado::Error;
        anim.calculado = false;
        anim.animando = false;
    }
}
}

/**
 * Crea la pantalla y conecta las funciones que avisan del progreso y del final.
 * Las notificaciones usan referencias débiles para no prolongar la vida del estado.
 */
Component CrearPantallaEratostenes() {
    auto estado = std::make_shared<EstadoEratostenes>();
    // Las notificaciones no prolongan la vida de la pantalla ni retienen estado obsoleto.
    const std::weak_ptr<EstadoEratostenes> estado_debil = estado;
    estado->animacion->al_cambiar_primo = [estado_debil](unsigned int primo) {
        if (const auto estado_actual = estado_debil.lock()) {
            // El resultado se reutiliza como indicador de qué primo está procesando la animación.
            estado_actual->resultado = std::string(texto_criba_en_curso) +
                std::to_string(primo) + texto_punto;
        }
    };
    estado->animacion->al_terminar = [estado_debil](const std::vector<int>& primos) {
        if (const auto estado_actual = estado_debil.lock()) {
            // El mismo campo muestra la lista final; el caso vacío necesita un mensaje explícito.
            estado_actual->resultado.clear();
            for (int primo : primos) {
                if (!estado_actual->resultado.empty()) estado_actual->resultado += ", ";
                estado_actual->resultado += std::to_string(primo);
            }
            if (estado_actual->resultado.empty()) estado_actual->resultado = texto_sin_primos;
            estado_actual->tipo_resultado = TipoResultado::Exito;
        }
    };
    auto entrada_fin = Input(&estado->fin, EtiquetaLimiteEntrada);
    auto ejecutar = Button(TextoBotonCalcular, [estado] { IniciarCalculo(estado); });
    auto entradas = SeccionEntrada(TituloDatosEntrada, {entrada_fin}, ejecutar);
    auto cuadrícula = AnimacionEratostenes(estado->animacion);
    auto control_velocidad = ControlVelocidadAnimacion(&estado->animacion->velocidad);
    auto desarrollo = Container::Vertical({control_velocidad, cuadrícula});

    return DisenoPantalla(
        titulo_pantalla,
        descripcion_pantalla,
        entradas,
        VistaExplicacion(TituloExplicacionComun, explicacion),
        desarrollo,
        VistaResultadoPaginado(&estado->resultado, &estado->tipo_resultado),
        estado->seccion_actual
    );
}
