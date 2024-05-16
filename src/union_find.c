#include "union_find.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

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
    assert(n<=len);
    /*if (p[n]==n) return n;
    return search_parent(p[n],p,len);
    */
// ci dessus est la version non optimisée

    if (p[n]==n) return n;// version optimisée (ie on modifie le parent du parent s'il n'est pas l'ancetre comme ça on les rend tous dans une meme classe d'equivalence que l'ancetre)
    p[n]=search_parent(p[n],p,len);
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
    int i=n;            // on initialise i à n
    while (p[i]!=i){    // tant que l'élément i n'est pas l'ancetre
        i=p[i];         // on le remplace par son parent
    }
    return i;           // on retourne l'ancetre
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
    NbrEl[j]=n;   */


    //la version ci-dessus est pour la version non optimisé (ie on ne modifie pas les parents au fur et à mesure de la recherche dans la fonction search_parent())


     p[j]=p[i];
   
}