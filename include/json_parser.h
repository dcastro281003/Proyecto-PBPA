/*
 * json_parser.h - Procesamiento de JSON y logica de recomendacion (cJSON).
 *
 * Responsable: Marcelo Villalobos (modulo cJSON + logica).
 *
 * Contrato:
 *  - json_parsear_recomendaciones(): recibe el JSON crudo de TMDB y llena la
 *    estructura Recomendaciones con hasta MAX_RECOMENDACIONES peliculas.
 */
#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include "types.h"

/*
 * Parsea la respuesta JSON de TMDB y selecciona las mejores recomendaciones.
 * Parametros:
 *   json_crudo - cadena JSON devuelta por la capa de API.
 *   salida     - estructura donde se escriben las recomendaciones.
 * Retorna: 0 en exito, distinto de 0 si el JSON es invalido o no hay resultados.
 */
int json_parsear_recomendaciones(const char *json_crudo, Recomendaciones *salida);

#endif /* JSON_PARSER_H */
