/*
 * ui.c - Interfaz grafica con GTK 4.
 *
 * Responsable: Sofia Castro.
 *
 * Implementacion base funcional: ventana con tres grupos de casillas
 * (genero, epoca, plataforma) en modo seleccion unica, un boton BUSCAR y un
 * area de resultados. Al pulsar BUSCAR se arma el struct Filtros y se llama a
 * controller_buscar(). Revisa los TODO para pulir el diseno visual.
 */
#include "ui.h"
#include "controller.h"

#include <gtk/gtk.h>
#include <string.h>

/* Punteros a widgets que se necesitan dentro de los callbacks. */
typedef struct {
    /* Grupos: guardamos el "lider" de cada grupo de radio. */
    GtkWidget *gen_btns[6];
    GtkWidget *epo_btns[6];
    GtkWidget *pla_btns[6];
    GtkWidget *resultados; /* contenedor vertical donde se pintan resultados */
} AppWidgets;

/* Devuelve el indice del boton activo dentro de un grupo, o -1 si ninguno. */
static int grupo_seleccionado(GtkWidget **btns, int n) {
    for (int i = 0; i < n; i++) {
        if (gtk_check_button_get_active(GTK_CHECK_BUTTON(btns[i])))
            return i;
    }
    return -1;
}

/* Limpia el area de resultados. */
static void limpiar_resultados(GtkWidget *cont) {
    GtkWidget *child = gtk_widget_get_first_child(cont);
    while (child) {
        GtkWidget *sig = gtk_widget_get_next_sibling(child);
        gtk_box_remove(GTK_BOX(cont), child);
        child = sig;
    }
}

/* Pinta una pelicula (poster + titulo + descripcion) en el area de resultados. */
static void mostrar_pelicula(GtkWidget *cont, const Pelicula *p) {
    GtkWidget *fila = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);

    if (p->poster_local[0] != '\0') {
        GtkWidget *img = gtk_picture_new_for_filename(p->poster_local);
        gtk_widget_set_size_request(img, 120, 180);
        gtk_box_append(GTK_BOX(fila), img);
    }

    GtkWidget *texto = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    GtkWidget *titulo = gtk_label_new(NULL);
    char markup[320];
    snprintf(markup, sizeof(markup), "<b>%s</b> (%.1f)", p->titulo, p->calificacion);
    gtk_label_set_markup(GTK_LABEL(titulo), markup);
    gtk_widget_set_halign(titulo, GTK_ALIGN_START);

    GtkWidget *desc = gtk_label_new(p->descripcion);
    gtk_label_set_wrap(GTK_LABEL(desc), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(desc), 50);
    gtk_widget_set_halign(desc, GTK_ALIGN_START);

    gtk_box_append(GTK_BOX(texto), titulo);
    gtk_box_append(GTK_BOX(texto), desc);
    gtk_box_append(GTK_BOX(fila), texto);
    gtk_box_append(GTK_BOX(cont), fila);
}

/* Callback del boton BUSCAR. */
static void on_buscar(GtkButton *boton, gpointer user_data) {
    (void)boton;
    AppWidgets *w = (AppWidgets *)user_data;

    Filtros f;
    /* +1 porque el enum 0 es "NINGUNO" y el indice 0 del grupo es la 1ra opcion. */
    int g = grupo_seleccionado(w->gen_btns, 6);
    int e = grupo_seleccionado(w->epo_btns, 6);
    int p = grupo_seleccionado(w->pla_btns, 6);
    f.genero     = (g >= 0) ? (Genero)(g + 1)     : GENERO_NINGUNO;
    f.epoca      = (e >= 0) ? (Epoca)(e + 1)       : EPOCA_NINGUNA;
    f.plataforma = (p >= 0) ? (Plataforma)(p + 1)  : PLATAFORMA_NINGUNA;

    limpiar_resultados(w->resultados);

    Recomendaciones rec;
    if (controller_buscar(&f, &rec) == 0 && rec.count > 0) {
        for (int i = 0; i < rec.count; i++)
            mostrar_pelicula(w->resultados, &rec.items[i]);
    } else {
        GtkWidget *msg = gtk_label_new("No se encontraron recomendaciones. "
                                       "Revisa los filtros y tu TMDB_API_KEY.");
        gtk_box_append(GTK_BOX(w->resultados), msg);
    }
}

/* Crea un grupo de casillas tipo radio dentro de un box con titulo. */
static GtkWidget *crear_grupo(const char *titulo, const char *etiquetas[],
                              GtkWidget **destino, int n) {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    GtkWidget *lbl = gtk_label_new(NULL);
    char markup[128];
    snprintf(markup, sizeof(markup), "<b>%s</b>", titulo);
    gtk_label_set_markup(GTK_LABEL(lbl), markup);
    gtk_widget_set_halign(lbl, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(box), lbl);

    GtkWidget *lider = NULL;
    for (int i = 0; i < n; i++) {
        destino[i] = gtk_check_button_new_with_label(etiquetas[i]);
        if (lider == NULL) lider = destino[i];
        else gtk_check_button_set_group(GTK_CHECK_BUTTON(destino[i]),
                                        GTK_CHECK_BUTTON(lider));
        gtk_box_append(GTK_BOX(box), destino[i]);
    }
    return box;
}

/* Handler 'activate' de la GtkApplication: construye la ventana. */
static void on_activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;
    AppWidgets *w = g_new0(AppWidgets, 1);

    const char *generos[]     = {"Accion","Comedia","Terror","Romance","Thriller","Drama"};
    const char *epocas[]      = {"1920-1939","1940-1959","1960-1979",
                                 "1980-1999","2000-2019","2020-2026"};
    const char *plataformas[] = {"Netflix","Disney+","Prime Video",
                                 "Max","Paramount+","Apple TV+"};

    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "Recomendador de peliculas - Grupo 8");
    gtk_window_set_default_size(GTK_WINDOW(win), 700, 600);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(root, 12);
    gtk_widget_set_margin_bottom(root, 12);
    gtk_widget_set_margin_start(root, 12);
    gtk_widget_set_margin_end(root, 12);

    GtkWidget *titulo = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(titulo),
        "<big><b>Que tipo de pelicula quieres ver?</b></big>");
    gtk_box_append(GTK_BOX(root), titulo);

    GtkWidget *filtros = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 24);
    gtk_box_append(GTK_BOX(filtros), crear_grupo("Genero", generos, w->gen_btns, 6));
    gtk_box_append(GTK_BOX(filtros), crear_grupo("Epoca", epocas, w->epo_btns, 6));
    gtk_box_append(GTK_BOX(filtros), crear_grupo("Plataforma", plataformas, w->pla_btns, 6));
    gtk_box_append(GTK_BOX(root), filtros);

    GtkWidget *btn = gtk_button_new_with_label("BUSCAR");
    g_signal_connect(btn, "clicked", G_CALLBACK(on_buscar), w);
    gtk_box_append(GTK_BOX(root), btn);

    GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_append(GTK_BOX(root), sep);

    /* Area de resultados con scroll. */
    w->resultados = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scroll, TRUE);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), w->resultados);
    gtk_box_append(GTK_BOX(root), scroll);

    gtk_window_set_child(GTK_WINDOW(win), root);
    gtk_window_present(GTK_WINDOW(win));
}

int ui_iniciar(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("cr.ac.ucr.grupo8.pbpa",
                                              G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
