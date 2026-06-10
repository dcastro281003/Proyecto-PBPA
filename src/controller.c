/*
 * controller.c - Orquestador entre UI, API y JSON.
 *
 * Responsable: integracion (compartido). Une las tres capas sin que la UI
 * tenga que conocer libcurl ni cJSON.
 */
#include "controller.h"
#include "api.h"
#include "json_parser.h"

#include <stdio.h>
#include <stdlib.h>

int controller_buscar(const Filtros *filtros, Recomendaciones *salida) {
    if (!filtros || !salida) return 1;

    /* 1. Consultar la API. */
    char *json = api_buscar_peliculas(filtros);
    if (!json) {
        fprintf(stderr, "[controller] Fallo la consulta a la API\n");
        return 1;
    }

    /* 2. Parsear el JSON. */
    int rc = json_parsear_recomendaciones(json, salida);
    free(json);
    if (rc != 0) {
        fprintf(stderr, "[controller] No se obtuvieron recomendaciones\n");
        return 1;
    }

    /* 3. Descargar posters a /tmp para mostrarlos en la UI. */
    for (int i = 0; i < salida->count; i++) {
        Pelicula *p = &salida->items[i];
        if (p->poster_path[0] != '\0') {
            char destino[512];
            snprintf(destino, sizeof(destino), "/tmp/pbpa_poster_%d.jpg", i);
            if (api_descargar_poster(p->poster_path, destino) == 0) {
                snprintf(p->poster_local, sizeof(p->poster_local), "%s", destino);
            }
        }
    }

    return 0;
}
