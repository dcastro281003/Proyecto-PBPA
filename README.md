# Recomendador de Películas — Grupo 8 (IE-0117 PBPA, I-2026)

Interfaz gráfica de escritorio, escrita en **C**, que recomienda películas según
los filtros que elige el usuario (**género**, **época** y **plataforma de
streaming**), consumiendo la API pública de **The Movie Database (TMDB)**.

> Proyecto Final del curso *Programación Bajo Plataformas Abiertas* (IE-0117),
> Escuela de Ingeniería Eléctrica, Universidad de Costa Rica.
> Integrantes: **Sofía Castro**, **Daniel Castro**, **Marcelo Villalobos**.

---

## 1. Descripción del proyecto

El usuario selecciona, mediante casillas de verificación, un género, un rango de
época y una plataforma de streaming. Al pulsar **BUSCAR**, la aplicación
consulta la API de TMDB y muestra **tres películas recomendadas**, cada una con
su **póster** y su **descripción**.

El programa está dividido en módulos con responsabilidades claras:

| Módulo | Archivo | Biblioteca | Responsable |
|--------|---------|------------|-------------|
| Interfaz gráfica | `src/ui.c` | GTK 4 | Sofía Castro |
| Capa de red (API) | `src/api.c` | libcurl | Daniel Castro |
| Procesamiento JSON | `src/json_parser.c` | cJSON | Marcelo Villalobos |
| Orquestación | `src/controller.c` | — | Integración |
| Entrada | `src/main.c` | — | Integración |

Los contratos entre módulos viven en `include/` (`types.h` es el tipo común).

---

## 2. Dependencias e instalación (Ubuntu)

Requiere un sistema **Ubuntu** con las bibliotecas de desarrollo de GTK 4,
libcurl y cJSON, además de `gcc`, `make` y `pkg-config`.

```bash
sudo apt update
sudo apt install -y build-essential pkg-config \
    libgtk-4-dev libcurl4-openssl-dev libcjson-dev
```

### Clave de la API (TMDB)

El proyecto necesita una **API key v3** gratuita de TMDB
(https://www.themoviedb.org/settings/api). Una vez obtenida, expórtala como
variable de entorno antes de ejecutar:

```bash
export TMDB_API_KEY="tu_clave_v3"
```

> Sugerencia: agrega esa línea a un archivo `.env` local (ya está en
> `.gitignore`) y cárgalo con `source .env`. **No** subas la clave al repo.

---

## 3. Pasos para la ejecución

```bash
# Clonar
git clone https://github.com/dcastro281003/Proyecto-PBPA.git
cd Proyecto-PBPA

# Configurar la clave
export TMDB_API_KEY="tu_clave_v3"

# Compilar
make

# Ejecutar
make run          # o: ./build/recomendador
```

Para limpiar los artefactos de compilación: `make clean`.

---

## 4. Estructura del repositorio

```
Proyecto-PBPA/
├── include/            # Headers (contratos entre módulos)
│   ├── types.h         # Estructuras compartidas (Filtros, Pelicula, ...)
│   ├── ui.h            # Interfaz GTK4
│   ├── api.h           # Capa de red (libcurl)
│   ├── json_parser.h   # Parseo JSON (cJSON)
│   └── controller.h    # Orquestador
├── src/                # Implementaciones
│   ├── main.c
│   ├── ui.c
│   ├── api.c
│   ├── json_parser.c
│   └── controller.c
├── docs/               # Documentación de equipo
│   ├── DIVISION_DE_TAREAS.md
│   └── GIT_WORKFLOW.md
├── Makefile
├── .gitignore
├── CONTRIBUTING.md
└── README.md
```

---

## 5. Diseño de la solución

El flujo de una búsqueda es:

```
UI (ui.c) ──Filtros──> controller_buscar (controller.c)
                           │
                           ├─> api_buscar_peliculas (api.c, libcurl)  ──> JSON crudo de TMDB
                           ├─> json_parsear_recomendaciones (json_parser.c, cJSON) ──> Recomendaciones
                           └─> api_descargar_poster (api.c) ──> imágenes en /tmp
                           │
UI (ui.c) <──Recomendaciones── controller
```

La descripción ampliada del diseño se mantiene en la **wiki** del repositorio.
