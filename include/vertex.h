#ifndef _VERTEX_H
#define _VERTEX_H

#include "list_edge.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *name;
    double x, y;
    list_edge_t edges;
} vertex_t; // j'ai ajoute vertex comme ppointeur pour me faciliter des tâches après de test

// fonction qui créee un nouveau sommet étant donné un nom, longitude,latitude.
vertex_t vertex_new(char *Name, double X, double Y);

// fonction qui retourne 1 si le sommet est vide 0 sinon
int vertex_is_empty(vertex_t v);

// fonction qui supprime le sommet et retourne un pointeur null
void delete_vertex(vertex_t *v);

// fonction qui vérifie si le sommet est valide ie   
//   - si cost < 0 (on ne manipule que des graphes à valuation positive)
//   - si id_departure < 0
//   - si id_arrival < 07
// elle retourne 1 si valide 0 sinon
int vertex_is_valid(vertex_t v);

// fonction qui affiche tous les éléments du sommet
void vertex_print(vertex_t v);

// fonction qui ajoute un arc à un sommet (Nb: ajoute enfin )
void add_edge_to_vertex(vertex_t *v, edge_t e);

void vertex_del_first_edge(vertex_t *v);

// fonction qui chercher si un arc est dans l'ensemble des arcs qui partent du sommet s'il existe elle retourne un pointeur sur le maillon considéré sinon un pointeur null
list_edge_t find_edge_in_vertex(vertex_t *v, edge_t e);

// fonction qui ajoute un arc à un sommet et triedans l'ordre croissant  au même temps tous les arcs du sommet selon leurs coût
void orderedlist_edge_add_in_vertex(vertex_t *v, edge_t e);

double vertex_compare(vertex_t *v1, vertex_t *v2);

void vertex_swap(vertex_t *v1, vertex_t *v2);
#endif