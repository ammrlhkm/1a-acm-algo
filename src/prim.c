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

int atraiter_is_vide(int atraiter[]) {
    for(int i = 0; i<8; i++) 
        if(atraiter[i]!=0) return 0;
    return 1;
}

list_edge_t primACM(int id_depart, graph_t g) {
    int *atraiter = (int*)calloc(g->numOf_vertices, sizeof(*atraiter));
    int *atteint = (int*)calloc(g->numOf_vertices, sizeof(*atteint));
    int *cost = (int*)calloc(g->numOf_vertices, sizeof(*cost));
    edge_t *previous_edge = (edge_t*)calloc(g->numOf_vertices, sizeof(*previous_edge));
    int u;

    for (int i = 0; i < g->numOf_vertices; i++) {
        cost[i] = INT_MAX;
        previous_edge[i].cost = -1;
    }

    cost[id_depart] = 0;
    atraiter[id_depart] = 1;

    while(!atraiter_is_vide(atraiter)) {
        u = minCost(cost, atraiter, g->numOf_vertices);
        atraiter[u] = 0;
        atteint[u] = 1;
        for(list_edge_t lx = g->data[u]->edges; !list_edge_is_empty(lx); lx = lx->next) {
            if(atteint[lx->val.id_arrival]!=1 && lx->val.cost < cost[lx->val.id_arrival]) {
                cost[lx->val.id_arrival] = lx->val.cost;
                previous_edge[lx->val.id_arrival] = lx->val;
                atraiter[lx->val.id_arrival] = 1;
            }
        }
    }

    list_edge_t acm = list_edge_new();
    for(int u= 0; u<g->numOf_vertices; u++) {
        if(previous_edge[u].cost!=-1) {
            acm = list_edge_add_first(acm, previous_edge[u]);
        }
    }
    
    free(atraiter);
    free(atteint);
    free(cost);
    free(previous_edge);
    return acm;
}