#ifndef _UNION_FIND_H
#define _UNION_FIND_H
typedef int  partition_t ;
partition_t * partition_creation(int n);// création d'une partition initiale oû chaque élément est parent de lui même
int search_parent(int n, partition_t * p,int len); // cherche le parent de l'élément j dans la partition 
int search_parent_iter(int n, partition_t * p,int len);// cherche le parent de l'élément j dans la partition version itérative
void set_fusion( int i,int j,partition_t * p,int len,int* NbrEl);//la fusion de deux ensembles dont les représentants sont respectivement les éléments i et j
                                                                // NbrEl est un tableau qui stocke le cardinal de chaque ensemble
#endif
