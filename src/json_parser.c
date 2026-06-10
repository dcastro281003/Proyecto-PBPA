/*
 * json_parser.c - Procesamiento de JSON y seleccion de recomendaciones (cJSON).
 *
 * Responsable: Marcelo Villalobos.
 *
 * Implementacion base funcional: parsea el campo "results" de la respuesta de
 * TMDB y copia hasta MAX_RECOMENDACIONES peliculas. Revisa los TODO para
 * mejorar la logica de seleccion (p. ej. ordenar por calificacion).
 */
#include "json_parser.h"

#include <cjson/cJSON.h>
#include <stdio.h>
#include <string.h>

/* Copia segura de cadena con terminacion nula garantizada. */
static void copiar_str(char *dst, size_t dst_size, const cJSON *item) {
    if (cJSON_IsString(item) && item->valuestring) {
        strncpy(dst, item->valuestring, dst_size - 1);
        dst[dst_size - 1] = '\0';
    } else {
        dst[0] = '\0';
    }
}

int json_parsear_recomendaciones(const char *json_crudo, Recomendaciones *salida) {
    if (!json_crudo || !salida) return 1;
    salida->count = 0;

    cJSON *root = cJSON_Parse(json_crudo);
    if (!root) {
        fprintf(stderr, "[json] No se pudo parsear la respuesta\n");
        return 1;
    }

    cJSON *results = cJSON_GetObjectItemCaseSensitive(root, "results");
    if (!cJSON_IsArray(results)) {
        fprintf(stderr, "[json] La respuesta no contiene 'results'\n");
        cJSON_Delete(root);
        return 1;
    }

    cJSON *pelicula = NULL;
    cJSON_ArrayForEach(pelicula, results) {
        if (salida->count >= MAX_RECOMENDACIONES) break;

        Pelicula *p = &salida->items[salida->count];

        copiar_str(p->titulo, sizeof(p->titulo),
                   cJSON_GetObjectItemCaseSensitive(pelicula, "title"));
        copiar_str(p->descripcion, sizeof(p->descripcion),
                   cJSON_GetObjectItemCaseSensitive(pelicula, "overview"));
        copiar_str(p->poster_path, sizeof(p->poster_path),
                   cJSON_GetObjectItemCaseSensitive(pelicula, "poster_path"));
        copiar_str(p->fecha_estreno, sizeof(p->fecha_estreno),
                   cJSON_GetObjectItemCaseSensitive(pelicula, "release_date"));

        cJSON *vote = cJSON_GetObjectItemCaseSensitive(pelicula, "vote_average");
        p->calificacion = cJSON_IsNumber(vote) ? vote->valuedouble : 0.0;

        p->poster_local[0] = '\0';
        salida->count++;
    }

    cJSON_Delete(root);
    return (salida->count > 0) ? 0 : 1;
}
