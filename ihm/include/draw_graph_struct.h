#ifndef _DRAW_GRAPH_STRUCT_H
#define _DRAW_GRAPH_STRUCT_H

#include <phgtk.h>
#include <graph.h>
#include <stdbool.h>

#define DIMX 1280
#define DIMY 720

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
#define EDGE_TEXT_SIZE_STEP 1./40
#define EDGE_TEXT_X_OFFSET_STEP 0.625

// CENTER OFFSET MULTIPLIER
#define X_CENTER_OFFSET(X) ((DIMX - X)/2)
#define Y_CENTER_OFFSET(Y) ((DIMY - Y)/2)

#define ERASE_TOLERANCE 3
// Type listed for ACM choice
typedef enum
{
    NONE, // no ACM
    PRIM, // ACM for Prim
    KRUSKAL // ACM for Kruskal
} acm_choice_t;

// Structure for user interface window GtkWindowGraph
typedef struct
{
    GtkWindowPhelma *window;
    graph_t graph;
    double factor;
    int erase_tolerance;
    acm_choice_t acm_choice;
    list_edge_t prim_edges;
    double prim_cost;
    list_edge_t kruskal_edges;
    double kruskal_cost;
    double offset_x;
    double offset_y;

    // Variables for drawing
    bool show_acm;
    bool show_vertex;
    bool show_edge;
    bool show_acm_step;
    bool show_edge_text;

    GtkWidget *vbox;

    // Variables for the labels
    GtkWidget *label_graph_name;
    GtkWidget *label_info;
    GtkWidget *label_acm_type;
    GtkWidget *label_acm_cost;

    // Variables for the checkboxes and the radio buttons
    GtkWidget *check_acm;
    GtkWidget *radio_prim;
    GtkWidget *radio_kruskal;
    GtkWidget *check_vertex;
    GtkWidget *check_edge;
    GtkWidget *check_acm_step;
    GtkWidget *check_edge_text;

} *GtkWindowGraph;

// Initialize the graphical window and return a pointer to this window
// g : graph to draw
// factor : factor to multiply the size of the window
// return : pointer to the window
GtkWindowGraph ihm_build(graph_t g);
// GtkWindowGraph ihm_build(graph_t g, double factor);

// Destroy the graphical window and free the associated memory
// app : window to destroy
GtkWindowGraph ihm_destroy(GtkWindowGraph app);

// Draw the graph in the window
void ihm_draw(GtkWindowGraph app);


#endif
