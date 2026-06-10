/*
 * api.c - Implementacion de la capa de red con libcurl (TMDB).
 *
 * Responsable: Daniel Castro.
 *
 * NOTA: este archivo viene con una implementacion base funcional. Revisa los
 * bloques marcados con TODO para completar/ajustar segun pruebas.
 *
 * La API key se lee de la variable de entorno TMDB_API_KEY:
 *     export TMDB_API_KEY="tu_clave_v3"
 */
#include "api.h"

#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TMDB_BASE   "https://api.themoviedb.org/3/discover/movie"
#define TMDB_IMG    "https://image.tmdb.org/t/p/w500"
#define WATCH_REGION "CR"   /* region para los proveedores de streaming */

/* ---- Mapeos de filtros a parametros de TMDB ---- */

/* IDs de genero de TMDB. */
static int genero_to_id(Genero g) {
    switch (g) {
        case GENERO_ACCION:   return 28;
        case GENERO_COMEDIA:  return 35;
        case GENERO_TERROR:   return 27;
        case GENERO_ROMANCE:  return 10749;
        case GENERO_THRILLER: return 53;
        case GENERO_DRAMA:    return 18;
        default:              return 0;
    }
}

/* IDs de proveedor (watch provider) de TMDB. */
static int plataforma_to_id(Plataforma p) {
    switch (p) {
        case PLATAFORMA_NETFLIX:     return 8;
        case PLATAFORMA_DISNEY_PLUS: return 337;
        case PLATAFORMA_PRIME_VIDEO: return 9;
        case PLATAFORMA_MAX:         return 1899;
        case PLATAFORMA_PARAMOUNT:   return 531;
        case PLATAFORMA_APPLE_TV:    return 350;
        default:                     return 0;
    }
}

/* Rango de anios [inicio, fin] para cada epoca. */
static void epoca_to_anios(Epoca e, int *inicio, int *fin) {
    switch (e) {
        case EPOCA_1920_1939: *inicio = 1920; *fin = 1939; break;
        case EPOCA_1940_1959: *inicio = 1940; *fin = 1959; break;
        case EPOCA_1960_1979: *inicio = 1960; *fin = 1979; break;
        case EPOCA_1980_1999: *inicio = 1980; *fin = 1999; break;
        case EPOCA_2000_2019: *inicio = 2000; *fin = 2019; break;
        case EPOCA_2020_2026: *inicio = 2020; *fin = 2026; break;
        default:              *inicio = 0;    *fin = 0;    break;
    }
}

/* ---- Buffer dinamico para acumular la respuesta de curl ---- */
typedef struct {
    char  *data;
    size_t size;
} MemBuffer;

static size_t write_cb(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t real = size * nmemb;
    MemBuffer *buf = (MemBuffer *)userp;
    char *tmp = realloc(buf->data, buf->size + real + 1);
    if (!tmp) return 0;            /* sin memoria: corta la transferencia */
    buf->data = tmp;
    memcpy(buf->data + buf->size, contents, real);
    buf->size += real;
    buf->data[buf->size] = '\0';
    return real;
}

char *api_buscar_peliculas(const Filtros *filtros) {
    const char *api_key = getenv("TMDB_API_KEY");
    if (!api_key || api_key[0] == '\0') {
        fprintf(stderr, "[api] Falta la variable de entorno TMDB_API_KEY\n");
        return NULL;
    }

    int genero_id     = genero_to_id(filtros->genero);
    int plataforma_id = plataforma_to_id(filtros->plataforma);
    int anio_ini = 0, anio_fin = 0;
    epoca_to_anios(filtros->epoca, &anio_ini, &anio_fin);

    /* Construccion de la URL con los parametros seleccionados. */
    char url[1024];
    int n = snprintf(url, sizeof(url),
        "%s?api_key=%s&language=es-ES&sort_by=popularity.desc&include_adult=false",
        TMDB_BASE, api_key);

    if (genero_id > 0)
        n += snprintf(url + n, sizeof(url) - n, "&with_genres=%d", genero_id);
    if (anio_ini > 0)
        n += snprintf(url + n, sizeof(url) - n,
                      "&primary_release_date.gte=%d-01-01"
                      "&primary_release_date.lte=%d-12-31", anio_ini, anio_fin);
    if (plataforma_id > 0)
        n += snprintf(url + n, sizeof(url) - n,
                      "&with_watch_providers=%d&watch_region=%s",
                      plataforma_id, WATCH_REGION);

    CURL *curl = curl_easy_init();
    if (!curl) return NULL;

    MemBuffer buf = { malloc(1), 0 };
    if (buf.data) buf.data[0] = '\0';

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&buf);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "ProyectoPBPA/1.0");
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "[api] Error de red: %s\n", curl_easy_strerror(res));
        free(buf.data);
        return NULL;
    }
    return buf.data; /* el llamador libera con free() */
}

int api_descargar_poster(const char *poster_path, const char *ruta_destino) {
    if (!poster_path || poster_path[0] == '\0') return 1;

    char url[512];
    snprintf(url, sizeof(url), "%s%s", TMDB_IMG, poster_path);

    CURL *curl = curl_easy_init();
    if (!curl) return 1;

    FILE *fp = fopen(ruta_destino, "wb");
    if (!fp) { curl_easy_cleanup(curl); return 1; }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL); /* escribe directo al FILE */
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode res = curl_easy_perform(curl);
    fclose(fp);
    curl_easy_cleanup(curl);

    return (res == CURLE_OK) ? 0 : 1;
}
