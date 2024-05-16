#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include <read_graph.h>

int compareFiles(FILE *fp1, FILE *fp2) 
{ 
    // fetching character of two file 
    // in two variable ch1 and ch2 
    char ch1 = getc(fp1); 
    char ch2 = getc(fp2); 
  
    // error keeps track of number of errors 
    // pos keeps track of position of errors 
    // line keeps track of error line 
    int error = 0, pos = 0, line = 1; 
  
    // iterate loop till end of file 
    while (ch1 != EOF && ch2 != EOF) 
    { 
        pos++; 
  
        // if both variable encounters new 
        // line then line variable is incremented 
        // and pos variable is set to 0 
        if (ch1 == '\n' && ch2 == '\n') 
        { 
            line++; 
            pos = 0; 
        } 
  
        // if fetched data is not equal then 
        // error is incremented 
        if (ch1 != ch2) 
        { 
            error++; 
            printf("Line Number : %d \tError"
               " Position : %d \n", line, pos); 
        } 
  
        // fetching character until end of file 
        ch1 = getc(fp1); 
        ch2 = getc(fp2); 
    } 
  
    // fprintf(stderr, "Total Errors : %d\n", error);
    return error;
} 


void test_read_to_file_graph_file(char * graph_file_name, char * path_to_git_repository) {
  fprintf(stderr, "\n## Test de la fonction read_to_file_graph_file\n");

  // On redirige la sortie standard vers un fichier
  char output_file_name[4096];
  sprintf(output_file_name, "%s/%s", path_to_git_repository, "ressources/results/read_to_file_graph_file.result");
  FILE *fp = fopen(output_file_name, "w");
  if (fp == NULL) {
    fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", output_file_name);
    exit(EXIT_FAILURE);
  }

  read_to_file_graph_file(graph_file_name, fp);
  fclose(fp);

  // On compare le fichier généré avec le fichier de graph utilisé pour le test
  FILE *fp1 = fopen(output_file_name, "r");
  FILE *fp2 = fopen(graph_file_name, "r");

  if (fp1 == NULL || fp2 == NULL) {
    fprintf(stderr, "Erreur lors de l'ouverture des fichiers %s et %s\n", output_file_name, graph_file_name);
    exit(EXIT_FAILURE);
  }

  int errors = compareFiles(fp1, fp2);

  // On vérifie qu'il n'y a pas d'erreur
  fprintf(stderr, "<= Test : le fichier généré est identique au fichier de graphe utilisé pour le test\n");
  assert(errors == 0);
  fprintf(stderr, "=> Test passé avec succès\n");

  fclose(fp1);
  fclose(fp2);

  fprintf(stderr, "=> Test de la fonction read_to_file_graph_file passé avec succès\n");
}

void test_read_to_var_graph_file(char * graph_file_name, 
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

  fprintf(stderr, "\n## Test de la fonction read_to_var_graph_file\n");

  read_to_var_graph_file( graph_file_name,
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

  fprintf(stderr, "=> Test de la fonction read_to_var_graph_file passé avec succès\n");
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
  
  fprintf(stderr, "\n## Test de la fonction read_graph_file\n");

  graph_t g = read_graph_file(graph_file_name, 0);

  // Vérification des données lues
  fprintf(stderr, "<= Test : le nombre de sommets et d'arcs lu dans le fichier est correct\n");
  assert( g->numOf_vertices == check_nb_vertices );
  assert( g->numOf_edges == check_nb_edges );
  fprintf(stderr, "=> Test passé avec succès\n");

  // Vérification des données du premier sommet
  fprintf(stderr, "<= Test : les données du premier sommet sont correctes\n");
  assert( strcmp(g->data[check_first_vertex_id].name, check_first_vertex_name) == 0 );
  assert( g->data[0].x == check_first_vertex_latitude );
  assert( g->data[0].y == check_first_vertex_longitude );
  fprintf(stderr, "=> Test passé avec succès\n");

  // Vérification des données du dernier sommet
  fprintf(stderr, "<= Test : les données du dernier sommet sont correctes\n");
  assert( strcmp(g->data[check_last_vertex_id].name, check_last_vertex_name) == 0 );
  assert( g->data[check_last_vertex_id].x == check_last_vertex_latitude );
  assert( g->data[check_last_vertex_id].y == check_last_vertex_longitude );
  fprintf(stderr, "=> Test passé avec succès\n");

  // VErification des données du premier arc le moins coutant de premier sommet
  fprintf(stderr, "<= Test : les données du premier arc le moins coutant de premier sommet sont correctes\n");
  assert( g->data[0].edges->val.id_departure == check_first_edge_id_departure );
  assert( g->data[0].edges->val.id_arrival == check_first_edge_id_arrival );
  assert( g->data[0].edges->val.cost == check_first_edge_cost );
  fprintf(stderr, "=> Test passé avec succès\n");

  // Vérification des données du premier arc le moins coutant de dernier sommet
  fprintf(stderr, "<= Test : les données du premier arc le moins coutant de dernier sommet sont correctes\n");
  assert( g->data[check_last_edge_id_departure].edges->val.id_departure == check_last_edge_id_departure );
  assert( g->data[check_last_edge_id_departure].edges->val.id_arrival == check_last_edge_id_arrival );
  assert( g->data[check_last_edge_id_departure].edges->val.cost == check_last_edge_cost );
  fprintf(stderr, "=> Test passé avec succès\n");

  // Affichage du graphe
  fprintf(stderr, "<= Test : affichage du graphe\n\n");
  graph_print(g);
  fprintf(stderr, "\n=> Test passé avec succès\n");

  fprintf(stderr, "=> Test de la fonction read_graph_file passé avec succès\n");

  graph_delete(g);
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


  // Test de la lecture de ce fichier avec read_to_file_graph_file
  test_read_to_file_graph_file(graph_file_path, path_to_git_repository);


  // Test de la lecture de ce fichier avec read_to_var_graph_file
  test_read_to_var_graph_file(graph_file_path, 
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

      // dernier arc ajouté pour le premier sommet dans le fichier (non orienté et non trié)
      0,      // id du sommet de départ
      2,      // id du sommet d'arrivée
      3,      // coût de l'arc

      // dernier arc ajouté pour le dernier sommet dans le fichier (non orienté et non trié)
      13,     // id du sommet de départ
      11,     // id du sommet d'arrivée
      2       // coût de l'arc
    );

  fprintf(stderr, "\nTests du fichier 04_read_graph.c passés avec succès\n");

  return EXIT_SUCCESS;
}
