#include "union_find.h"

// Création de la partition oû chaque élément est en début le parent de lui même
partition_t * partition_creation(int n){
    partition_t tab[n];
    for (int i=0;i<n;i++) tab[i]=i;
    return tab;
}
// la recherche du parent d'un élément si cet élément n'existe pas on retourne -1
unsigned int  search_parent(int n, partition_t * p){
    if (n>= strlen(p)){
        fprintf(stderr,"erreur %d n'appartient pas au graphe",n);
        return -1;
    }
    if (p[n]==n) return n;
    p[p[n]]=search_parent(p[n],p);
    
}
//la fusion de deux ensembles dont les représentants sont respectivement les éléments i et j
// fusionner revient à remplacer le parent de tous les éléments dont le représentant est j par i
partition_t * set_fusion(int i,int j,partition_t * p){
     if (i>= strlen(p) || j>=strlen(p)){
        fprintf(stderr,"erreur %d n'appartient pas au graphe",n);
        return p;
    }
    for (int k =0;k<strlen(p);k++){
        if (p[k]==j) p[k]=i;
    }
    return p        
}