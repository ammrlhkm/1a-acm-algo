#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <edge.h>
#include <list_edge.h>

void test_list_edge_basic() {
  list_edge_t l;
  edge_t e;

  fprintf(stderr, "## Test des fonctions basiques du module list_edge\n");

  fprintf(stderr, "<= Test : une liste est bien vide après sa création\n");
  l = list_edge_new();
  assert( list_edge_is_empty(l) );
  assert( 0 == list_edge_length(l) );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "<= Test : après ajout d'élément(s) dans une liste, le nombre d'élément est correct\n");

  e = edge_new(1, 2, 3.5);
  l = list_edge_add_first(l, e);
  assert( ! list_edge_is_empty(l) );
  assert( 1 == list_edge_length(l) );

  e = edge_new(4, 5, 6.5);
  l = list_edge_add_first(l, e);
  assert( ! list_edge_is_empty(l) );
  assert( 2 == list_edge_length(l) );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "Affichage de la liste à 2 éléments : \n ");
  list_edge_print( l );

  printf("----------------------------------------------\n");
  printf("Liberation de toutes les listes\n");
  printf("----------------------------------------------\n");
  l=list_edge_delete(l);

  fprintf(stderr, "<= Test : la liste est libérée\n");
  assert( list_edge_is_empty(l) );
  fprintf(stderr, "=> Test passé avec succès\n" );
}

void test_list_edge_advanced() {
  list_edge_t l, ltemp;
  edge_t e, etemp;
  
  fprintf(stderr, "## Test des fonctions avancées du module list_edge\n");
  l = list_edge_new();
  e = edge_new(3, 1, 4); l = list_edge_add_first(l, e);
  e = edge_new(2, 3, 3); l = list_edge_add_first(l, e);
  e = edge_new(1, 2, 5); l = list_edge_add_first(l, e);

  fprintf(stderr, "Affichage de la liste à 3 éléments : \n ");
  list_edge_print( l );

  fprintf(stderr, "<= Test : le premier arc est bien (1, 2, 5)\n");
  e = edge_new(1, 2, 5);
  etemp = list_edge_first(l);
  assert( edge_equal(&e, &etemp) );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "<= Test : le prochain arc est bien (2, 3, 3)\n");
  e = edge_new(2, 3, 3);
  ltemp = list_edge_next(l);
  etemp = ltemp->val;
  assert( edge_equal(&e, &etemp) );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "<= Test : le premier arc est bien supprimé\n");
  l = list_edge_del_first(l);
  etemp = l->val;
  assert( edge_equal(&e, &etemp) );
  assert( 2 == list_edge_length(l) );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "<= Test : l'ajout d'un arc (2, 3, 3) en fin de la liste\n");
  l = list_edge_add_last(l, e);
  etemp = l->next->next->val;
  assert( edge_equal(&e, &etemp) );
  assert( 3 == list_edge_length(l) );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "<= Test : chercher l'arc (3, 1, 4)\n");
  e = edge_new(3, 1, 4);
  ltemp = list_edge_find(l, e);
  etemp = ltemp->val;
  assert( edge_equal(&e, &etemp) );
  assert( 2 == list_edge_length(ltemp) );
  fprintf(stderr, "=> Test passé avec succès\n" );

  fprintf(stderr, "<= Test : compter l'arc (2, 3, 3) dans la liste\n");
  e = edge_new(2, 3, 3);
  assert( 2 == list_edge_count(l, e) );
  fprintf(stderr, "=> Test passé avec succès\n" );

  printf("----------------------------------------------\n");
  printf("Liberation de toutes les listes\n");
  printf("----------------------------------------------\n");
  l=list_edge_delete(l);

  fprintf(stderr, "<= Test : la liste est libérée\n");
  assert( list_edge_is_empty(l) );
  fprintf(stderr, "=> Test passé avec succès\n" );
}

void test_list_edge_ordered() {
  edge_t e; list_edge_t l;
  l=list_edge_new();
  printf("----------------------------------------------\n");
  printf("test de l'ajout avec ordre de cout d'un arc et de l'affichage\n");
  printf("----------------------------------------------\n");
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  printf("-------------------------------\n");
  e.id_arrival=1; e.id_departure=2; e.cost=10;
  printf("Ajout avec ordre de cout : "); edge_print(e); puts("");
  l=orderedlist_edge_add(l, e);
  printf("Liste l : ");    list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  printf("-------------------------------\n");
  e.id_arrival=1; e.id_departure=3; e.cost=8;
  printf("Ajout avec ordre de cout : "); edge_print(e); puts("");
  l=orderedlist_edge_add(l, e);
  printf("Liste l : ");    list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  printf("-------------------------------\n");
  e.id_arrival=2; e.id_departure=4; e.cost=12;
  printf("Ajout avec ordre de cout : "); edge_print(e); puts("");
  l=orderedlist_edge_add(l, e);
  printf("Liste l : ");    list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  printf("-------------------------------\n");
  e.id_arrival=3; e.id_departure=5; e.cost=4;
  printf("Ajout avec ordre de cout : "); edge_print(e); puts("");
  l=orderedlist_edge_add(l, e);
  printf("Liste l : ");    list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  printf("-------------------------------\n");
  e.id_arrival=3; e.id_departure=4; e.cost=7;
  printf("Ajout avec ordre de cout : "); edge_print(e); puts("");
  l=orderedlist_edge_add(l, e);
  printf("Liste l : ");    list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  printf("-------------------------------\n");
  e.id_arrival=4; e.id_departure=5; e.cost=2;
  printf("Ajout avec ordre de cout : "); edge_print(e); puts("");
  l=orderedlist_edge_add(l, e);
  printf("Liste l : ");    list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  printf("-------------------------------\n");
  e.id_arrival=5; e.id_departure=5; e.cost=5;
  printf("Ajout avec ordre de cout : "); edge_print(e); puts("");
  l=orderedlist_edge_add(l, e);
  printf("Liste l : ");    list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  
  printf("----------------------------------------------\n");
  printf("Liberation de toutes les listes\n");
  printf("----------------------------------------------\n");
  l=list_edge_delete(l);

  fprintf(stderr, "<= Test : la liste est libérée\n");
  assert( list_edge_is_empty(l) );
  fprintf(stderr, "=> Test passé avec succès\n" );
}

void test_list_edge_random() {edge_t c; list_edge_t l1=NULL;
  int nbajout=0, nbdelete=0, i;
  l1=list_edge_new();
  /* Suite aleatoire de 1000 ajouts ordonnes et suppression en tete */
  printf("--------------------------------------\n" );
  printf("On teste XX fois aleatoirement\n");
  printf("Les evenements sont generees aleatoirement et peuvent etre donc tires plusieurs fois\n");
  printf("--------------------------------------\n" );
  /* initialisation du generateur aleatoire */
  srandom(10);
  for (i=0; i<1000; i++) {
    switch(random()%2) {
      case 0:{
        c.id_departure=random()%7;
        c.id_arrival=random()%7;
        c.cost=random()%1000;
        l1=orderedlist_edge_add(l1, c);
        printf("On ajoute :"); edge_print(c);  puts("");
        nbajout++;
      }
      break;
      
      case 1:{
        printf("On supprime :");
        if (!list_edge_is_empty(l1)) {
          c = list_edge_first(l1);
          l1=list_edge_del_first(l1);
          printf("L'arc supprime est : "); edge_print(c);  puts("");
          nbdelete++;
        }
        else
        printf("La liste est vide \n");
      }
      break;
    }
    printf("Voici la liste :"); list_edge_print(l1);
    printf("--------------------\n" );
  }
  printf("%d arcs ajoutes, %d arcs supprimes, il reste %zu arcs\n",nbajout,nbdelete, list_edge_length(l1));
  
  printf("----------------------------------------------\n");
  printf("Liberation de toutes les listes\n");
  printf("----------------------------------------------\n");
  l1=list_edge_delete(l1);

  fprintf(stderr, "<= Test : la liste est libérée\n");
  assert( list_edge_is_empty(l1) );
  fprintf(stderr, "=> Test passé avec succès\n" );
}

void test_list_edge_sort() {
  list_edge_t l;
  edge_t e;
  
  l = list_edge_new();
  e = edge_new(3, 1, 4); l = list_edge_add_first(l, e);
  e = edge_new(2, 3, 3); l = list_edge_add_first(l, e);
  e = edge_new(1, 2, 5); l = list_edge_add_first(l, e);
  e = edge_new(3, 4, 10); l = list_edge_add_first(l, e);
  e = edge_new(1, 3, 1); l = list_edge_add_first(l, e);
  e = edge_new(3, 3, 12); l = list_edge_add_first(l, e);

  printf("----------------------------------------------\n");
  printf("test de trier avec ordre de cout d'un arc et de l'affichage\n");
  printf("----------------------------------------------\n");
  printf("-----------------AVANT TRIAGE-----------------\n");
  printf("----------------------------------------------\n");
  printf("Liste l : ");     list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));
  printf("----------------------------------------------\n");
  printf("-----------------APRES TRIAGE-----------------\n");
  printf("----------------------------------------------\n");
  l = list_edge_sort(l);
  printf("Liste l : ");     list_edge_print(l);
  printf("Nombre d'arcs : %zu\n",list_edge_length(l));

  printf("----------------------------------------------\n");
  printf("Liberation de toutes les listes\n");
  printf("----------------------------------------------\n");
  l=list_edge_delete(l);

  fprintf(stderr, "<= Test : la liste est libérée\n");
  assert( list_edge_is_empty(l) );
  fprintf(stderr, "=> Test passé avec succès\n" );
}

int main() {
  test_list_edge_basic();
  test_list_edge_advanced();
  test_list_edge_ordered();
  test_list_edge_random();
  test_list_edge_sort();

  fprintf(stderr, "Tests du fichier 02_list_edge.c passés avec succès\n");

  return EXIT_SUCCESS;
}
