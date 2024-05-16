#ifndef _04_READ_GRAPH_H
#define _04_READ_GRAPH_H

#include <graph.h>

// Cette fonction extrait le chemin vers la racine du dépot git
// et stocke ce chemin dans path_to_git_directory,
// qui doit être préalablement alloué à la taille size.
// PARAMS :
//    executable_path : chemin vers l'exécutable (typiquemet argv[0])
void compute_git_repo_path(char * executable_path, 
  char *path_to_git_directory, 
  int size);

// Cette fonction lit un fichier de graphe et ecrire son contenu dans un fichier
// PARAMS :
//    graph_file_name : chemin vers le fichier de graphe
//    fp : fichier dans lequel écrire le contenu du fichier de graphe
void read_to_file_graph_file(char * graph_file_name, FILE *fp);

// Cette fonction lit un fichier de graphe et stocke son contenu
// PARAMS :
//    graph_file_name : chemin vers le fichier de graphe
//    nb_vertices : nombre de sommets
//    nb_edges : nombre d'arcs
//    vertex_id : tableau des identifiants des sommets
//    vertex_name : tableau des noms des sommets
//    vertex_latitude : tableau des latitudes des sommets
//    vertex_longitude : tableau des longitudes des sommets
//    edge_id_departure : tableau des identifiants des sommets de départ des arcs
//    edge_id_arrival : tableau des identifiants des sommets d'arrivée des arcs
//    edge_cost : tableau des coûts des arcs
void read_to_var_graph_file( char * graph_file_name,

                      int * nb_vertices,
                      int * nb_edges, 

                      int * vertex_id, 
                      char * vertex_name, 
                      double * vertex_latitude, 
                      double * vertex_longitude, 
                      
                      int * edge_id_departure, 
                      int * edge_id_arrival, 
                      double * edge_cost);

// Cette fonction lit un fichier de graphe et retourne un graphe
// PARAMS :
//    graph_file_name : chemin vers le fichier de graphe
//    is_oriented : 1 si le graphe est orienté, 0 sinon
// RETURN : graphe lu
graph_t read_graph_file(char * graph_file_name, int is_oriented);

#endif