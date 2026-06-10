/*
 * types.h - Tipos y estructuras compartidas por todos los modulos.
 *
 * Este archivo es el "contrato" central del proyecto: define las estructuras
 * de datos que viajan entre la interfaz (UI), la capa de red (API) y el
 * parser de JSON. NO debe depender de GTK, libcurl ni cJSON, para que
 * cualquier modulo pueda incluirlo sin arrastrar dependencias.
 *
 * Responsable principal: equipo (cambios consensuados en PR).
 */
#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>

/* Cantidad de peliculas que se recomiendan al usuario. */
#define MAX_RECOMENDACIONES 3

/* Generos disponibles segun la propuesta (mapean a IDs de TMDB en api.c). */
typedef enum {
    GENERO_NINGUNO = 0,
    GENERO_ACCION,
    GENERO_COMEDIA,
    GENERO_TERROR,
    GENERO_ROMANCE,
    GENERO_THRILLER,
    GENERO_DRAMA
} Genero;

/* Rangos de epoca disponibles segun la propuesta. */
typedef enum {
    EPOCA_NINGUNA = 0,
    EPOCA_1920_1939,
    EPOCA_1940_1959,
    EPOCA_1960_1979,
    EPOCA_1980_1999,
    EPOCA_2000_2019,
    EPOCA_2020_2026
} Epoca;

/* Plataformas de streaming disponibles segun la propuesta. */
typedef enum {
    PLATAFORMA_NINGUNA = 0,
    PLATAFORMA_NETFLIX,
    PLATAFORMA_DISNEY_PLUS,
    PLATAFORMA_PRIME_VIDEO,
    PLATAFORMA_MAX,
    PLATAFORMA_PARAMOUNT,
    PLATAFORMA_APPLE_TV
} Plataforma;

/*
 * Filtros que la UI recolecta de las casillas de verificacion y envia a la
 * capa de API. La propuesta pide elegir una opcion por categoria.
 */
typedef struct {
    Genero     genero;
    Epoca      epoca;
    Plataforma plataforma;
} Filtros;

/* Representa una pelicula ya procesada, lista para mostrarse en la UI. */
typedef struct {
    char   titulo[256];
    char   descripcion[2048];
    char   poster_path[256];   /* ruta relativa que entrega TMDB, ej: /abc.jpg */
    char   poster_local[512];  /* ruta del archivo descargado en disco         */
    char   fecha_estreno[16];  /* YYYY-MM-DD                                    */
    double calificacion;       /* vote_average de TMDB                          */
} Pelicula;

/* Conjunto de recomendaciones devuelto al usuario. */
typedef struct {
    Pelicula items[MAX_RECOMENDACIONES];
    int      count;            /* cuantas se llenaron realmente (0..3) */
} Recomendaciones;

#endif /* TYPES_H */
