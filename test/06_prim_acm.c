#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <prim.h>

void test_prim0() {
    graph_t g = read_graph_file("graphes/graphe0.txt");
    list_edge_t acm;
  
    fprintf(stderr, "## Test de l'algorithme Prim pour graphe0.txt\n");

    int idDepart = graph_get_idDepart_prim(g);
    fprintf(stderr, "Indice du sommet de départ : %d\n", idDepart);
    acm = primACM(idDepart, g);

    fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
    list_edge_print(acm);
    fprintf(stderr, "Cout total de l'ACM trouvée : %d\n", list_edge_total_cost(acm));

   /*  graph_delete(g);
    list_edge_delete(acm); */
}

void test_prim1() {
    graph_t g = read_graph_file("graphes/graphe1.txt");
    list_edge_t acm;

    fprintf(stderr, "## Test de l'algorithme Prim pour graphe1.txt\n");

    int idDepart = graph_get_idDepart_prim(g);
    fprintf(stderr, "Indice du sommet de départ : %d\n", idDepart);
    acm = primACM(idDepart, g);

    fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
    list_edge_print(acm);
    fprintf(stderr, "Cout total de l'ACM trouvée : %d\n", list_edge_total_cost(acm));
    
 /*    graph_delete(g);
    list_edge_delete(acm); */
}

void test_prim2() {
    graph_t g = read_graph_file("graphes/graphe2.txt");
    list_edge_t acm;

    fprintf(stderr, "## Test de l'algorithme Prim pour graphe2.txt\n");

    int idDepart = graph_get_idDepart_prim(g);
    fprintf(stderr, "Indice du sommet de départ : %d\n", idDepart);
    acm = primACM(idDepart, g);

    fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
    list_edge_print(acm);
    fprintf(stderr, "Cout total de l'ACM trouvée : %d\n", list_edge_total_cost(acm));

  /*   graph_delete(g);
    list_edge_delete(acm); */
}

int main() {
  test_prim0();
  puts("");
  test_prim1();
  puts("");
  test_prim2();  
  puts("");

  fprintf(stderr, "Tests du fichier 06_prim_acm.c passés avec succès\n");

  return EXIT_SUCCESS;
}
