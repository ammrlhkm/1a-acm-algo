#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "kruskal.h"

#define NB_FILE 3

void test_kruskal() {
    fprintf(stderr, "-----------------------------------------------------------------\n");
    fprintf(stderr, "-------------------- KRUSKAL par union find ---------------------\n");
    fprintf(stderr, "-----------------------------------------------------------------\n");

    char* test_files[NB_FILE] = {"graphes/graphe0.txt", "graphes/graphe1.txt", "graphes/graphe2.txt"};
    for(int i = 0; i<NB_FILE; i++) {
        graph_t g = read_graph_file(test_files[i], 1);
        list_edge_t acm;
    
        fprintf(stderr, "##### Test de l'algorithme Kruskal pour graphe%d.txt #####\n", i);

        acm = kruskalACM(g);

        fprintf(stderr, "Liste des arcs construisant l'ACM:\n");
        list_edge_print(acm);
        fprintf(stderr, "Cout total de l'ACM trouvée : %.3lf\n", list_edge_total_cost(acm));

        graph_delete(g);
        list_edge_delete(acm);
        puts("");
    }
}

int main() {
    test_kruskal();
    puts("");


  fprintf(stderr, "Tests du fichier 07_kruskal_acm.c passés avec succès\n");

  return EXIT_SUCCESS;
}
