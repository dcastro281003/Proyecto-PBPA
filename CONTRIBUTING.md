# Guía de contribución — Grupo 8

Para mantener el repositorio ordenado entre los tres integrantes seguimos un
flujo simple basado en **una rama por integrante** y **Pull Requests hacia
`main`**.

## Ramas

- `main` — rama estable. **Nunca** se hace push directo; solo se actualiza vía PR.
- `feature/ui-sofia` — interfaz gráfica (Sofía).
- `feature/api-daniel` — capa de red / TMDB (Daniel).
- `feature/json-marcelo` — parseo JSON y lógica (Marcelo).

> Si alguien necesita trabajar una tarea puntual aparte, puede crear una rama
> con el patrón `feature/<descripcion-corta>` partiendo siempre de `main`.

## Flujo de trabajo diario

```bash
# 1. Partir siempre de un main actualizado
git checkout main
git pull origin main

# 2. Cambiar a tu rama (o crearla la primera vez)
git checkout feature/api-daniel        # ya existente
#   git checkout -b feature/api-daniel  # solo la primera vez

# 3. Trabajar y commitear en pequeño y seguido
git add <archivos>
git commit -m "api: construir URL de discover con filtros"

# 4. Antes de subir, traer lo último de main para evitar conflictos
git fetch origin
git merge origin/main          # resolver conflictos si los hay

# 5. Subir tu rama
git push origin feature/api-daniel
```

Luego se abre un **Pull Request** desde tu rama hacia `main` en GitHub. Otro
integrante lo revisa y aprueba antes de hacer *merge*.

## Convención de mensajes de commit

Usar un prefijo de módulo para saber de un vistazo qué se tocó:

```
ui:     <cambio en la interfaz>
api:    <cambio en la capa de red>
json:   <cambio en el parseo>
ctrl:   <cambio en el controlador>
docs:   <documentación / README>
build:  <Makefile / configuración>
```

Ejemplos:
- `ui: agregar grupo de casillas para plataformas`
- `json: manejar respuesta vacía de TMDB`
- `docs: actualizar pasos de instalación`

## Reglas de oro

1. Cada quien trabaja **principalmente en su módulo** (`ui.c`, `api.c`,
   `json_parser.c`). Los headers en `include/` son contratos compartidos: si hay
   que cambiarlos, avísale al grupo antes.
2. Commits pequeños y descriptivos > un commit gigante.
3. Antes de abrir PR, que tu rama **compile** (`make`).
4. Todos deben poder clonar y ejecutar el proyecto (requisito del curso).
