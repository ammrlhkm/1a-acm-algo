#include "vertex.h"
#include <string.h>

// création d'un sommet
vertex_t vertex_new(char *name, double x, double y) {
    assert(name!=NULL);

    vertex_t v;
    v.name = strdup(name);
    v.x = x;
    v.y = y;
    v.edges = list_edge_new();
    return v;
}

// vérification si le sommet est vide ou non
int vertex_is_empty(vertex_t v) {
    return list_edge_is_empty(v.edges); // un sommet est nul s'il ne posséde pas d'arc on admet cette convetion pour le moment jusquà preuve du contraire
}

// libération du sommet
void delete_vertex(vertex_t *v) {
    assert(v != NULL);
    list_edge_delete(v->edges); // on libére d'abord la liste des arcs
    free(v->name); // on libére le nom du sommet
    return;
}

// vérification de la validité du sommet
int vertex_is_valid(vertex_t v) {
    list_edge_t p = v.edges;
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
void vertex_print(vertex_t v) {
    // assert(v != NULL);
    printf("Vertex : %s \n", v.name);
    printf("Longitude: %lf\tLatitude: %lf\n", v.x, v.y);
    if(list_edge_is_empty(v.edges)) printf("No edges\n");
    else printf("Edges list :"); list_edge_print(v.edges);
    return;
}

// l'ajout d'un arc à un sommet
void add_edge_to_vertex(vertex_t *v, edge_t e) {
    assert(v != NULL);
    v->edges = list_edge_add_first(v->edges, e);
    return;
}

void vertex_del_first_edge(vertex_t *v) {
    assert(v != NULL);
    v->edges = list_edge_del_first(v->edges);
}

// recherche d'un arc dans un sommet
list_edge_t find_edge_in_vertex(vertex_t *v, edge_t e) {
    assert(v != NULL);
    return list_edge_find(v->edges, e);
}

// trie des arcs d'un sommet après l'ajout en fin du sommet
void orderedlist_edge_add_in_vertex(vertex_t *v, edge_t e) {
    assert(v != NULL);
    v->edges = orderedlist_edge_add(v->edges, e);
    return;
}

double vertex_compare(vertex_t *v1, vertex_t *v2) {
    return v1->edges->val.cost-v2->edges->val.cost;
}

void vertex_swap(vertex_t *v1, vertex_t *v2) {
    vertex_t tmp;

    memcpy(&tmp,v1,sizeof(tmp));
    memcpy(v1,v2,sizeof(tmp));
    memcpy(v2,&tmp,sizeof(tmp));
}