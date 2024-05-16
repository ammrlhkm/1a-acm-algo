#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <heap_vertex.h>

void test_heap_vertex_basic() {
  heap_t r = heap_new(10);
  edge_t e;

  fprintf(stderr, "## Test des fonctions basiques du heap_vertex\n");

  fprintf(stderr, "<= Test : un tas est bien vide après sa création\n");
  assert( heap_is_empty(r) );
  assert( 0 == r.number );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "<= Test : après ajout d'élément(s) dans un tas, le nombre d'élément est correct\n");

  vertex_t v1 = vertex_new("Aaa", 0.500000, 0.950000);
  e = edge_new(1, 2, 3.5);
  add_edge_to_vertex(&v1, e);
  e = edge_new(1, 5, 2);
  add_edge_to_vertex(&v1, e);
  e = edge_new(1, 3, 7);
  add_edge_to_vertex(&v1, e);

  heap_add(v1, &r);
  assert( ! heap_is_empty(r) );
  assert( 1 == r.number );
  
  vertex_t v2 = vertex_new("Bbbb", 0.100000, 0.700000);
  e = edge_new(2, 1, 1.5);
  add_edge_to_vertex(&v2, e);
  e = edge_new(2, 3, 5);
  add_edge_to_vertex(&v2, e);

  heap_add(v2, &r);
  assert( ! heap_is_empty(r) );
  assert( 2 == r.number );

  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "Affichage du tas à 2 éléments : \n ");
  heap_print( r );

  printf("----------------------------------------------\n");
  printf("Liberation de tous les tas\n");
  printf("----------------------------------------------\n");
  vertex_delete(&v1);
  vertex_delete(&v2);
  heap_delete(&r);

  fprintf(stderr, "<= Test : le tas est libérée\n");
  assert( heap_is_empty(r) );
  fprintf(stderr, "=> Test passé avec succès\n" );
}

void test_heap_vertex_advanced() {
  heap_t r = heap_new(10);
  edge_t e;

  fprintf(stderr, "## Test des fonctions basiques du heap_vertex\n");

  fprintf(stderr, "<= Test : un tas est bien vide après sa création\n");
  assert( heap_is_empty(r) );
  assert( 0 == r.number );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "<= Test : après ajout d'élément(s) dans un tas, le nombre d'élément est correct\n");

  vertex_t v1 = vertex_new("Aaa", 0.500000, 0.950000);
  e = edge_new(1, 2, 3.5);
  add_edge_to_vertex(&v1, e);
  e = edge_new(1, 5, 4);
  add_edge_to_vertex(&v1, e);
  e = edge_new(1, 3, 7);
  add_edge_to_vertex(&v1, e);

  assert(heap_add(v1, &r));
  assert( ! heap_is_empty(r) );
  assert( 1 == r.number );
  
  vertex_t v2 = vertex_new("Baaa", 0.100000, 0.700000);
  e = edge_new(2, 1, 1.5);
  add_edge_to_vertex(&v2, e);
  e = edge_new(2, 3, 5);
  add_edge_to_vertex(&v2, e);

  assert(heap_add(v2, &r));
  assert( ! heap_is_empty(r) );
  assert( 2 == r.number );

  vertex_t v3 = vertex_new("Caaa", 0.500000, 0.700000);
  e = edge_new(3, 1, 2);
  add_edge_to_vertex(&v3, e);
  e = edge_new(3, 2, 10);
  add_edge_to_vertex(&v3, e);
  e = edge_new(3, 3, 6);
  add_edge_to_vertex(&v3, e);

  assert(heap_add(v3, &r));
  assert( ! heap_is_empty(r) );
  assert( 3 == r.number );

  vertex_t v4 = vertex_new("Daaa", 0.900000, 0.700000);
  e = edge_new(4, 1, 1);
  add_edge_to_vertex(&v4, e);
  e = edge_new(4, 3, 2);
  add_edge_to_vertex(&v4, e);

  assert(heap_add(v4, &r));
  assert( ! heap_is_empty(r) );
  assert( 4 == r.number );

  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "Affichage du tas à 4 éléments : \n ");
  heap_print( r );

  fprintf(stderr, "<= Test : Supprimation du sommet min\n");

  assert(heap_remove_min(&r));
  assert( ! heap_is_empty(r) );
  assert( 3 == r.number );

  fprintf(stderr, "Affichage du tas à 3 éléments : \n ");
  heap_print( r );

  fprintf(stderr, "=> Test passé avec succès\n" );

  printf("----------------------------------------------\n");
  printf("Liberation de tous les tas\n");
  printf("----------------------------------------------\n");
  vertex_delete(&v1);
  vertex_delete(&v2);
  vertex_delete(&v3);
  vertex_delete(&v4);
  heap_delete(&r);

  fprintf(stderr, "<= Test : le tas est libérée\n");
  assert( heap_is_empty(r) );
  fprintf(stderr, "=> Test passé avec succès\n" );
}

int main() {
  test_heap_vertex_basic();
  test_heap_vertex_advanced();

  fprintf(stderr, "Tests du fichier 08_heap_vertex.c passés avec succès\n");

  return EXIT_SUCCESS;
}
