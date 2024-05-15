#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "kruskal.h"
#include <time.h>

void test_kruskal0() {
    graph_t g = read_graph_file("graphes/grapheUSACentral.txt");
    list_edge_t acm;
  
    fprintf(stderr, "## Test de l'algorithme kruskal pour graphe0.txt\n");

    acm = kruskalACM(g);
    fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
    // list_edge_print(acm);
    fprintf(stderr, "Cout total de l'ACM trouvée : %.3lf\n", list_edge_total_cost(acm));

    graph_delete(g);
    list_edge_delete(acm);
}

void test_kruskal1() {
    graph_t g = read_graph_file("graphes/graphe1.txt");
    list_edge_t acm;

    fprintf(stderr, "## Test de l'algorithme kruskal pour graphe1.txt\n");

    acm = kruskalACM(g);
    fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
    //list_edge_print(acm);
    fprintf(stderr, "Cout total de l'ACM trouvée : %.3lf\n", list_edge_total_cost(acm));
    
    graph_delete(g);
    list_edge_delete(acm); 
}

void test_kruskal2() {
    graph_t g = read_graph_file("graphes/graphe2.txt");
    list_edge_t acm;

    fprintf(stderr, "## Test de l'algorithme kruskal pour graphe2.txt\n");

    acm = kruskalACM(g);
    fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
    //list_edge_print(acm);
    fprintf(stderr, "Cout total de l'ACM trouvée : %.3lf\n", list_edge_total_cost(acm));

    graph_delete(g);
    list_edge_delete(acm);
}

int main() {
  double avant=clock();
  test_kruskal0();
  double apres=clock();
  printf("%f \n",(double)(apres-avant)/CLOCKS_PER_SEC);
  puts("");
 /*  test_kruskal1();
  puts("");
  test_kruskal2();  
  puts(""); */

  fprintf(stderr, "Tests du fichier 07_kruskal_acm.c passés avec succès\n");

  return EXIT_SUCCESS;
}
