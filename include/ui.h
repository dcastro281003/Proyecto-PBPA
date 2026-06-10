/*
 * ui.h - Interfaz grafica de usuario con GTK 4.
 *
 * Responsable: Sofia Castro (modulo GTK4).
 *
 * Contrato:
 *  - ui_iniciar(): arranca la aplicacion GTK. Internamente construye la
 *    ventana con las casillas de verificacion (genero, epoca, plataforma),
 *    el boton BUSCAR y el area de resultados.
 *
 * Flujo: al pulsar BUSCAR, la UI arma un struct Filtros y llama al
 *        controlador (controller_buscar) que orquesta API + JSON.
 */
#ifndef UI_H
#define UI_H

/*
 * Inicia la interfaz grafica. Retorna el codigo de salida de la app GTK.
 */
int ui_iniciar(int argc, char **argv);

#endif /* UI_H */
