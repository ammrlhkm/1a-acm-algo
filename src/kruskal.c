#include "kruskal.h"
#include <time.h>

<<<<<<< HEAD
list_edge_t kruskalACM(graph_t g){
    list_edge_t l = list_edge_copy((g->data)[0].edges); // on intialise la liste avec les arcs du premier vertex

    list_edge_t acm=list_edge_new();// initialisation du acm vide


    for(int i=1;i<g->numOf_vertices;i++){
        l=list_edge_concat(l,list_edge_copy((g->data)[i].edges)); // on rassemble l'ensemble des listes dans l
=======
 list_edge_t kruskalACM(graph_t g){
     list_edge_t l=NULL;
    
    // on intialise la liste avec les arcs du premier vertex
    list_edge_t acm=list_edge_new();// initialisation du acm vide
    double avant=clock();
    
    for(int i=0;i<g->numOf_vertices;i++){
        l=list_edge_concat(l,(g->data)[i]->edges); // on rassemble l'ensemble des listes dans l
>>>>>>> af6609a (Krsukal optimisation)
    }
     l=merge_sort(l);
    
    //on trie l'ensemble des arcs par cout croissant
    

    partition_t * p=partition_creation(g->numOf_vertices); //initialisation du tableau parent p[i] donne accés au parent de i 

    int NbrEl[g->numOf_vertices];//Nombre d'element de chaque ensemble (ie ancetre commun)

    for(int i=0;i<g->numOf_vertices;i++) NbrEl[i]=1;//on initialise le cardinal de chaque ensemble à 1  

    int a,d;// a=arrival , d=deprature
    for (list_edge_t arrete=l;NULL!=arrete;arrete=arrete->next){
        d=search_parent((arrete->val).id_departure,p,g->numOf_vertices);
        a=search_parent((arrete->val).id_arrival,p,g->numOf_vertices);
        if (a!=d){ // a et d non identique 
            acm=list_edge_add_last(acm,arrete->val);// on ajoute la valeur de cette arc à l 'acm
            set_fusion(d,a,p,g->numOf_vertices,NbrEl); // on fusionne les deux ensembles
            }
    }
<<<<<<< HEAD

    //Libere la mémoire
=======
    double apres=clock();
    printf("%f \n",((double)apres-avant)/CLOCKS_PER_SEC);
    free(p);
    return acm;  
 
// version puissante uncomment si vous voulez l'utiliser


/* list_edge_t l=calloc(1,sizeof(*l));
double avant,apres;
    
    // on intialise la liste avec les arcs du premier vertex

    list_edge_t acm=list_edge_new();// initialisation du acm vide

    avant=clock();
    for(int i=0;i<g->numOf_vertices;i++){

        for(list_edge_t p=(g->data)[i]->edges;p!=NULL;p=p->next){
            l=orderedlist_edge_add(l,p->val);
        }
         // on rassemble l'ensemble des listes dans l
    }
    apres=clock();
    printf("%f\n",((double)apres-avant)/CLOCKS_PER_SEC);
 //on trie l'ensemble des arcs par cout croissant

    partition_t * p=partition_creation(g->numOf_vertices); //initialisation du tableau parent p[i] donne accés au parent de i 

    int NbrEl[g->numOf_vertices];//Nombre d'element de chaque ensemble (ie ancetre commun)

    for(int i=0;i<g->numOf_vertices;i++) NbrEl[i]=1;//on initialise le cardinal de chaque ensemble à 1  

    int a,d;// a=arrival , d=deprature
    avant=clock();
    for (list_edge_t arrete=l;NULL!=arrete;arrete=arrete->next){
        d=search_parent((arrete->val).id_departure,p,g->numOf_vertices);
        a=search_parent((arrete->val).id_arrival,p,g->numOf_vertices);
        if (a!=d){ // a et d non identique 
            acm=list_edge_add_last(acm,arrete->val);// on ajoute la valeur de cette arc à l 'acm
            set_fusion(d,a,p,g->numOf_vertices,NbrEl); // on fusionne les deux ensembles
            }
    }
    apres=clock();
    printf("%f\n",((double)apres-avant)/CLOCKS_PER_SEC);
>>>>>>> af6609a (Krsukal optimisation)
    free(p);
    list_edge_delete(l);

    return acm;
<<<<<<< HEAD
}
=======

*/
} 
>>>>>>> af6609a (Krsukal optimisation)
