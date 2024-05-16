#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "prim.h"

#define NB_FILE 3

void test_prim_array() {
    fprintf(stderr, "-----------------------------------------------------------------\n");
    fprintf(stderr, "----------------------- PRIM par un tableau ---------------------\n");
    fprintf(stderr, "-----------------------------------------------------------------\n");
    char* test_files[NB_FILE] = {"graphes/graphe0.txt", "graphes/graphe1.txt", "graphes/graphe2.txt"};
    for(int i = 0; i<NB_FILE; i++) {
        graph_t g = read_graph_file(test_files[i], 0);
        list_edge_t acm;
    
        fprintf(stderr, "##### Test de l'algorithme Prim pour graphe%d.txt #####\n", i);

        int idDepart = graph_get_idDepart_prim(g);
        fprintf(stderr, "Indice du sommet de départ : %d\n", idDepart);
        acm = primACM_array(idDepart, g);

        fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
        list_edge_print(acm);
        fprintf(stderr, "Cout total de l'ACM trouvée : %.3lf\n", list_edge_total_cost(acm));

        graph_delete(g);
        list_edge_delete(acm);
        puts("");
    }
}

void test_prim_binHeap() {
    fprintf(stderr, "-----------------------------------------------------------------\n");
    fprintf(stderr, "-------------------- PRIM par un tas binaire --------------------\n");
    fprintf(stderr, "-----------------------------------------------------------------\n");

    char* test_files[NB_FILE] = {"graphes/graphe0.txt", "graphes/graphe1.txt", "graphes/graphe2.txt"};
    for(int i = 0; i<NB_FILE; i++) {
        graph_t g = read_graph_file(test_files[i], 0);
        list_edge_t acm;
    
        fprintf(stderr, "##### Test de l'algorithme Prim pour graphe%d.txt #####\n", i);

        int idDepart = graph_get_idDepart_prim(g);
        fprintf(stderr, "Indice du sommet de départ : %d\n", idDepart);
        acm = primACM_binHeap(idDepart, g);

        fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
        list_edge_print(acm);
        fprintf(stderr, "Cout total de l'ACM trouvée : %.3lf\n", list_edge_total_cost(acm));

        graph_delete(g);
        list_edge_delete(acm);
        puts("");
    }
}

int main() {
  test_prim_array();
  puts("");
  test_prim_binHeap();
  puts("");

  fprintf(stderr, "Tests du fichier 06_prim_acm.c passés avec succès\n");

  return EXIT_SUCCESS;
}
