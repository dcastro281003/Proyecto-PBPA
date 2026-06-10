# División de Tareas — Grupo 8

Proyecto: **Recomendador de películas en C (GTK4 + libcurl + cJSON)** sobre Ubuntu.
Integrantes: **Sofía Castro**, **Daniel Castro**, **Marcelo Villalobos**.

La carga se reparte por **módulo**, de modo que cada persona es dueña de una de
las tres bibliotecas centrales del proyecto. Cada módulo tiene un peso similar
(interfaz, red y procesamiento), y las tareas transversales (integración, README,
pruebas) se dividen en partes iguales.

---

## Reparto por integrante

### 🎨 Sofía Castro — Interfaz Gráfica (GTK 4)
Archivos: `src/ui.c`, `include/ui.h`

- Diseñar y construir la ventana principal.
- Tres grupos de casillas de verificación (género, época, plataforma) en modo
  selección única, según la propuesta.
- Botón **BUSCAR** y su conexión (callback) al controlador.
- Área de resultados: mostrar las 3 películas con **póster**, **título** y
  **descripción**.
- Manejo visual de estados: sin selección, búsqueda sin resultados, error.
- **Transversal:** sección de *Pasos de ejecución* del README + capturas para la
  presentación final.

### 🌐 Daniel Castro — Capa de Red / API (libcurl)
Archivos: `src/api.c`, `include/api.h`

- Construcción de la URL del endpoint `discover/movie` de TMDB a partir de los
  filtros (mapeo género → ID, época → rango de años, plataforma → provider ID).
- Peticiones HTTP GET con libcurl y acumulación de la respuesta JSON.
- Descarga de los pósters (`api_descargar_poster`).
- Manejo de errores de red y de la API key (`TMDB_API_KEY`).
- **Transversal (como propietario del repo):** configuración inicial del repo,
  `Makefile`, ramas y revisión de Pull Requests.

### 🧩 Marcelo Villalobos — Procesamiento JSON y Lógica (cJSON)
Archivos: `src/json_parser.c`, `include/json_parser.h`

- Parseo de la respuesta de TMDB con cJSON.
- Extracción de campos (`title`, `overview`, `poster_path`, `vote_average`,
  `release_date`) hacia la estructura `Pelicula`.
- Lógica de selección de las **3 recomendaciones** (p. ej. ordenar por
  calificación/popularidad y descartar entradas sin póster).
- Manejo de casos borde: `results` vacío, campos faltantes, JSON inválido.
- **Transversal:** sección de *Diseño de la solución* en la wiki + diagrama de
  flujo para la presentación.

### 🤝 Compartido (los tres)
- `src/controller.c` y `src/main.c`: integración, se cierra entre todos.
- `include/types.h`: contrato común; cambios consensuados por PR.
- README, pruebas de integración y ensayo de la presentación final.

---

## Cronograma (hoy: 9 de junio de 2026)

| Fecha | Hito | Qué debe estar listo |
|-------|------|----------------------|
| **9–11 jun** | Arranque | Repo configurado, ramas creadas, scaffold compilando. Cada quien estudia su biblioteca. |
| **12–14 jun** | Primeras funciones | Daniel: petición a TMDB devolviendo JSON. Marcelo: parseo de `results`. Sofía: ventana con casillas. |
| **15 jun** | **Entrega de avance (2%)** | Las tres piezas existen en sus ramas; al menos una búsqueda end-to-end por terminal/log. README inicial. |
| **16–25 jun** | Integración | Conectar UI ↔ controller ↔ API ↔ JSON. Mostrar pósters reales en la UI. |
| **26 jun–2 jul** | Pulido y pruebas | Manejo de errores, casos borde, estilo de la UI, que los 3 ejecuten el proyecto. |
| **3–5 jul** | Documentación y ensayo | README/wiki finales, diagrama de diseño, ensayar demo (5–10 min). |
| **6 jul** | **Entrega final + presentación (25%)** | Proyecto funcional, repo documentado, demo en vivo. |

---

## Definición de "terminado" (por tarea)

Una tarea se considera lista cuando: (1) compila con `make` sin warnings nuevos,
(2) respeta el contrato de su header, (3) tiene mensajes de error claros ante
fallos, y (4) fue aprobada en un Pull Request por otro integrante.
