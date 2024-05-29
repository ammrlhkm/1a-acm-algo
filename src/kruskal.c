#include "kruskal.h"
#include <time.h>

typedef int partition_t;

// Création de la partition oû chaque élément est en début le parent de lui même
partition_t * partition_creation(int n) {
    partition_t * tab=calloc(n,sizeof(*tab));
    if (tab==NULL) {
        fprintf(stderr,"erreur d'allocation dynamique du tableau");
        return NULL;
    }
    for (int i=0;i<n;i++) tab[i]=i;
    return tab;
}

// la recherche du parent d'un élément si cet élément n'existe pas on retourne -1
int search_parent(int n, partition_t * p,int len){
    assert(n<=len);

    /*if (p[n]==n) return n;
    return search_parent(p[n],p,len);
    */                                      // ci dessus est la version non optimisée
    
    if (p[n]==n) return n;                  // version optimisée (ie on modifie le parent du parent s'il n'est pas l'ancetre comme
    p[n]=search_parent(p[n],p,len);         // ça on les rend tous dans une meme classe d'equivalence que l'ancetre)
    return p[n];
}

// search parent iteratif version
// la recherche du parent d'un élément si cet élément n'existe pas on retourne -1
// PARAM :
// n : l'élément dont on cherche le parent
// p : le tableau des parents
// len : la taille du tableau
int search_parent_iter(int n, partition_t * p,int len){
    assert(n<=len);     // on verifie si l'élément n existe dans le tableau
    while(p[n] != n) {
        n = p[n];
        p[n] = p[p[n]];
    }
    return n;
}


//la fusion de deux ensembles dont les représentants sont respectivement les éléments i et j
// fusionner revient à remplacer le parent de tous les éléments dont le représentant est j par i
void set_fusion(int i,int j,partition_t * p,int len, int* NbrEl){
   /*   int n= NbrEl[i]+NbrEl[j];
    if (i>= len || j>=len){
        fprintf(stderr,"erreur %d ou %d n'appartient pas au graphe \n",i,j);
        
    }
    if(NbrEl[i]>NbrEl[j]){
        for (int k =0;k<len;k++){
            if (p[k]==j) p[k]=i;
        }
    }
    else {
        for (int k =0;k<len;k++){
            if (p[k]==i) p[k]=j;
        }
    }
    NbrEl[i]=n;
    NbrEl[j]=n; */
    
    // la version ci-dessus est pour la version non optimisé (ie on ne modifie pas les parents 
    // au fur et à mesure de la recherche dans la fonction search_parent())
    
    p[j]=p[i];
}

list_edge_t kruskalACM(graph_t g){
    
    edge_t * l = calloc(g->numOf_edges,sizeof(*l)) ;    // on intialise la liste avec les arcs du premier vertex
    
    list_edge_t acm=list_edge_new();    // initialisation du acm vide
    int j=0;
    list_edge_t x=NULL;
    for(int i=0;i<g->numOf_vertices;i++){   // on rassemble l'ensemble des listes dans l
        x=(g->data)[i].edges;
        
        while(x!=NULL){
            l[j]=x->val;
            x=x->next;
            j++;
        }
    }

    qsort(l, g->numOf_edges,sizeof(*l), edge_compare_champs) ;     // on trie l'ensemble des arcs par cout croissant

    partition_t * p = partition_creation(g->numOf_vertices);       // initialisation du tableau parent p[i] donne accés au parent de i 

    int * NbrEl = calloc(g->numOf_vertices, sizeof(*NbrEl));    // Nombre d'element de chaque ensemble (ie ancetre commun) 
                                                                // utilisé uniquement pour la version non optimisée
    
    for(int i=0;i<g->numOf_vertices;i++) NbrEl[i]=1;            // on initialise le cardinal de chaque ensemble à 1  
                                                                // utilisée uniquement pour la version non optimisée (voir la fonction set_fusion())

    int a,d;                                                    // a=arrival , d=deprature

    for (int i=0;i<g->numOf_edges;i++){
        
        d=search_parent_iter((l[i]).id_departure,p,g->numOf_vertices);
        a=search_parent_iter((l[i]).id_arrival,p,g->numOf_vertices);
     
        if (a!=d){ 
            acm=list_edge_add_first(acm,l[i]);              // on ajoute la valeur de cette arc à l 'acm
            set_fusion(d,a,p,g->numOf_vertices,NbrEl);      // on fusionne les deux ensembles
        }
    }

    // verfication de l'existence de l'acm
    int racine=search_parent(0,p,g->numOf_vertices);
    for(int i=0 ;i< g->numOf_vertices-1;i++){
        if(racine!=search_parent_iter(i, p, g->numOf_vertices)){
            free(NbrEl);
            free(p);
            free(l);
            free(acm);
            return NULL;
        }
    }

    //Libere la mémoire
    free(NbrEl);
    free(p);
    free(l);
    return acm;
}