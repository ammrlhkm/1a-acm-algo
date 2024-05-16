#include "prim.h"
#include <limits.h>
#include <stdio.h>

int minCost(int cost[], int atraiter[], int len) {
    int min = INT_MAX, idx_min;
    for(int v = 0; v<len; v++) {
        if(atraiter[v]==1 && cost[v]<min) {
            min = cost[v];
            idx_min = v;
        }
    }
    return idx_min;
}

int atraiter_is_vide(int atraiter[], int len) {
    for(int i = 0; i<len; i++) 
        if(atraiter[i]!=0) return 0;
    return 1;
}

void print_list(int l[], int len, char *name) {
    fprintf(stderr, "%s : [", name);
    for(int i = 0; i<len; i++) {
        fprintf(stderr, " %d", l[i]);
    }
    fprintf(stderr, " ]\n");
}

list_edge_t primACM_array(int id_depart, graph_t g) {
    // initialisation : ensemble Atraiter, Atteint, cost, previous_edge
    int *atraiter = (int*)calloc(g->numOf_vertices, sizeof(*atraiter));
    int *atteint = (int*)calloc(g->numOf_vertices, sizeof(*atteint));
    int *cost = (int*)calloc(g->numOf_vertices, sizeof(*cost));
    edge_t *previous_edge = (edge_t*)calloc(g->numOf_vertices, sizeof(*previous_edge));
    int u;

    for (int i = 0; i < g->numOf_vertices; i++) {
        cost[i] = INT_MAX;
        previous_edge[i].cost = -1;
    }

    cost[id_depart] = 0;                                    // mettre le cout du sommet depart à 0
    atraiter[id_depart] = 1;                                // ajouter le sommet depart à Atraiter

    while(!atraiter_is_vide(atraiter, g->numOf_vertices)) {
        u = minCost(cost, atraiter, g->numOf_vertices);     // rechercher et supprimer le sommet u
        atraiter[u] = 0;                                    // de plus faible cout d'Atraiter

        atteint[u] = 1;                                     // mettre le sommet u dans Atteint

        for(list_edge_t lx = g->data[u].edges; !list_edge_is_empty(lx); lx = lx->next) {        // tous les arcs partant du sommet u
            if(atteint[lx->val.id_arrival]!=1 && lx->val.cost < cost[lx->val.id_arrival]) {     // l'arc u,v est plus petite que celle qui avait permis d'atteindre v avant ...
                cost[lx->val.id_arrival] = lx->val.cost;
                previous_edge[lx->val.id_arrival] = lx->val;
                atraiter[lx->val.id_arrival] = 1;           // ajouter le sommet v dans Atraiter
            }
        }
    }

    free(atraiter);
    free(atteint);

    list_edge_t acm = list_edge_new();

    // vérifier ACM
    for(int i=0; i<g->numOf_vertices; i++) {
        if(i==id_depart) continue;
        if(cost[i]==INT_MAX || previous_edge[i].cost==-1) { // si ACM n'existe pas
            free(cost);
            free(previous_edge);
            return acm;
        } 
    }

    // si ACM existe, on ajoute la liste des arcs composant l'acm
    for(int u= 0; u<g->numOf_vertices; u++) {
        if(previous_edge[u].cost!=-1) {
            acm = list_edge_add_first(acm, previous_edge[u]);
        }
    }

    free(cost);
    free(previous_edge);
    return acm;
}

list_edge_t primACM_binHeap(int id_depart, graph_t g) {
    // initialisation : ensemble Atraiter, Atteint, cost, previous_edge
    heap_t atraiter = heap_new(g->numOf_edges);
    int *atteint = (int*)calloc(g->numOf_vertices, sizeof(*atteint));
    int *cost = (int*)calloc(g->numOf_vertices, sizeof(*cost));
    edge_t *previous_edge = (edge_t*)calloc(g->numOf_vertices, sizeof(*previous_edge));
    int u;

    vertex_t v = vertex_new("Vaaa", 0, 0);
    edge_t e = edge_new(0, 0, 0);
    add_edge_to_vertex(&v, e);

    for (int i = 0; i < g->numOf_vertices; i++) {
        cost[i] = __INT_MAX__;
        previous_edge[i].cost = -1;
    }

    cost[id_depart] = 0;                            // mettre le cout du sommet depart à 0
    v.edges->val = g->data[id_depart].edges->val;
    v.edges->val.cost = 0;
    assert(heap_add(v, &atraiter));                 // ajouter le sommet depart à Atraiter

    while(!heap_is_empty(atraiter)) {
        u = heap_get_min(atraiter);                 // rechercher et supprimer le sommet u
        assert(heap_remove_min(&atraiter));         // de plus faible cout d'Atraiter

        atteint[u] = 1;                             // mettre le sommet u dans Atteint

        for(list_edge_t lx = g->data[u].edges; !list_edge_is_empty(lx); lx = lx->next) {            // tous les arcs partant du sommet u
            if(atteint[lx->val.id_arrival]!=1 && lx->val.cost < cost[lx->val.id_arrival]) {         // l'arc u,v est plus petite que celle qui avait permis d'atteindre v avant ...
                cost[lx->val.id_arrival] = lx->val.cost;
                previous_edge[lx->val.id_arrival] = lx->val;

                v.edges->val.id_departure = g->data[lx->val.id_arrival].edges->val.id_departure;
                v.edges->val.id_arrival = g->data[lx->val.id_arrival].edges->val.id_arrival;
                v.edges->val.cost = lx->val.cost;
                
                assert(heap_add(v, &atraiter));     // ajouter le sommet v dans Atraiter
            }
        }
    }
    
    v.edges = list_edge_delete(v.edges);
    assert(list_edge_is_empty(v.edges));
    heap_delete(&atraiter);
    vertex_delete(&v);
    free(atteint);

    list_edge_t acm = list_edge_new();
            
    // vérifier ACM
    for(int i=0; i<g->numOf_vertices; i++) {
        if(i==id_depart) continue;
        if(cost[i]==INT_MAX || previous_edge[i].cost==-1) { // si ACM n'existe pas
            free(cost);
            free(previous_edge);
            return acm;
        } 
    }
    
    // si ACM existe, on ajoute la liste des arcs composant l'acm
    for(int u= 0; u<g->numOf_vertices; u++) {
        if(previous_edge[u].cost!=-1) {
            acm = list_edge_add_first(acm, previous_edge[u]);
        }
    }

    free(cost);
    free(previous_edge);
    return acm;
}