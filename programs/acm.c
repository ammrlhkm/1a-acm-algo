#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <graph.h>
#include <read_graph.h>
#include <prim.h>
#include <kruskal.h>
#include <time.h>

// Ce fichier est destiné a accueillir
// la fonction main du programme principal final acm

// Dans sa version fournie, il se contente
// de réécrire dans le Terminal les arguments passés au programme
// sur la ligne de commande

void print_usage(char *program_name)
{
  fprintf(stderr, "Usage: %s graph_file_path acm_choice -v\n", program_name);
  fprintf(stderr, "\t=> graph_file_path\t: path to the graph file\n");
  fprintf(stderr, "\t=> acm_choice\t\t: choice of the ACM algorithm (1=Prim, 0=Kruskal)\n");
  fprintf(stderr, "\t=> -v\t\t\t: optional argument to display the edges\n");
}

int main(int argc, char *argv[])
{
  if (argc != 3 && argc != 4)
  {
    fprintf(stderr, "Error: wrong number of arguments, expected 3 or 4, got %d\n", argc);
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }

  char *graph_file_path = argv[1];

  int acm_choice = atoi(argv[2]);
  if (acm_choice != 0 && acm_choice != 1)
  {
    fprintf(stderr, "Error: wrong value for acm_choice, expected 0 or 1, got %d\n", acm_choice);
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }

  int display_edges = 0;
  if (argc == 4)
  {
    if (strcmp(argv[3], "-v") == 0)
    {
      display_edges = 1;
    }
    else
    {
      fprintf(stderr, "Error: wrong argument for display_edges option, expected -v, got %s\n", argv[3]);
      print_usage(argv[0]);
      return EXIT_FAILURE;
    }
  }

  fprintf(stderr, "graph = %s\n", graph_file_path);

  if (acm_choice == 0)
    fprintf(stderr, "ACM = Kruskal\n");
  else
    fprintf(stderr, "ACM = Prim\n");

  if (display_edges)
    fprintf(stderr, "display edges = true\n\n");
  else
    fprintf(stderr, "display edges = false\n\n");


  list_edge_t acm_edges;
  int cl;

  graph_t g;
  if (acm_choice == 0) {
    g = read_graph_file(graph_file_path, 1);
    if (NULL == g)
    {
      fprintf(stderr, "Error while reading the file %s\n", graph_file_path);
      return EXIT_FAILURE;
    }
    cl = clock();
    acm_edges = kruskalACM(g);
  }
  else {
    g = read_graph_file(graph_file_path, 0);
    if (NULL == g)
    {
      fprintf(stderr, "Error while reading the file %s\n", graph_file_path);
      return EXIT_FAILURE;
    }
    int idDepart = graph_get_idDepart_prim(g);
    cl = clock();
    acm_edges = primACM_binHeap(idDepart, g);
  }

  cl = clock() - cl;

  if (display_edges)
    list_edge_print(acm_edges);
  
  double cost = list_edge_total_cost(acm_edges);
  if (cost < 0)
  {
    fprintf(stderr, "Error : Cost exceeded double limit\n");
    return EXIT_FAILURE;
  }
  else if (cost == 0)
  {
    fprintf(stderr, "No ACM for this graph\n");
  }
  else
    fprintf(stderr, "Total cost of the ACM found: %.3lf\n", cost);

  fprintf(stderr, "Time taken to find the ACM: %lf seconds\n", (double)cl / CLOCKS_PER_SEC);


  graph_delete(g);
  list_edge_delete(acm_edges);

  return EXIT_SUCCESS;
}
