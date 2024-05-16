#include <stdio.h>
#include <stdlib.h>

#include <draw_graph_struct.h>
#include <phgtk.h>
#include <read_graph.h>
#include <prim.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s graph_file_path\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *graph_file_path = argv[1];
    GtkWindowGraph win;
    graph_t g0, g1;
    
    g0 = read_graph_file(graph_file_path, 0);
    assert(NULL != g0);
    g1 = read_graph_file(graph_file_path, 1);
    assert(NULL != g1);

    fprintf(stderr, "Loading graph from file %s\n", graph_file_path);

    for(int i = 0; i<g0->numOf_vertices; i++) g0->data[i].y *= -1;
    for(int i = 0; i<g1->numOf_vertices; i++) g1->data[i].y *= -1;
    win = ihm_build(g0, g1);
    assert(NULL != win);

    fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();

    // Libération de la mémoire
    graph_delete(g0);
    graph_delete(g1);
    win = ihm_destroy(win);
    ph_gtk_quit();

    return EXIT_SUCCESS;
}