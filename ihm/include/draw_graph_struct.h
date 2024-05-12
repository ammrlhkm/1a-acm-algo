#ifndef _DRAW_GRAPH_STRUCT_H
#define _DRAW_GRAPH_STRUCT_H

#include "phgtk.h"
#include "graph.h"
#include <stdbool.h>

#define DIMX 1400
#define DIMY 800

// VERTEX MULTIPLIER
#define VERTEX_RADIUS 1./18
#define VERTEX_TEXT_SIZE 1./15
#define VERTEX_TEXT_X_OFFSET_1 0.4
#define VERTEX_TEXT_X_OFFSET_2 0.75
#define VERTEX_TEXT_Y_OFFSET 0.475

// EDGE MULTIPLIER
#define EDGE_WIDTH 1
#define EDGE_TEXT_SIZE 1./30
#define EDGE_TEXT_X_OFFSET_1 1./25
#define EDGE_TEXT_X_OFFSET_2 1./20
#define EDGE_TEXT_Y_OFFSET 1./250

// CENTER OFFSET MULTIPLIER
#define X_CENTER_OFFSET(X) ((DIMX - X)/2)
#define Y_CENTER_OFFSET(Y) ((DIMY - Y)/2)

#define ERASE_TOLERANCE 3

// Type enumere pour le choix d'ACM
typedef enum
{
    NONE, // pas d'ACM
    PRIM, // ACM par Prim
    KRUSKAL // ACM par Kruskal
} acm_choice_t;

// Structure pour l'interface graphique GtkWindowGraph
typedef struct
{
    GtkWindowPhelma *window;
    graph_t graph;
    double factor;
    int erase_tolerance;
    acm_choice_t acm_choice;
    double acm_cost;

    // Variables pour l'affichage
    bool show_acm;
    bool show_vertex;
    bool show_edge;
    bool show_acm_step;
    bool show_edge_text;

    // Variables pour les labels
    GtkWidget *label_graph_name;
    GtkWidget *label_info;
    GtkWidget *label_acm_type;
    GtkWidget *label_acm_cost;

} *GtkWindowGraph;

// Initialise la fenêtre graphique et renvoie un pointeur vers cette fenêtre
GtkWindowGraph ihm_build(graph_t g, double factor);

// Détruit la fenêtre graphique et libère la mémoire associée
GtkWindowGraph ihm_destroy(GtkWindowGraph app);

void ihm_draw(GtkWindowGraph app);


#endif
