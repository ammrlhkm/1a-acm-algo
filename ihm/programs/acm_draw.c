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
    graph_t g;
    
    g = read_graph_file(graph_file_path);
    assert(NULL != g);
    win = ihm_build(g);
    assert(NULL != win);

    fprintf(stderr, "Appuyez sur la touche 'n' pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();

    // Libération de la mémoire
    graph_delete(g);
    win = ihm_destroy(win);
    ph_gtk_quit();

    return EXIT_SUCCESS;
}