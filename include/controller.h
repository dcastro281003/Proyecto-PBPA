/*
 * controller.h - Orquestador entre UI, API y JSON.
 *
 * Responsable: integracion (compartido). Mantiene desacoplada la UI de las
 * capas de red y parseo: la UI solo conoce este contrato.
 */
#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "types.h"

/*
 * Dado un conjunto de filtros, ejecuta el flujo completo:
 *   1. Llama a la API (api_buscar_peliculas).
 *   2. Parsea el JSON (json_parsear_recomendaciones).
 *   3. Descarga los posters (api_descargar_poster).
 * Llena 'salida' con las recomendaciones listas para mostrar.
 * Retorna: 0 en exito, distinto de 0 en error.
 */
int controller_buscar(const Filtros *filtros, Recomendaciones *salida);

#endif /* CONTROLLER_H */
