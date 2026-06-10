# Makefile - Proyecto Final PBPA (Grupo 8)
# Recomendador de peliculas en C usando GTK4 + libcurl + cJSON.
#
# Uso:
#   make            -> compila el ejecutable en build/recomendador
#   make run        -> compila y ejecuta
#   make clean      -> elimina los artefactos de compilacion
#
# Requiere pkg-config y las dev libs: gtk4, libcurl, libcjson (ver README).

CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -Iinclude
PKGS    := gtk4 libcurl libcjson
CFLAGS  += $(shell pkg-config --cflags $(PKGS))
LDFLAGS := $(shell pkg-config --libs $(PKGS))

SRC_DIR := src
OBJ_DIR := build/obj
BIN_DIR := build
TARGET  := $(BIN_DIR)/recomendador

SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "OK -> $(TARGET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf build
	@echo "Limpieza completa."
