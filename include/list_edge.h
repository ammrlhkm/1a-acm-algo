#ifndef _LIST_EDGE_H
#define _LIST_EDGE_H

#include <stddef.h>

#include "edge.h"

// Définitinon du type liste d'arcs
typedef struct _link_edge {
  edge_t val; 
  struct _link_edge *next; 
} * list_edge_t;

// Création d'une liste vide
list_edge_t list_edge_new();

// Retourne true si la liste l est vide
int list_edge_is_empty(list_edge_t l);

// Ajoute l'arc e à la liste l 
// et retourne la nouvelle liste, 
// ou NULL en cas d'erreur
list_edge_t list_edge_add_first(list_edge_t l, edge_t e);

// Retourne le nombre d'éléments de la liste l
size_t list_edge_length(list_edge_t l);

// Affiche les arcs de la liste l
void list_edge_print(list_edge_t l);

// Retourne l'élément en tête de liste
// PRECONDITION : liste non vide
edge_t list_edge_first(list_edge_t l);

// Retourne le reste de la liste
// PRECONDITION : liste non vide
list_edge_t list_edge_next(list_edge_t l);

// Supprime l'arc en-tête de liste
// et retourne la nouvelle liste,
// PRECONDITION : liste non-vide
list_edge_t list_edge_del_first(list_edge_t l);

// Retourne un pointeur sur le premier maillon contenant e,
// ou NULL si e n'est pas dans la liste
list_edge_t list_edge_find(list_edge_t l, edge_t e);

// Libère toute la liste et retourne une liste vide
list_edge_t list_edge_delete(list_edge_t l);

// Compte le nombre de e dans la liste
int list_edge_count(list_edge_t l, edge_t e) ;

// Ajoute en fin de liste
list_edge_t list_edge_add_last(list_edge_t l, edge_t e) ;

// Concatene 2 listes
list_edge_t list_edge_concat(list_edge_t l1, list_edge_t l2);

// Clone une liste
list_edge_t list_edge_copy(list_edge_t l);

// Insere l'arc e dasn la liste l en respectant
// l'ordre croissant des coût
list_edge_t orderedlist_edge_add(list_edge_t l, edge_t e);

// Libère l'élement n dans la liste
list_edge_t list_edge_remove_n(list_edge_t l, int n);

// Trier les arcs de liste en respectant
// l'ordre croissant des coût
list_edge_t list_edge_sort(list_edge_t l);

int list_edge_total_cost(list_edge_t l);
list_edge_t get_middle(list_edge_t l);
list_edge_t merge(list_edge_t l1,list_edge_t l2);
list_edge_t merge_sort(list_edge_t l);

#endif
