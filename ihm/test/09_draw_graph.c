#include <stdio.h>
#include <stdlib.h>

#include <draw_graph.h>
#include <phgtk.h>
#include <read_graph.h>
#include <prim.h>
#include <kruskal.h>

#define FACTOR 700

void test_draw_graph_basic(graph_t g, double factor)
{
    GtkWindowPhelma *win = NULL;
    fprintf(stderr, "## Test des fonctions basiques du module draw_graph\n");

    fprintf(stderr, "<= Test : initialisation de la fenêtre graphique\n");
    win = graph_ihm_build(g);
    assert(NULL != win);
    fprintf(stderr, "=> Test passé avec succès\n");

    fprintf(stderr, "<= Test : dessin d'un graphe\n");
    draw_graph(win, g, factor);
    fprintf(stderr, "=> Test passé avec succès\n");

    fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();

    fprintf(stderr, "<= Test : Effacement du graphe\n");
    erase_graph(win, g, factor);
    fprintf(stderr, "=> Test passé avec succès\n");

    fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();

    fprintf(stderr, "<= Test : dessin d'un graphe avec un arbre couvrant minimal\n");
    list_edge_t acm_edges = primACM_array(graph_get_idDepart_prim(g), g);
    draw_graph_acm(win, g, factor, acm_edges, list_edge_total_cost(acm_edges),PRIM);
    // list_edge_t acm_edges = kruskalACM(g);
    // draw_graph_acm(win, g, factor, acm_edges, list_edge_total_cost(acm_edges), KRUSKAL);
    fprintf(stderr, "=> Test passé avec succès\n");

    fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();

    fprintf(stderr, "<= Test : Effacement du graphe\n");
    erase_graph(win, g, factor);
    fprintf(stderr, "=> Test passé avec succès\n");

    fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();

    fprintf(stderr, "<= Test : Fermeture de la fenêtre graphique\n");
    win = ph_gtk_destroy_windows(win);
    ph_gtk_quit();
    list_edge_delete(acm_edges);
    fprintf(stderr, "=> Test passé avec succès\n");
}

int main(int argc, char *argv[])
{
    // char path_to_git_repository[4096];
    // char graph_file_path[4096];

    // // on récupère le chemin vers le fichier exécutable du test
    // // ... comme cela, on pourra lancer ce programme de
    // // n'importe quel répertoire !
    // compute_git_repo_path(argv[0], path_to_git_repository, 4096);
    // // path_to_git_repository est
    // // le chemin vers le répertoire racine du dépot git

    // // Fichier graphe2.txt
    // // Construction du chemin vers le fichier graphe2.txt
    // sprintf(graph_file_path, "%s/%s", path_to_git_repository, "graphes/graphe2.txt");

    // Fichier graphe0.txt
    char graph_file_path[4096] = "graphes/graphe2.txt";

    // Lecture de ce fichier avec read_graph_file
    graph_t g = NULL;
    g = read_graph_file(graph_file_path, 0);
    if (NULL == g)
    {
        fprintf(stderr, "Erreur lors de la lecture du fichier %s\n", graph_file_path);
        return EXIT_FAILURE;
    }

    // Find num of edges
    int num_edges = 0;
    for (int i = 0; i < g->numOf_vertices; i++)
    {
        list_edge_t p = g->data[i].edges;
        while (p != NULL)
        {
            num_edges++;
            p = p->next;
        }
    }
    fprintf(stderr, "Le graphe contient %d sommets et %d arcs\n", g->numOf_vertices, num_edges);

    // Facteur de grossissement
    double factor = FACTOR;
    // Tests des fonctions basiques du module draw_graph
    test_draw_graph_basic(g, factor);

    // Libération de la mémoire
    graph_delete(g);

    fprintf(stderr, "\nTests du fichier 09_draw_graph.c passés avec succès\n");

    return EXIT_SUCCESS;
}
