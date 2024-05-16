#ifndef _GRAPH_H
#define _GRAPH_H

#include "vertex.h"

// Type graphe : essentiellement un tableau de sommets
// Notez qu’on propose de definir le type graph t comme un type pointeur.
typedef struct
{
  char *name;         // nom du graphe
  int numOf_vertices; // nombre de sommets
  int numOf_edges;    // nombre d’arcs
  vertex_t *data;     // tableau des sommets, alloué dynamiquement
} *graph_t;

// Cette fonction crée un nouveau graphe avec un nombre de sommets et d’arcs donné
// et en allouant dynamiquement le tableau des sommets (de taille nb_vertices).
// Elle renvoie un pointeur sur le graphe créé.
// Si le nombre de sommets ou le nombre d'arc sont négatif, la fonction
// affiche un message d’erreur sur la sortie d’erreur standard et renvoie NULL.
graph_t graph_new(int nb_vertices, int nb_edges, char *name);

// Cette fonction libère la mémoire allouée pour le graphe g.
void graph_delete(graph_t g);

// Cette fonction ajoute le sommet v au graphe g.
// Si le graphe g est NULL, la fonction affiche un message d’erreur sur la sortie
// d’erreur standard et renvoie NULL.
// Si le sommet v est NULL, la fonction affiche un message d’erreur sur la sortie
// d’erreur standard et renvoie le graphe g sans modification.
// La fonction renvoie le graphe g avec le sommet v ajouté.
graph_t graph_add_vertex(graph_t g, vertex_t *v, int id);

// Cette fonction ajoute un tableau de sommets v de taille size au graphe g.
// Si le graphe g est NULL, la fonction affiche un message d’erreur sur la sortie
// d’erreur standard et renvoie NULL.
// Si le tableau de sommets v est NULL, la fonction affiche un message d’erreur
// sur la sortie d’erreur standard et renvoie le graphe g sans modification.
// La fonction renvoie le graphe g avec les sommets v ajoutés.
graph_t graph_add_vertex_table(graph_t g, vertex_t **v, int size);

// Cette fonction renvoie le sommet de numéro i du graphe g.
// Si i n’est pas un numéro de sommet valide, la fonction affiche un message
// d’erreur sur la sortie d’erreur standard et renvoie NULL.
vertex_t graph_get_vertex(graph_t g, int i);

// Cette fonction affiche le graphe g sur la sortie standard.
void graph_print(graph_t g);

// Cette fonction récupère l'indice de sommet ayant l'arête de cout le plus faible
// pour le départ optimal de l'algorithme de Prim
int graph_get_idDepart_prim(graph_t g);

#endif