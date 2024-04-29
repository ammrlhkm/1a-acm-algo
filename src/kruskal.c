#include "list_edge.h"
#include "union_find.h"
list_edge_t kruskalACM(graphe_t g){
    list_edge_t l=data[0]->edges;
    list_edge_t acm=list_edge_new();
    for(int i=1;i<g->numOf_egdes;i++){
        l=list_edge_concat(l,data[i]->edges);
    }
    list_edge_sort(l);
    partition_t * p=partition_creation(g->numOf_vertices);
    list_edge_t arrete=l;
    int a,d;
    for (arrete=l;arrete!=NULL;arrete=arrete->next){
        a=search_parent(arrete->val.id_arreteival,p);
        d=search_parent(arrete->val.id_departure,p);
        if (a!=d){
            list_edge_add_last(acm,arrete);
            set_fusion(a,d,p);
        }
    }
    return acm;



}
int main(){

}