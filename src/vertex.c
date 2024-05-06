#include "vertex.h"
#include <string.h>

// création d'un sommet
vertex_t vertex_new(char *Name, double X, double Y)
{
    vertex_t v = NULL;
    v = (vertex_t)malloc(sizeof(*v));
    if (v == NULL)
    {
        fprintf(stderr, "vertex_new : error allocating vertex\n");
        return NULL;
    }
    v->name = strdup(Name);
    v->x = X;
    v->y = Y;
    v->edges = list_edge_new();
    return v;
}

// vérification si le sommet est vide ou non
int vertex_is_empty(vertex_t v)
{
    return list_edge_is_empty(v->edges); // un sommet est nul s'il ne posséde pas d'arc on admet cette convetion pour le moment jusquà preuve du contraire
}

// libération du sommet
vertex_t delete_vertex(vertex_t v)
{
    list_edge_delete(v->edges); // on libére d'abord la liste des arcs
    free(v->name);              // on libére le nom
    free(v);                    // on libére après le sommet
    return NULL;
}

// vérification de la validité du sommet
int vertex_is_valid(vertex_t v)
{
    assert(v != NULL);
    list_edge_t p = v->edges;
    while (p != NULL)
    {
        if (!edge_is_valid(p->val))
        { // on vérifie si tous les arcs sont valides
            return 0;
        }
        p = p->next;
    }
    return 1;
}

// affichage des éléments du sommet
void vertex_print(vertex_t v)
{
    assert(v != NULL);
    printf("Vertex : %s \n", v->name);
    printf("Longitude: %f\tLatitude: %f\n", v->x, v->y);
    printf("Edges list :");
    list_edge_print(v->edges);
}

// l'ajout d'un arc à un sommet
vertex_t add_edge_to_vertex(vertex_t v, edge_t e)
{
    assert(v != NULL);
    v->edges = list_edge_add_last(v->edges, e);
    // REVIEW: Utiliser list_edge_add_first plutôt que list_edge_add_last?
    return v;
}

// recherche d'un arc dans un sommet
list_edge_t find_edge_in_vertex(vertex_t v, edge_t e)
{
    assert(v != NULL);
    return list_edge_find(v->edges, e);
}

// trie des arcs d'un sommet après l'ajout en fin du sommet
vertex_t orderedlist_edge_add_in_vertex(vertex_t v, edge_t e)
{
    assert(v != NULL);
    v->edges = orderedlist_edge_add(v->edges, e);
    return v;
}
