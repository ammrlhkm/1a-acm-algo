#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"

graph_t graph_new(int nb_vertices, int nb_edges, char *name)
{
    if (nb_vertices <= 0 || nb_edges <= 0)
    {
        fprintf(stderr, "graph_new : error, negative number of vertices or edges\n");
        return NULL;
    }
    if (NULL == name)
    {
        fprintf(stderr, "graph_new : error, name is null\n");
        return NULL;
    }
    graph_t g = calloc(1, sizeof(*g));
    if (NULL == g)
    {
        fprintf(stderr, "graph_new : error allocating graph\n");
        return NULL;
    }
    g->name = strdup(name);
    g->numOf_vertices = nb_vertices;
    g->numOf_egdes = nb_edges;
    g->data = calloc(nb_vertices, sizeof(*g->data));
    if (NULL == g->data)
    {
        fprintf(stderr, "graph_new : error allocating vertices\n");
        free(g);
        return NULL;
    }
    return g;
}

void graph_delete(graph_t g)
{
    if (NULL == g)
        return;
    
    free(g->name);

    for (int i = 0; i < g->numOf_vertices; i++)
    {
        delete_vertex(&g->data[i]);
    }
    free(g->data);
    free(g);
}

graph_t graph_add_vertex(graph_t g, vertex_t *v, int id)
{
    if (NULL == g)
    {
        fprintf(stderr, "graph add_vertex : error, graph is null\n");
        return NULL;
    }
    if (NULL == v)
    {
        fprintf(stderr, "graph add_vertex : error, vertex is null\n");
        return g;
    }
    if (id < 0 || id >= g->numOf_vertices)
    {
        fprintf(stderr, "graph add_vertex : error, invalid vertex number\n");
        return g;
    }
    g->data[id] = *v;
    return g;
}

graph_t graph_add_vertex_table(graph_t g, vertex_t **v, int size)
{
    if (NULL == g)
    {
        fprintf(stderr, "graph add_vertex_table : error, graph is null\n");
        return NULL;
    }
    if (NULL == v)
    {
        fprintf(stderr, "graph add_vertex_table : error, vertex table is null\n");
        return g;
    }
    for (int i = 0; i < size; i++)
    {
        g->data[i] = *v[i];
    }
    return g;
}

vertex_t graph_get_vertex(graph_t g, int i)
{
    if (i < 0 || i >= g->numOf_vertices)
    {
        fprintf(stderr, "graph_get_vertex : error, invalid vertex number\n");
        exit(0);
        // return NULL;
    }
    return g->data[i];
}

void graph_print(graph_t g)
{
    if (NULL == g)
        return;

    printf("Graph with %d vertices and %d edges\n", g->numOf_vertices, g->numOf_egdes);

    // Print all vertices
    for (int i = 0; i < g->numOf_vertices; i++)
    {
        vertex_print(g->data[i]);
    }
    // Print all edges
    /*
    for (int i = 0; i < g->numOf_vertices; i++)
    {
        list_edge_print(g->data[i]->edges);
    }
    */
}

int graph_get_idDepart_prim(graph_t g) {
    assert(g!= NULL);
    int min = __INT_MAX__, idDepart;
    for(int v = 0; v<g->numOf_vertices; v++) {
        for(list_edge_t le = g->data[v].edges; !list_edge_is_empty(le); le = le->next) {
            if(le->val.cost < min) {
                min = le->val.cost;
                idDepart = v;
            }
        }
    }
    return idDepart;
}