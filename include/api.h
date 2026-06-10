/*
 * api.h - Capa de red: comunicacion con la API de TMDB usando libcurl.
 *
 * Responsable: Daniel Castro (modulo libcurl).
 *
 * Contrato:
 *  - api_buscar_peliculas(): construye la URL de TMDB a partir de los filtros,
 *    hace la peticion HTTP GET y devuelve el cuerpo JSON crudo (cadena malloc).
 *    El llamador debe liberar el resultado con free().
 *  - api_descargar_poster(): descarga la imagen del poster a un archivo local.
 */
#ifndef API_H
#define API_H

#include "types.h"

/*
 * Realiza la busqueda en TMDB segun los filtros.
 * Retorna: puntero a cadena con el JSON de respuesta (liberar con free),
 *          o NULL si hubo un error de red.
 */
char *api_buscar_peliculas(const Filtros *filtros);

/*
 * Descarga el poster de TMDB (a partir de poster_path) hacia ruta_destino.
 * Retorna: 0 en exito, distinto de 0 en error.
 */
int api_descargar_poster(const char *poster_path, const char *ruta_destino);

#endif /* API_H */
