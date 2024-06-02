# Projet 1A - Arbre couvrant minimal (ACM)
*Projet réalisé par :*
- Ahmad Asyraf AHMAD SAIBUDIN
- Muhammad Ammar LUKMAN HAKIM
- Adam EL QAOUAQ


## Description

Cet projet a été réalisé dans le cadre de la module de structure de données et algorithmes de première année à Grenoble INP - Phelma.  

Il a pour but de réaliser un programme en C qui permet de calculer un arbre couvrant minimal (**ACM**) d'un graphe non orienté. Pour cela, nous avons utilisé l'algorithme de **Kruskal** et l'algorithme de **Prim**. Ensuite, nous avons comparé les performances de ces deux algorithmes en fonction des sommets.

Les objectifs atteints pour ce projet sont les suivants :
- Implémentation d'un structure de données pour les graphes
- Implémentation de l'algorithme de **Kruskal** et de l'algorithme de **Prim** pour calculer l'ACM
- Comparaison des performances des deux algorithmes en fonction du nombre de sommets

En plus de cela, nous avons réalisé un programme d'interface graphique en utilisant la bibliothèque graphique de Phelma, `phelmagtk`. Ce programme permet de visualiser le graphe et l'arbre couvrant minimal calculé par les deux algorithmes.


## Architecture du répertoire

### Répertoires : 
  
  * `include/` : les fichiers d'en-tête .h

  * `src/` : les fichiers source .c du projet (sauf ceux avec un main)

  * `programs/` : les programmes principaux .c (main) des livrables

  * `test/` : les programmes principaux .c de test

  * `ihm/` : les fichiers de l'interface graphique

    * `include/` : les fichiers d'en-tête .h de l'interface graphique

    * `src/` : les fichiers source .c de l'interface graphique

    * `programs/` : les programmes principaux .c (main) de l'interface graphique

    * `test/` : les programmes principaux .c de test de l'interface graphique

  * `graphes/` : les fichiers contenant des graphes d'exemple

  * `rapport/` : pour le rapport final et le fichier de suivi

  * `ressources/` : tous autres fichiers dont on pourrait avoir besoin
    

### Autres :

  * `Makefile` : Instructions de construction pour compiler / exécuter les tests automatiques / lancer le debugger. Voir [Guide d'utilisation](ressources/docs/GUIDE.md).

  * `Makefile.inc` : options de compilation

  * `Makefile.inst` : pour configurer Visual Studio Code. Voir [Guide d'utilisation](ressources/docs/GUIDE.md).

  * répertoire `.vs_code` et `test/env.gdb` : fichiers utiles à Visual Studio Code.


## Programmes principaux

  * `programs/` :

    * `acm.c` :
      - Calcul de l'ACM d'un graphe et son temps d'exécution pour l'algorithme choisi
    * `temps_acm.c` :
      - Comparaison des performances des algorithmes de Kruskal et de Prim en fonction du nombre de sommets donné
      - Affichage des résultats dans un fichier texte `ressources/results/temps_calcul_output.result`
      - Affichage de la courbe correspondante à l'aide de Gnuplot
    * `gen_graph_file.c` :
      - Génération de fichiers graphes aléatoires pour les tests


## Programmes d'interface graphique

  * `ihm/programs/` :

    * `acm_draw.c` : programme principal pour l'interface graphique
      - L'interface graphique permet de visualiser le graphe et l'arbre couvrant minimal calculé par les deux algorithmes
      - **Attention : Ne pas utiliser le programme d'interface graphique pour les graphes de taille supérieure à 500Mo car cela peut causer des problèmes de mémoire.**


## Guide d'utilisation

Pour plus d'informations sur l'utilisation du projet, veuillez consulter le [Guide d'utilisation](ressources/docs/GUIDE.md).
Il contient des informations sur la configuration initiale du projet, la compilation, l'exécution des tests, la configuration de Visual Studio Code, etc.


## Rapport

Le rapport final du projet est disponible dans le fichier [rapport/Rapport-Projet.pdf](rapport/Rapport-Projet.pdf).

Vous pouvez également consulter le fichier [rapport/Agile-Project-Plan.xlsx](rapport/Agile-Project-Plan.xlsx) pour voir le plan de projet Agile.
