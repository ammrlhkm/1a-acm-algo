#ifndef _DRAW_GRAPH_H
#define _DRAW_GRAPH_H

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
#define EDGE_TEXT_SIZE_STEP 1./40
#define EDGE_TEXT_X_OFFSET_STEP 0.625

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
    double factor;
    int erase_tolerance;


    bool show_acm;
    bool show_vertex;
    bool show_edge;
    bool show_acm_step;
    bool show_edge_text;
} GtkWindowGraph;


/*
#define VITESSE 1000000

#define XSIZE_CLIENT 5
#define YSIZE_CLIENT (XSIZE_CLIENT * 4)

#define XSTANDSPACE 150
#define YSTANDSPACE 100

#define X_ARRIVEE_POS XSIZE_CLIENT
#define X_PLATEAU_POS X_ARRIVEE_POS + XSTANDSPACE
#define X_VIANDE_POS X_ARRIVEE_POS + 2 * XSTANDSPACE
#define X_POISSON_POS X_ARRIVEE_POS + 2 * XSTANDSPACE
#define X_CAISSE1_POS X_ARRIVEE_POS + 3 * XSTANDSPACE
#define X_CAISSE2_POS X_ARRIVEE_POS + 3 * XSTANDSPACE

#define X_ARRIVEE_INC -3
#define X_PLATEAU_INC X_ARRIVEE_INC
#define X_VIANDE_INC X_ARRIVEE_INC
#define X_POISSON_INC X_ARRIVEE_INC
#define X_CAISSE1_INC X_ARRIVEE_INC
#define X_CAISSE2_INC X_ARRIVEE_INC

#define Y_ARRIVEE_POS 200
#define Y_PLATEAU_POS Y_ARRIVEE_POS
#define Y_VIANDE_POS Y_ARRIVEE_POS - YSTANDSPACE
#define Y_POISSON_POS Y_ARRIVEE_POS + YSTANDSPACE
#define Y_CAISSE1_POS Y_ARRIVEE_POS - 0.75 * YSTANDSPACE
#define Y_CAISSE2_POS Y_ARRIVEE_POS + 0.75 * YSTANDSPACE

#define Y_ARRIVEE_INC 0
#define Y_PLATEAU_INC Y_ARRIVEE_INC
#define Y_VIANDE_INC Y_ARRIVEE_INC
#define Y_POISSON_INC Y_ARRIVEE_INC
#define Y_CAISSE1_INC Y_ARRIVEE_INC
#define Y_CAISSE2_INC Y_ARRIVEE_INC
*/

// Initialise la fenêtre graphique et renvoie un pointeur vers cette fenêtre
GtkWindowPhelma *graph_ihm_build(graph_t g);

// Dessine un graphe dans la fenêtre graphique
// PARAMS :
//    win : fenêtre graphique
//    graph : graphe à dessiner
//    factor : facteur de grossissement
void draw_graph(GtkWindowPhelma *win, graph_t graph, double factor);

// Dessine un sommet dans la fenêtre graphique
// PARAMS :
//    win : fenêtre graphique
//    vertex : sommet à dessiner (contient deja les coordonnées)
//    factor : facteur de grossissement
//    id : identifiant du sommet
//    offset_x : décalage en x
//    offset_y : décalage en y
void draw_vertex(GtkWindowPhelma *win, vertex_t *vertex, double factor, int id, double offset_x, double offset_y);

// Dessine un graphe avec un arbre couvrant minimal dans la fenêtre graphique
// PARAMS :
//    win : fenêtre graphique
//    graph : graphe à dessiner
//    factor : facteur de grossissement
//    acm_edges : liste des arcs de l'arbre couvrant minimal
//    acm_cost : coût de l'arbre couvrant minimal
void draw_graph_acm(GtkWindowPhelma *win, graph_t graph, double factor, list_edge_t acm_edges, double acm_cost, acm_choice_t acm_choice);

// Dessine un arc dans la fenêtre graphique
// PARAMS :
//    win : fenêtre graphique
//    edge : arc à dessiner
//    x_start : coordonnée x du sommet de départ
//    y_start : coordonnée y du sommet de départ
//    x_end : coordonnée x du sommet d'arrivée
//    y_end : coordonnée y du sommet d'arrivée
//    factor : facteur de grossissement
//    offset_x : décalage en x
//    offset_y : décalage en y
void draw_edge(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y, acm_choice_t acm_choice);

void draw_edge_text(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y);

void draw_edge_prim_step(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y, int step);

void erase_window(GtkWindowPhelma *win);

// Efface un graphe de la fenêtre graphique
// PARAMS :
//    win : fenêtre graphique
//    graph : graphe à effacer
//    factor : facteur de grossissement
void erase_graph(GtkWindowPhelma *win, graph_t graph, double factor);

// Efface un sommet de la fenêtre graphique
// PARAMS :
//    win : fenêtre graphique
//    vertex : sommet à effacer
//    factor : facteur de grossissement
//    offset_x : décalage en x
//    offset_y : décalage en y
void erase_vertex(GtkWindowPhelma *win, vertex_t *vertex, double factor, double offset_x, double offset_y);

// Efface un arc de la fenêtre graphique
// PARAMS :
//    win : fenêtre graphique
//    edge : arc à effacer
//    x_start : coordonnée x du sommet de départ
//    y_start : coordonnée y du sommet de départ
//    x_end : coordonnée x du sommet d'arrivée
//    y_end : coordonnée y du sommet d'arrivée
//    factor : facteur de grossissement
//    offset_x : décalage en x
//    offset_y : décalage en y
void erase_edge(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y);

#endif
