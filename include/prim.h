#ifndef _PRIM_H
#define _PRIM_H

#include "graph.h"
#include "heap_vertex.h"
#include "read_graph.h"

/*
    L’algorithme de Prim peut se voir comme la construction des chemins partant d’un point
    de départ depart, selon des distances croissantes, jusqu’à avoir atteint tous les sommets du graphe. Il
    construit donc de manière itérative tous les chemins issus du point de départ.

    L’algorithme s’appuie sur deux notions, associées à chacun des sommets :
        coût du sommet considéré : la valeur de la dernière arête du chemin le plus court trouvé, à une étape
        donnée de l’algorithme, pour atteindre ce sommet depuis le sommet depart. À chaque étape, on
        inclut le sommet dont le coût est minimal. On peut montrer que l’ACM comporte nécessairement
        cette arête.
    
        arc précédent le sommet considéré (previous edge) : le dernier arc du chemin le plus court trouvé,
        à une étape donnée de l’algorithme, pour atteindre ce sommet depuis le sommet depart. Notons
        qu’en partant du sommet considéré, et en remontant d’arc précédent en arc précédent jusqu’au
        sommet depart, il est possible de reconstruire ce chemin le plus court.
    
    L’algorithme manipule par ailleurs deux ensembles de sommets :
        Atraiter : contient les sommets qui ont déjà été atteints au moins une fois par un chemin depuis depart.
        Atteint : contient les sommets qui ont été définitivement inclus dans l’ACM.

    Ensemble Atraiter : tableau par allocation dynamique O(V²)
    Ensemble Atteint : tableau par allocation dynamique
*/
list_edge_t primACM_array(int id_depart, graph_t g);

/*
    L’algorithme de Prim peut se voir comme la construction des chemins partant d’un point
    de départ depart, selon des distances croissantes, jusqu’à avoir atteint tous les sommets du graphe. Il
    construit donc de manière itérative tous les chemins issus du point de départ.

    L’algorithme s’appuie sur deux notions, associées à chacun des sommets :
        coût du sommet considéré : la valeur de la dernière arête du chemin le plus court trouvé, à une étape
        donnée de l’algorithme, pour atteindre ce sommet depuis le sommet depart. À chaque étape, on
        inclut le sommet dont le coût est minimal. On peut montrer que l’ACM comporte nécessairement
        cette arête.
    
        arc précédent le sommet considéré (previous edge) : le dernier arc du chemin le plus court trouvé,
        à une étape donnée de l’algorithme, pour atteindre ce sommet depuis le sommet depart. Notons
        qu’en partant du sommet considéré, et en remontant d’arc précédent en arc précédent jusqu’au
        sommet depart, il est possible de reconstruire ce chemin le plus court.
    
    L’algorithme manipule par ailleurs deux ensembles de sommets :
        Atraiter : contient les sommets qui ont déjà été atteints au moins une fois par un chemin depuis depart.
        Atteint : contient les sommets qui ont été définitivement inclus dans l’ACM.

    Ensemble Atraiter : tas binaire O(E log V)
    Ensemble Atteint : tableau par allocation dynamique
*/
list_edge_t primACM_binHeap(int id_depart, graph_t g);

#endif