# Flujo de Git y comandos — Grupo 8

Esquema elegido: **`main` + una rama `feature` por integrante**, con Pull
Requests directos a `main`. Sencillo y ordenado para 3 personas.

```
main  ──●──────────────●──────────────●────────►  (estable, solo por PR)
         \            / \            /
          feature/api-daniel        feature/ui-sofia
                       \            /
                        feature/json-marcelo
```

---

## A) Configuración inicial (la hace Daniel, propietario del repo)

Desde la carpeta del proyecto (donde está el scaffold), una sola vez:

```bash
cd ruta/a/Proyecto-PBPA

# Inicializar git si la carpeta aún no es un repo
git init -b main

# Conectar con el repositorio remoto (si no estaba conectado)
git remote add origin https://github.com/dcastro281003/Proyecto-PBPA.git
#   si ya existe: git remote set-url origin https://github.com/dcastro281003/Proyecto-PBPA.git

# Primer commit con el scaffold
git add .
git commit -m "build: scaffold inicial (estructura, Makefile, módulos y docs)"
git push -u origin main

# Crear las ramas de cada integrante a partir de main
git branch feature/ui-sofia
git branch feature/api-daniel
git branch feature/json-marcelo
git push origin feature/ui-sofia feature/api-daniel feature/json-marcelo
```

> Recomendado en GitHub: en **Settings → Branches**, proteger `main` para que
> requiera Pull Request antes de hacer *merge*.

---

## B) Cada integrante: empezar a trabajar

```bash
# Clonar (solo la primera vez)
git clone https://github.com/dcastro281003/Proyecto-PBPA.git
cd Proyecto-PBPA

# Cambiarse a su rama
git checkout feature/ui-sofia        # Sofía
git checkout feature/api-daniel      # Daniel
git checkout feature/json-marcelo    # Marcelo
```

---

## C) Ciclo de trabajo diario

```bash
# 1. Actualizar main local
git checkout main
git pull origin main

# 2. Volver a la rama propia y traer lo nuevo de main
git checkout feature/api-daniel
git merge main                 # incorpora avances del equipo

# 3. Trabajar, luego commitear en pequeño
git add src/api.c include/api.h
git commit -m "api: mapear plataformas a watch providers de TMDB"

# 4. Subir la rama
git push origin feature/api-daniel
```

---

## D) Integrar a `main` (Pull Request)

1. En GitHub, abrir **Pull Request**: base `main` ← compare `feature/...`.
2. Asignar a otro integrante como revisor.
3. Tras aprobación, hacer **Merge** (preferible *Squash and merge* para
   mantener el historial de `main` limpio).
4. Todos actualizan su `main`:
   ```bash
   git checkout main && git pull origin main
   ```

---

## E) Comandos útiles

```bash
git status                 # ver estado actual
git branch -a              # listar todas las ramas (locales y remotas)
git log --oneline --graph --all   # ver el árbol de commits
git checkout -- <archivo>  # descartar cambios locales de un archivo
git stash                  # guardar cambios sin commitear temporalmente
```

## F) Resolución de conflictos (rápido)

Si `git merge main` reporta conflictos:
1. Git marca los archivos con `<<<<<<<`, `=======`, `>>>>>>>`.
2. Edita el archivo dejando la versión correcta y borra los marcadores.
3. `git add <archivo>` y luego `git commit` para cerrar el merge.
4. Ante la duda, coordínenlo entre los dos autores de los cambios.
