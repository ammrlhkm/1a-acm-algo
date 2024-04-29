#ifndef _UNION_FIND_H
#define UNION_FIND_H
typedef int  partition_t ;
partition_t * partition_creation(int n);// création d'une partition initiale oû chaque élément est parent de lui même
int search_parent(int n, partition_t p); // cherche le parent de l'élément j dans la partition 
partition_t * set_fusion( int i,int j,partiton_t p);//la fusion de deux ensembles dont les représentants sont respectivement les éléments i et j
#endif