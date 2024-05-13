#include "phgtk.h"
#include <time.h>
#include "graph.h"
#include "kruskal.h"
#include "prim.h"
int main(){

    char str[512];
    char fichier[100];
    int tabX[11];
    double tabYKruskal[11];
    double tabYPrim[11];
    for(int i=0;i<11,i++){
    sprintf(str,"%d",i);
    graph_t g=read_graph_file("graphes/graphestr.txt");
    int IDdepart=graph_get_idDepart_prim(g);
    tabX[i]=g->numOf_vertices;
    list_edge_t acm;
    int nbr_vertices=g->numOf_vertices;
    double avant,apres;
    avant=clock(); acm=kruskalACM(g);apres=clock():
    tabYKruskal[i]=((double)apres-avant)/CLOCKS_PER_SEC;
    list_edge_delete(acm);
    avant=clock();acm=primACM(IDdepart,g); apres=clock();
    tabYPrim[i]=((double)apres-avant)/CLOCKS_PER_SEC;
    

    }

}