#include "kruskal.h"
#include <time.h>

list_edge_t kruskalACM(graph_t g){
    
    edge_t * l = calloc(2*g->numOf_egdes,sizeof(*l)) ;// on intialise la liste avec les arcs du premier vertex
    
    
    list_edge_t acm=list_edge_new();// initialisation du acm vide
    int j=0;
    list_edge_t x=NULL;
    for(int i=0;i<g->numOf_vertices;i++){ // on rassemble l'ensemble des listes dans l
        x=(g->data)[i].edges;
        
        while(x!=NULL){
            l[j]=x->val;
            x=x->next;
            j++;
        }
         
    }
    qsort(l,2*g->numOf_egdes,sizeof(*l),compare_champs) ;//on trie l'ensemble des arcs par cout croissant

    partition_t * p=partition_creation(g->numOf_vertices); //initialisation du tableau parent p[i] donne accés au parent de i 

    int NbrEl[g->numOf_vertices];//Nombre d'element de chaque ensemble (ie ancetre commun) 
                                // utilisé uniquement pour la version non optimisée
    
    for(int i=0;i<g->numOf_vertices;i++) NbrEl[i]=1;//on initialise le cardinal de chaque ensemble à 1  
                                                    // utilisée uniquement pour la version non optimisée (voir la fonction set_fusion())

    int a,d;// a=arrival , d=deprature

    for (int i=0;i<2*g->numOf_egdes;i++){
        
        d=search_parent((l[i]).id_departure,p,g->numOf_vertices);
        a=search_parent((l[i]).id_arrival,p,g->numOf_vertices);
     
        if (a!=d){ // a et d non identique 
        
            acm=list_edge_add_first(acm,l[i]);// on ajoute la valeur de cette arc à l 'acm
            set_fusion(d,a,p,g->numOf_vertices,NbrEl); // on fusionne les deux ensembles
    }
    }
    //verfication de l'existence de l'acm
    for(int i=0 ;i< g->numOf_vertices-1;i++){
        if(search_parent(i,p,g->numOf_vertices)!=search_parent(i+1,p,g->numOf_vertices)){
            fprintf(stderr,"l'acm n'existe pas le graphe fourni n'est pas connexe \n"); 
            free(p);
            free(l);
            list_edge_delete(acm);
            return NULL;
        }
    }
    //Libere la mémoire
    free(p);
    free(l);

    return acm;
}