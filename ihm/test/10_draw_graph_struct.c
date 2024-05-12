#include <stdio.h>
#include <stdlib.h>

#include <draw_graph_struct.h>
#include <phgtk.h>
#include <read_graph.h>
#include <prim.h>

#define FACTOR 700

int main(int argc, char *argv[])
{
    GtkWindowGraph win;
    graph_t g;

    fprintf(stderr, "## Test des fonctions basiques du module draw_graph\n");

    fprintf(stderr, "<= Test : initialisation de la fenêtre graphique\n");
    g = read_graph_file("graphes/graphe1.txt");
    assert(NULL != g);
    win = ihm_build(g, FACTOR);
    assert(NULL != win);
    fprintf(stderr, "=> Test passé avec succès\n");

    gtk_main();

    // fprintf(stderr, "<= Test : dessin d'un graphe\n");
    // draw_graph(win);
    // fprintf(stderr, "=> Test passé avec succès\n");

    // fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    // ph_gtk_display_until_escape_or_n_pressed();

    // fprintf(stderr, "<= Test : Effacement du graphe\n");
    // erase_graph(win);
    // fprintf(stderr, "=> Test passé avec succès\n");

    // fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    // ph_gtk_display_until_escape_or_n_pressed();

    // fprintf(stderr, "<= Test : dessin d'un graphe avec un arbre couvrant minimal\n");
    // list_edge_t acm_edges = primACM(graph_get_idDepart_prim(g), g);
    // draw_graph_acm(win, acm_edges, list_edge_total_cost(acm_edges), PRIM);
    // fprintf(stderr, "=> Test passé avec succès\n");

    // fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    // ph_gtk_display_until_escape_or_n_pressed();

    // fprintf(stderr, "<= Test : Effacement du graphe\n");
    // erase_graph(win);
    // fprintf(stderr, "=> Test passé avec succès\n");

    // fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    // ph_gtk_display_until_escape_or_n_pressed();


    // Libération de la mémoire
    graph_delete(g);
    // gtk_main_quit();
    win->window = ph_gtk_destroy_windows(win->window);
    free(win);
    ph_gtk_quit();

    fprintf(stderr, "\nTests du fichier 10_draw_graph_struct.c passés avec succès\n");

    return EXIT_SUCCESS;
}