/**
 * @file temps_calcul.c
 * @author Ahmad Asyraf AHMAD SAIBUDIN
 * @brief This program is used to calculate the time taken to run the Prim and Kruskal algorithm
 *        It will display the time taken to run the algorithm for a given number of elements
 *        It store this information in a file called "temps_calcul.dat" and display it using gnuplot
 * @version 0.1
 * @date 2024-05-13
 * 
 * @copyright Copyright (c) 2024
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <prim.h>
#include <kruskal.h>
#include <graph.h>
#include <read_graph.h>

#define MAX_DIM_SELECTION 100000000
#define NB_TEST 1

int main( int argc, char *argv[] )
{
    int total_number; /* Nombre de reels a trier : */
    clock_t avant, apres;
    double temps1, temps2;
    double res_prim, res_kruskal;
    FILE *f_data, *f_output;
    graph_t *g0, *g1;
    int j, k;

    /*  Nombre maximal d'elements  */
    printf("Affichage et comparaison en temps de calcul de l'algorithme de Prim et de Kruskal\n");
    printf("On fait la moyenne de NB_TEST=%d calcul d'ACM pour calculer le temps\n", NB_TEST);
    printf("Quel est le nombre maximal d'element (0..%d) ?", MAX_DIM_SELECTION);
    fflush(stdout);
    scanf("%d", &total_number);
    if (total_number <= 0 || total_number > MAX_DIM_SELECTION)
        total_number = MAX_DIM_SELECTION;

    /* Allocation de la memoire pour les tableaux */
    g0 = calloc(NB_TEST, sizeof(*g0));
    g1 = calloc(NB_TEST, sizeof(*g1));
    if (NULL == g1 || NULL == g0)
    {
        fprintf(stderr, "Erreur allocation memoire\n");
        return 1;
    }

    /* Ouverture du fichier pour ecrire les resultats */
    f_data = fopen("ressources/results/temps_calcul.dat", "w");
    if (NULL == f_data)
    {
        fprintf(stderr, "Erreur ouverture fichier pour tracer les courbes de comparaison\n");
        return 1;
    }
    f_output = fopen("ressources/results/temps_calcul_output.result", "w");
    if (NULL == f_output)
    {
        fprintf(stderr, "Erreur ouverture fichier pour l'affichage des resultats\n");
        return 1;
    }

    printf("Nb Sommet\t  Prim\t\tcost\t\t  Kruskal\tcost\n");
    fprintf(f_output, "Nb Sommet\t  Prim\t\tcost\t\t  Kruskal\tcost\n");
    /* Premiere boucle sur le nombre de sommets avec k = nombre de sommets */
    for (k = 2; k <= total_number; k += k)
    {
        /* On moyenne les temps de chaque algorithme sur NB_TEST realisations */
        temps1 = temps2 = 0;

        /* Deuxieme boucle pour faire la moyenne de NB_TEST */
        for (j = 0; j < NB_TEST; j++)
        {
            //Verifier si le fichier existe, s'il n'existe pas, on demande a l'utilisateur de le creer avec make
            if (access("programs/gen_graph_file", F_OK) == -1)
            {
                fprintf(stderr, "ERROR : Le fichier gen_graph_file n'existe pas, veuillez le creer avec la commande :\n\tmake programs/gen_graph_file\n");
                return 1;
            }    
            char cmd[100];
            sprintf(cmd, "./programs/gen_graph_file 0 10000 %d 3 graphes/graphe_temps.txt", k);
            system(cmd);
            g0[j] = read_graph_file("graphes/graphe_temps.txt", 0);
            g1[j] = read_graph_file("graphes/graphe_temps.txt", 1);

            int idDepart = graph_get_idDepart_prim(g0[j]);
            avant = clock();
            list_edge_t list_cost = primACM_binHeap(idDepart, g0[j]);
            res_prim = list_edge_total_cost(list_cost);
            apres = clock();
            temps1 += (double)(apres - avant) / CLOCKS_PER_SEC;
            list_cost = list_edge_delete(list_cost);

            avant = clock();
            list_cost = kruskalACM(g1[j]);
            res_kruskal = list_edge_total_cost(list_cost);
            apres = clock();
            temps2 += (double)(apres - avant) / CLOCKS_PER_SEC;
            list_cost = list_edge_delete(list_cost);

            graph_delete(g0[j]);
            graph_delete(g1[j]);

            remove("graphes/graphe_temps.txt");

            // fprintf(f_data, "%d %f %f\n", k, temps1, temps2);
            // printf("%d\t\t  %f\t\t  %f\n", k, temps1, temps2);
        }

        /* Affichage des temps des 2 algo dans le fichier */
        // printf("%d\t\t  %lf\t\t  %lf\n", k, temps1 / NB_TEST, temps2 / NB_TEST);
        // fprintf(f_output, "%d\t\t  %lf\t\t  %lf\n", k, temps1 / NB_TEST, temps2 / NB_TEST);
        printf("%d\t\t  %lf\t%lf\t  %lf\t%lf\n\n", k, temps1 / NB_TEST, res_prim, temps2 / NB_TEST, res_kruskal);
        fprintf(f_output, "%d\t\t\t  %lf\t%lf\t  %lf\t%lf\n", k, temps1 / NB_TEST, res_prim, temps2 / NB_TEST, res_kruskal);
        if (f_data)
        {
            fprintf(f_data, "%d\t%lf\t%lf\n", k, temps1 / NB_TEST, temps2 / NB_TEST);
        }
    }

    if (f_data)
    {
        fclose(f_data);
        system("gnuplot -p -e \"set logscale x; plot 'ressources/results/temps_calcul.dat' u 1:2 with line lt 4 title 'Prim', '' u 1:3 with line lt 2 title 'Kruskal'; quit\"");
    }

    if (f_output)
    {
        fclose(f_output);
    }

    if (NULL != g0)
        free(g0);
    if (NULL != g1)
        free(g1);
    

    return 0;
}
