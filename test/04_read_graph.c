#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include <read_graph.h>

void test_read_print_graph_file(char * graph_file_name) {
  fprintf(stderr, "\n## Test de la fonction read_print_graph_file\n");

  read_print_graph_file(graph_file_name);

  fprintf(stderr, "=> Test de la fonction read_print_graph_file passé avec succès\n");
}

void test_read_graph_file(char * graph_file_name, 
    // parametres pour tester que le nb de sommets et d'arcs
    // a été lu correctement
    int check_nb_vertices,
    int check_nb_edges,
    // parametres pour tester que les données du premier sommet
    // ont été lues correctement
    int    check_first_vertex_id,
    char * check_first_vertex_name,
    double check_first_vertex_latitude,
    double check_first_vertex_longitude,
    // parametres pour tester que les données du dernier sommet
    // ont été lues correctement
    int    check_last_vertex_id,
    char * check_last_vertex_name,
    double check_last_vertex_latitude,
    double check_last_vertex_longitude,
    // parametres pour tester que les données du premier arc
    // ont été lues correctement
    int    check_first_edge_id_departure,
    int    check_first_edge_id_arrival,
    double check_first_edge_cost,
    // parametres pour tester que les données du dernier arc
    // ont été lues correctement
    int    check_last_edge_id_departure,
    int    check_last_edge_id_arrival,
    double check_last_edge_cost) {

  int nb_vertices;
  int nb_edges;
  int vertex_id[100];
  char vertex_name[100][512];
  double vertex_latitude[100];
  double vertex_longitude[100];
  int edge_id_departure[100];
  int edge_id_arrival[100];
  double edge_cost[100];

  fprintf(stderr, "\n## Test de la fonction read_graph_file\n");

  read_graph_file( graph_file_name,
                    &nb_vertices,
                    &nb_edges, 
                    vertex_id, 
                    vertex_name, 
                    vertex_latitude, 
                    vertex_longitude, 
                    edge_id_departure, 
                    edge_id_arrival, 
                    edge_cost);

  // Vérification des données lues
  fprintf(stderr, "<= Test : le nombre de sommets et d'arcs lu dans le fichier est correct\n");
  assert( nb_vertices == check_nb_vertices );
  assert( nb_edges == check_nb_edges );
  fprintf(stderr, "=> Test passé avec succès\n");

  // Vérification des données du premier sommet
  fprintf(stderr, "<= Test : les données du premier sommet sont correctes\n");
  assert( vertex_id[0] == check_first_vertex_id );
  assert( strcmp(vertex_name[0], check_first_vertex_name) == 0 );
  assert( vertex_latitude[0] == check_first_vertex_latitude );
  assert( vertex_longitude[0] == check_first_vertex_longitude );
  fprintf(stderr, "=> Test passé avec succès\n");

  // Vérification des données du dernier sommet
  fprintf(stderr, "<= Test : les données du dernier sommet sont correctes\n");
  assert( vertex_id[nb_vertices-1] == check_last_vertex_id );
  assert( strcmp(vertex_name[nb_vertices-1], check_last_vertex_name) == 0 );
  assert( vertex_latitude[nb_vertices-1] == check_last_vertex_latitude );
  assert( vertex_longitude[nb_vertices-1] == check_last_vertex_longitude );
  fprintf(stderr, "=> Test passé avec succès\n");

  // Vérification des données du premier arc
  fprintf(stderr, "<= Test : les données du premier arc sont correctes\n");
  assert( edge_id_departure[0] == check_first_edge_id_departure );
  assert( edge_id_arrival[0] == check_first_edge_id_arrival );
  assert( edge_cost[0] == check_first_edge_cost );
  fprintf(stderr, "=> Test passé avec succès\n");

  // Vérification des données du dernier arc
  fprintf(stderr, "<= Test : les données du dernier arc sont correctes\n");
  assert( edge_id_departure[nb_edges-1] == check_last_edge_id_departure );
  assert( edge_id_arrival[nb_edges-1] == check_last_edge_id_arrival );
  assert( edge_cost[nb_edges-1] == check_last_edge_cost );
  fprintf(stderr, "=> Test passé avec succès\n");

  fprintf(stderr, "=> Test de la fonction read_graph_file passé avec succès\n");
}

int main(int argc, char * argv[]) {
  char path_to_git_repository[4096];
  char graph_file_path[4096];
  
  // on récupère le chemin vers le fichier exécutable du test
  // ... comme cela, on pourra lancer ce programme de 
  // n'importe quel répertoire !
  compute_git_repo_path(argv[0], path_to_git_repository, 4096);
  // path_to_git_repository est 
  // le chemin vers le répertoire racine du dépot git 

  // Fichier graphe2.txt
  // Construction du chemin vers le fichier graphe2.txt
  sprintf(graph_file_path, "%s/%s", path_to_git_repository, "graphes/graphe2.txt");

  // Test de la lecture de ce fichier avec read_print_graph_file
  test_read_print_graph_file(graph_file_path);

  // Test de la lecture de ce fichier avec read_graph_file
  test_read_graph_file(graph_file_path, 
      14,  // nb de sommets du graphe
      28,  // nb d'arcs du graphe

      0,         // id du premier sommet dans le fichier
      "Sommet1", // nom du premier sommet dans le fichier
      0.05,      // latitude du premier sommet dans le fichier
      0.7,       // longitude du premier sommet dans le fichier

      13,                 // id du dernier sommet dans le fichier
      "Sommet espace 14", // nom du dernier sommet dans le fichier
      0.95,               // latitude du dernier sommet dans le fichier
      0.5,               // longitude du dernier sommet dans le fichier

      0,      // id du premier arc dans le fichier
      3,      // id du sommet d'arrivée du premier arc dans le fichier
      4,      // coût du premier arc dans le fichier

      13,     // id du dernier arc dans le fichier
      11,     // id du sommet d'arrivée du dernier arc dans le fichier
      2       // coût du dernier arc dans le fichier
    );

  fprintf(stderr, "\nTests du fichier 04_read_graph.c passés avec succès\n");

  return EXIT_SUCCESS;
}
