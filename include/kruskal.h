#ifndef _KRUSKAL_H
#define _KRUSKAL_H

#include "graph.h"
#include "read_graph.h"
// #include "union_find.h"

/*
    L’algorithme de Kruskal procède en examinant les arêtes du graphe. Il commence par trier
    les arêtes selon les valeurs croissantes.

    L’idée de l’algorithme de Kruskal est de considérer au départ les sommets comme des composantes
    connexes toutes diérentes, et de les connecter entre elles en prenant les arêtes les moins coûteuses au
    fur et à mesure pour terminer avec une seule composante connexe : les arêtes qui ont servi à relier les
    composantes connexes forment l’ACM.
    
    Initialement, chaque sommet forme une composante connexe ne contenant qu’un unique sommet.
    L’algorithme traite les arêtes par ordre croissant de valeur de coût. Pour chaque arête, en commençant
    donc par l’arête de coût le plus faible, il recherche la composante connexe du sommet de départ et
    la composante connexe du sommet d’arrivée. Si ces 2 composantes connexes sont identiques, l’arête
    n’appartient pas à l’ACM, car les deux sommets de cette arête sont déjà reliés entre eux par une autre
    partie de l’ACM. Si ces 2 composantes connexes sont diérentes, il faut ajouter l’arête à l’ACM et
    fusionner les 2 composantes connexes en une composante connexe unique.
*/
list_edge_t kruskalACM( graph_t g);

#endif