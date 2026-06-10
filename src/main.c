/*
 * main.c - Punto de entrada del programa.
 *
 * Responsable: integracion (compartido). Solo arranca la interfaz grafica;
 * toda la logica vive en los modulos ui / controller / api / json_parser.
 */
#include "ui.h"

int main(int argc, char **argv) {
    return ui_iniciar(argc, argv);
}
