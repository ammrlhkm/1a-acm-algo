#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <libgen.h>
#include <linux/limits.h>
#include <unistd.h>

#include "read_graph.h"

void compute_git_repo_path(char * executable_path, 
  char *path_to_git_directory, 
  int size) {
    
  char real_path[PATH_MAX];
  realpath(executable_path, real_path);
  char * path_to_directory;
  path_to_directory = dirname(real_path); // le repertoire test
  path_to_directory = dirname(path_to_directory); // le repertoire racine du dépôt
  
  if( strlen(path_to_git_directory) + 1 >= (unsigned int) size) {
    fprintf(stderr, "compute_git_repository_path : error - path is too long. Aborts.\n");
    exit(EXIT_FAILURE);
  }

  strcpy(path_to_git_directory, path_to_directory);
}


void read_to_file_graph_file(char * graph_file_name, FILE *fp) {
      
  FILE* f;

  // parametres pour le nb de sommets et d'arcs
  int nb_vertices;
  int nb_edges;

  // parametres pour les données des sommets
  int    vertex_id;
  char vertex_name[512];
  double vertex_latitude;
  double vertex_longitude;

  // parametres pour les données des arcs
  int    edge_id_departure;
  int    edge_id_arrival;
  double edge_cost;
  
  char tmp_string[512] ;
  
  // printf("\n## Lecture du fichier graphe %s\n", graph_file_name);

  f=fopen(graph_file_name, "r");
  if (NULL == f) { 
    fprintf(stderr, "Le fichier %s n'a pu être ouvert. Aborts.\n", graph_file_name); 
    exit(EXIT_FAILURE);
  }
  
  // Lecture de la premiere ligne du fichier : 
  // nombre de sommets et nombre d'aretes 
  fscanf(f,"%d %d", &nb_vertices, &nb_edges);
  fprintf(fp, "%d %d\n", nb_vertices, nb_edges);

  // On saute la fin de la première ligne,
  // y compris le caractère de retour à la ligne '\n',
  // en la lisant avec fgets :
  fgets(tmp_string, 511, f);
  
  // Lecture de la 2ème ligne : 
  // texte "Sommets du graphe" qui ne sert a rien.
  // ... mais il conviendrait de vérifier qu'elle est correcte...
  fgets(tmp_string,511,f);
  fprintf(fp,"Sommets du graphe\n");

  // Lecture des sommets du graphe :
  for(int i = 0; i < nb_vertices; i++) {
    // On lit d'abord le numero du sommet, sa position et  le nom de la ligne
    fscanf(f,"%d %lf %lf ", &vertex_id, &vertex_latitude, &vertex_longitude);
    // vertex_id contient alors l'entier numero du sommet, 
    // vertex_latitude et vertex_longitude la position du sommet

    // Le nom du sommet peut contenir des separateurs comme l'espace. 
    // On utilise plutot fgets pour lire toute la fin de ligne :
    fgets(vertex_name,511,f); 
    
    // fgets a lu toute la ligne, y compris le retour a la ligne.
    // On supprime le caractere retour-à-la-ligne '\n'  
    // qui peut se trouver a la fin de la chaine vertex_name
    // en le remplacant par '\0'.
    // Remarque : 32 est le code ascii du caractère espace ' '
    // et tous les caractères valides on un code ascii >= 32.
    while ( vertex_name[ strlen(vertex_name) - 1 ] < 32) {
      vertex_name[ strlen(vertex_name) - 1 ] = '\0';
    }
    // vertex_name contient desormais le nom du sommet, espaces eventuels inclus.

    fprintf(fp, "%d %lf %lf %s\n", vertex_id, vertex_latitude, vertex_longitude, vertex_name);
  }

  // Lecture d'une ligne de texte "arc du graphe : départ arrivée valeur"
  fgets(tmp_string,511,f);
  fprintf(fp,"arc du graphe : départ arrivée valeur\n");

  // Lecture des arcs du graphe :
  for(int i = 0; i < nb_edges; i++) {
    // On lit d'abord le numero du sommet, sa position et  le nom de la ligne
    fscanf(f,"%d %d %lf ", &edge_id_departure, &edge_id_arrival, &edge_cost);
    // edge_id_departure contient alors l'entier numero du sommet de départ, 
    // edge_id_arrival le sommet d'arrivée
    // et edge_cost le coût de l'arc

    fprintf(fp, "%d %d %lf \n", edge_id_departure, edge_id_arrival, edge_cost);
  }

  // printf("=> Lecture passée avec succès\n" );

  // Ne pas oublier de fermer le fichier !
  fclose(f);
}

void read_to_var_graph_file( char * graph_file_name,

                      int * nb_vertices,
                      int * nb_edges, 

                      int * vertex_id, 
                      char * vertex_name, 
                      double * vertex_latitude, 
                      double * vertex_longitude, 
                      
                      int * edge_id_departure, 
                      int * edge_id_arrival, 
                      double * edge_cost) {
      
  FILE* f;

  // parametres pour les données des sommets
  int    id;
  char name[512];
  double latitude;
  double longitude;

  // parametres pour les données des arcs
  int    id_departure;
  int    id_arrival;
  double cost;
  
  char tmp_string[512] ;
  
  f=fopen(graph_file_name, "r");
  if (NULL == f) { 
    fprintf(stderr, "Le fichier %s n'a pu être ouvert. Aborts.\n", graph_file_name); 
    exit(EXIT_FAILURE);
  }
  
  // Lecture de la premiere ligne du fichier : 
  // nombre de sommets et nombre d'aretes 
  fscanf(f,"%d %d", nb_vertices, nb_edges);

  // On saute la fin de la première ligne,
  // y compris le caractère de retour à la ligne '\n',
  // en la lisant avec fgets :
  fgets(tmp_string, 511, f);
  
  // Lecture de la 2ème ligne : 
  // texte "Sommets du graphe" qui ne sert a rien.
  // ... mais il conviendrait de vérifier qu'elle est correcte...
  fgets(tmp_string,511,f); 

  // Lecture des sommets du graphe :
  for(int i = 0; i < *nb_vertices; i++) {
    // On lit d'abord le numero du sommet, sa position et  le nom de la ligne
    fscanf(f,"%d %lf %lf ", &id, &latitude, &longitude);
    // id contient alors l'entier numero du sommet, 
    // latitude et longitude la position du sommet

    // Le nom du sommet peut contenir des separateurs comme l'espace. 
    // On utilise plutot fgets pour lire toute la fin de ligne :
    fgets(name,511,f); 
    
    // fgets a lu toute la ligne, y compris le retour a la ligne.
    // On supprime le caractere
    // retour-à-la-ligne '\n'
    // qui peut se trouver a la fin de la chaine name
    // en le remplacant par '\0'.
    // Remarque : 32 est le code ascii du caractère espace ' '
    // et tous les caractères valides on un code ascii >= 32.
    while ( name[ strlen(name) - 1 ] < 32) {
      name[ strlen(name) - 1 ] = '\0';
    }
    // name contient desormais le nom du sommet, espaces eventuels inclus.

    vertex_id[i] = id;
    vertex_latitude[i] = latitude;
    vertex_longitude[i] = longitude;
    strcpy(vertex_name + i * 512, name);
  }

  // Lecture d'une ligne de texte "arc du graphe : départ arrivée valeur"
  fgets(tmp_string,511,f);

  // Lecture des arcs du graphe :
  for(int i = 0; i < *nb_edges; i++) {
    // On lit d'abord le numero du sommet, sa position et  le nom de la ligne
    fscanf(f,"%d %d %lf ", &id_departure, &id_arrival, &cost);
    // id_departure contient alors l'entier numero du sommet de départ, 
    // id_arrival le sommet d'arrivée
    // et cost le coût de l'arc

    edge_id_departure[i] = id_departure;
    edge_id_arrival[i] = id_arrival;
    edge_cost[i] = cost;
  }

  // Ne pas oublier de fermer le fichier !
  fclose(f);
}

graph_t read_graph_file(char * graph_file_name) {
  FILE* f;
  graph_t g;
  vertex_t v;
  edge_t e1, e2;
  int nb_vertices;
  int nb_edges;
  int vertex_id;
  char vertex_name[512];
  double vertex_latitude;
  double vertex_longitude;
  int edge_id_departure;
  int edge_id_arrival;
  double edge_cost;
  char tmp_string[512];
  
  f=fopen(graph_file_name, "r");
  if (NULL == f) { 
    fprintf(stderr, "Le fichier %s n'a pu être ouvert. Aborts.\n", graph_file_name); 
    exit(EXIT_FAILURE);
  }
  
  // Lecture de la premiere ligne du fichier : 
  // nombre de sommets et nombre d'aretes 
  fscanf(f,"%d %d", &nb_vertices, &nb_edges);

  g = graph_new(nb_vertices, nb_edges);

  // On saute la fin de la première ligne,
  // y compris le caractère de retour à la ligne '\n',
  // en la lisant avec fgets :
  fgets(tmp_string, 511, f);

  // Lecture de la 2ème ligne : 
  // texte "Sommets du graphe" qui ne sert a rien.
  // ... mais il conviendrait de vérifier qu'elle est correcte...
  fgets(tmp_string, 511, f); 

  // Lecture des sommets du graphe :
  for(int i = 0; i < nb_vertices; i++) {
    // On lit d'abord le numero du sommet, sa position et  le nom de la ligne
    fscanf(f,"%d %lf %lf ", &vertex_id, &vertex_latitude, &vertex_longitude);
    // vertex_id contient alors l'entier numero du sommet, 
    // vertex_latitude et vertex_longitude la position du sommet

    // Le nom du sommet peut contenir des separateurs comme l'espace. 
    // On utilise plutot fgets pour lire toute la fin de ligne :
    fgets(vertex_name,511,f); 
    
    // fgets a lu toute la ligne, y compris le retour a la ligne.
    // On supprime le caractere retour-à-la-ligne '\n'  
    // qui peut se trouver a la fin de la chaine vertex_name
    // en le remplacant par '\0'.
    // Remarque : 32 est le code ascii du caractère espace ' '
    // et tous les caractères valides on un code ascii >= 32.
    while ( vertex_name[ strlen(vertex_name) - 1 ] < 32) {
      vertex_name[ strlen(vertex_name) - 1 ] = '\0';
    }
    // vertex_name contient desormais le nom du sommet, espaces eventuels inclus.

    v = vertex_new(vertex_name, vertex_latitude, vertex_longitude);
    g = graph_add_vertex(g, v, vertex_id);
  }

  // Lecture d'une ligne de texte "arc du graphe : départ arrivée valeur"
  fgets(tmp_string,511,f);

  // Lecture des arcs du graphe :
  for(int i = 0; i < nb_edges; i++) {
    // On lit d'abord le numero du sommet, sa position et  le nom de la ligne
    fscanf(f,"%d %d %lf ", &edge_id_departure, &edge_id_arrival, &edge_cost);
    // edge_id_departure contient alors l'entier numero du sommet de départ, 
    // edge_id_arrival le sommet d'arrivée
    // et edge_cost le coût de l'arc

    e1 = edge_new(edge_id_departure, edge_id_arrival, edge_cost);
    e2 = edge_new(edge_id_arrival, edge_id_departure, edge_cost);

    // g->data[edge_id_departure] = add_edge_to_vertex(g->data[edge_id_departure], e1);
    // g->data[edge_id_arrival] = add_edge_to_vertex(g->data[edge_id_arrival], e2);

    g->data[edge_id_departure] = orderedlist_edge_add_in_vertex(g->data[edge_id_departure], e1);
    g->data[edge_id_arrival] = orderedlist_edge_add_in_vertex(g->data[edge_id_arrival], e2);
  }

  // Ne pas oublier de fermer le fichier !
  fclose(f);

  return g;
}