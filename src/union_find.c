#include "union_find.h"
#include <stdio.h>
#include <stdlib.h>

// Création de la partition oû chaque élément est en début le parent de lui même
partition_t * partition_creation(int n){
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
  /*   if (n>= len){
        fprintf(stderr,"erreur %d n'appartient pas au graphe \n",n);
        return len+1;
    } */
    if (p[n]==n) return n;
    p[n]=search_parent(p[n],p,len);
    return search_parent(p[n],p,len);
     }
//la fusion de deux ensembles dont les représentants sont respectivement les éléments i et j
// fusionner revient à remplacer le parent de tous les éléments dont le représentant est j par i
void set_fusion(int i,int j,partition_t * p,int len, int* NbrEl){
    int n= NbrEl[i]+NbrEl[j];
     if (i>= len || j>=len){
        fprintf(stderr,"erreur %d ou %d n'appartient pas au graphe \n",i,j);
        return ;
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
    NbrEl[j]=n;
   
}