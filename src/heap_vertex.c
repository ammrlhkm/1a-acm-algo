#include "heap_vertex.h"
#include <assert.h>
#include <stdio.h>

heap_t heap_new(int m) {
  heap_t tas;
  assert(m>0);
  tas.number = 0;
  tas.max_size = 0;
  
  tas.vertex = calloc(m, sizeof(*tas.vertex));
  if(tas.vertex==NULL) {
    fprintf(stderr, "Fatal: Unable to allocate new val list heap.\n" );
    return tas;
  }
  
  edge_t e = edge_new(0, 0, 0);
  for(int i = 0; i<m; i++) {
    tas.vertex[i].edges = list_edge_new();
    tas.vertex[i].edges = list_edge_add_first(tas.vertex[i].edges, e);
  }

  tas.max_size = m;
  return tas;
}

int heap_is_empty(heap_t tas) {
  return tas.number==0;
}

int heap_add(vertex_t valeur, heap_t* ptas) {
  assert(ptas!=NULL);
  assert(ptas->max_size>0);
  assert(ptas->vertex!=NULL);
  if(ptas->max_size==ptas->number) return 0; 
  
  int j, i = ptas->number;

  ptas->vertex[i].name = valeur.name;
  ptas->vertex[i].x = valeur.x;
  ptas->vertex[i].y = valeur.y;
  ptas->vertex[i].edges->val.cost = valeur.edges->val.cost;
  ptas->vertex[i].edges->val.id_departure = valeur.edges->val.id_departure;
  ptas->vertex[i].edges->val.id_arrival = valeur.edges->val.id_arrival;

  // printf("\ni = %d\n", i);
  // list_edge_print(ptas->vertex[i].edges);

  ptas->number++;

  while(i>0) {
    j = HEAP_FATHER(i);
    if(edge_compare(&ptas->vertex[i].edges->val, &ptas->vertex[j].edges->val)<0) {
      edge_swap(&ptas->vertex[i].edges->val, &ptas->vertex[j].edges->val);
      i = j;
    }
    else break;
  }
  return 1;
}

int heap_get_min(heap_t tas) {
  assert(tas.vertex!=NULL);
  return tas.vertex[0].edges->val.id_departure;
}

int heap_smallest_son(heap_t tas, int indice) {
  assert(tas.vertex!=NULL);
  assert(indice>=0);
  assert(indice<tas.max_size);

  int left = HEAP_LEFTSON(indice);
  int right = HEAP_RIGHTSON(indice);
  if((HEAP_LEFTSON(indice))>tas.number) return -1;
  if(left == tas.number-1 || edge_compare(&tas.vertex[left].edges->val, &tas.vertex[right].edges->val)<0) return left;
  else return right;
}

int heap_remove_min(heap_t* ptas) {
  assert(ptas!=NULL);
  assert(ptas->max_size>0);
  assert(ptas->vertex!=NULL);
  if(ptas->number==0) return 0;

  int j, i = 0;
  ptas->vertex[i].edges->val = ptas->vertex[--(ptas->number)].edges->val;

  while(HEAP_LEFTSON(i)<ptas->number) { // tant que i n'est pas une feuille (pas de fils)
    j = heap_smallest_son(*ptas, i);
    if(edge_compare(&ptas->vertex[j].edges->val, &ptas->vertex[i].edges->val)<0) {
      edge_swap(&ptas->vertex[j].edges->val, &ptas->vertex[i].edges->val);
      i = j;
    }
    else break;
  }
  return 1;
}

void heap_delete(heap_t* ptas) {
  assert(ptas!=NULL);
  assert(ptas->max_size>0);
  assert(ptas->vertex!=NULL);

  for(int i = 0; i<ptas->max_size; i++) {
    ptas->vertex[i].edges = list_edge_delete(ptas->vertex[i].edges);
  }

  free(ptas->vertex);
  ptas->max_size = 0;
  ptas->number = 0;
}

int heap_verification(heap_t tas) {
  int i;
  for (i=0; i<tas.number/2; i++) {
    if (edge_compare(&tas.vertex[i].edges->val, &tas.vertex[HEAP_LEFTSON(i)].edges->val)<0) {
      return 0;
    }
    if (HEAP_RIGHTSON(i)<tas.number && tas.vertex[i].edges->val.cost>tas.vertex[HEAP_RIGHTSON(i)].edges->val.cost){
      return 0;
    }
  }
  return 1;
}

// Affiche le tas
void heap_print(heap_t tas) {
  fprintf(stderr, "Vertex heap : [\n");
  for(int i = 0; i<tas.number; i++ ) vertex_print(tas.vertex[i]);
  puts("]");
}