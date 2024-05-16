#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "edge.h"

edge_t edge_new(int id_departure, int id_arrival, double cost) {
  edge_t e;
  
  if ( id_departure < 0 || id_arrival < 0 || cost < 0) {
    fprintf(stderr, "edge_new : invalid parameters\n");
    e.id_departure = -1;
    e.id_arrival   = -1;
    e.cost         = -1;
    return e;
  }
  
  e.id_departure = id_departure ;
  e.id_arrival   = id_arrival ;
  e.cost         = cost ;
  
  return e;
}

int edge_is_valid(edge_t e) {
  return e.id_departure >= 0 && e.id_arrival >= 0 && e.cost >= 0;  
}

void edge_print(edge_t e) { 
  printf("[ Departure:%d ; Arrival:%d ; Cost:%lf ]", 
    e.id_departure, 
    e.id_arrival, 
    e.cost);
}

int edge_equal(edge_t* e1, edge_t* e2) {
  return (  e1->id_arrival==e2->id_arrival
    &&  e1->id_departure==e2->id_departure
    &&  e1->cost==e2->cost);
}

int edge_compare(edge_t* e1, edge_t* e2) {
  return e1->cost-e2->cost;
}

void edge_swap(edge_t* e1, edge_t* e2) {
  edge_t tmp;

  memcpy(&tmp,e1,sizeof(tmp));
  memcpy(e1,e2,sizeof(tmp));
  memcpy(e2,&tmp,sizeof(tmp));
}
int edge_compare_champs(const void * a,const void * b){
  const edge_t * el1=(const edge_t *)a;
  const edge_t * el2=(const edge_t *)b;
  if (el1->cost < el2->cost) return -1;
  if(el1->cost > el2->cost) return 1;
  return 0;
}