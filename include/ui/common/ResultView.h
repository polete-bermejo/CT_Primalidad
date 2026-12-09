/**
 * @file ResultView.h
 * @brief Tipos y vistas para presentar mensajes de resultado.
 *
 * La vista consulta el mensaje y su categoría actuales en la pantalla que la crea.
 */
#ifndef PRIMOS_RESULTVIEW_H
#define PRIMOS_RESULTVIEW_H
#include <string>
#include "ftxui/component/component.hpp"

/** Categoría visual de un resultado mostrado al usuario. */
enum class TipoResultado {
    Informacion,  ///< Mensaje neutral que describe el resultado o el estado actual.
    Exito,        ///< Resultado favorable.
    Error         ///< Fallo o evidencia de que no se cumple la propiedad buscada.
};

/**
 * Crea una vista paginada y compacta para el resultado al pie del desarrollo.
 * PageUp/PageDown navegan sus páginas cuando el componente tiene el foco.
 * Los dos valores deben existir y seguir disponibles mientras se use el componente.
 * @param mensaje Texto actual del resultado.
 * @param tipo Categoría que determina el color del texto.
 * @return Componente FTXUI que consulta ambos valores cada vez que dibuja la vista.
 */
ftxui::Component VistaResultadoPaginado(const std::string* mensaje, const TipoResultado* tipo);

#endif //PRIMOS_RESULTVIEW_H
