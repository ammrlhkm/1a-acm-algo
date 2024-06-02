# Guide d'utilisation

Ce guide d'utilisation contient les instructions pour compiler et exécuter les programmes, ainsi que pour configurer Visual Studio Code.


## Table des matières

1. [Prerequisites](#prerequisites)
2. [Installation](#installation)
3. [Configuration](#configuration)
    - [Configuration de Visual Studio Code](#configuration-de-visual-studio-code)
4. [Compilation et exécution générale de programmes](#compilation-et-exécution-générale-de-programmes)
    - [Compilation](#compilation)
    - [Exécution automatique des tests dans le Terminal](#exécution-automatique-des-tests-dans-le-terminal)
    - [Utilisation du debugger dans le Terminal](#utilisation-du-debugger-dans-le-terminal)
    - [Utilisation de valgrind](#utilisation-de-valgrind)
5. [Compilation et exécution des programmes principaux](#compilation-et-exécution-des-programmes-principaux)
    - [Programme `acm`](#programme-acm)
    - [Programme `gen_graph_file`](#programme-gen_graph_file)
    - [Programme `temps_acm`](#programme-temps_acm)
    - [Programme `acm_draw`](#programme-acm_draw)
6. [Résultats](#résultats)
    - [Programme `acm`](#programme-acm-1)
    - [Programme `gen_graph_file`](#programme-gen_graph_file-1)
    - [Programme `temps_acm`](#programme-temps_acm-1)
    - [Programme `acm_draw`](#programme-acm_draw-1)


## Prerequisites

1. Pour pouvoir compiler et exécuter le programme principal et les tests, il est nécessaire d'avoir installé les paquets de logiciel suivants :
- `gcc`, `make`, `gdb`, `ld`, `clang` (déjà installés par défaut sur une machine Linux)
- `git`, `valgrind`, `gnuplot-qt`, `meld`, `libgtk-3-dev`, `portaudio19-dev`, `libsndfile1-dev` (à installer)  
en tapant la commande suivante :
```bash
$ sudo apt install git valgrind gnuplot-qt meld libgtk-3-dev portaudio19-dev libsndfile1-dev -y
```

2. Pour pouvoir compiler et exécuter le programme d'interface graphique, il est nécessaire d'avoir installé les paquets mentionnés ci-dessus, et la bibliothèque graphique de phelma, `phelmagtk`. Pour cela, voici les étapes à suivre dans le terminal :
```bash
$ wget https://ens_phelma.pages.ensimag.fr/www_evt_travail/outils/phelmagtk.zip
$ unzip phelmagtk.zip
$ cd phelmagtk
$ make clean && make && sudo make install && make tests
```


## Installation

1. Pour installer le projet, il suffit de cloner le dépôt git sur votre machine :

    - Cloner avec SSH :
    ```bash
    $ git clone git@gitlab.ensimag.fr:phelma1a_info23-24/ahmadsaaelqaouaalukmanhm_projetS2_2023_24b.git
    ```

    - ou cloner avec HTTPS :
    ```bash
    $ git clone https://gitlab.ensimag.fr/phelma1a_info23-24/ahmadsaaelqaouaalukmanhm_projetS2_2023_24b.git
    ```

2. Pour accéder au répertoire du projet, tapez la commande suivante :
    ```bash
    $ cd ahmadsaaelqaouaalukmanhm_projetS2_2023_24b
    ```


## Configuration

### Configuration de Visual Studio Code

L’utilisation de gdb depuis VSCode par simple clic suppose suppose que vous ayez installé l'extension dashboard, donc faites d'abord :

* Sur la machine virtuelle :
```bash
$ make -f Makefile.inst my-box-stylish
```

* Sur votre compte école :
```bash
$ make -f Makefile.inst my-env-stylish
```

Ne PAS modifier le Makefile.inst, ni le répertoire .vscode, ni le répertoire test/env.gdb !


## Compilation et exécution générale de programmes

### Makefile

`make` permet de compiler tous les fichiers .c du répertoire `src` et tous les programmes exécutables des répertoires `programs` et `test`

Les exécutables de test (du répertoire `test`) seront compilé en "mode debug" : ils pourront être exécutés confortablement dans un debugger.

Les exécuttables "livrables" (du répertoire `programs`) seront compilé sans "mode debug" et avec les options d'optimisation du compilateur : ils pourront être utilisés pour tester les performances de votre code.

**attention : tous les fichiers .c des répertoires `src`, `programs` et `test` seront compilés automatiquement. Si un de vos fichiers est en cours de développement et empêche la compilation, renommez-le temporairement en .ctmp ou déplacez le ailleurs, par exemple dans ressources/**

### Exécution automatique des tests dans le Terminal

Les tests (fournis) sont dans le répertoire test.

La commande :
```bash
$ make tests@check
```

exécute tous les tests, jusqu'au premier test qui est en échec.

Les tests sont exécutés dans l'ordre alphabétique des noms des fichiers .c de test.

Pour exécuter un test en particulier, par exemple test/01_edge :
```bash
$ make test/01_edge@check
```

Ou plus simplement encore : 
```bash
$ test/01_edge
```

### Utilisation du debugger dans le Terminal

Votre debugger (gdb ou lldb suivant votre configuration) peut s'utiliser comme d'habitude.

Le Makefile permet toutefois d'améliorer les affichages du debugger.

Pour lancer tous les tests dans le debugger depuis le terminal (sinon, suffit de cliquer dans VScode !), c'est :
```bash
$ make tests@debug
```

Pour lancer un test choisi dans le debugger gdb depuis le terminal (sinon, suffit de cliquer dans VScode !), c'est :
```bash
$ make test/01_edge@debug
```

### Utilisation de valgrind

Pour utiliser valgrind, il suffit de taper la commande suivante dans le terminal :
```bash
$ valgrind test/01_edge
```

## Compilation et exécution des programmes principaux

Pour compiler et exécuter les programmes principaux, il suffit de taper les commandes suivantes dans le terminal :

### Programme `acm`
Calcul de l'ACM d'un graphe et son temps d'exécution pour l'algorithme choisi :

```bash
$ make programs/acm
$ ./programs/acm <graph_file_path> <acm_choice> -v
```

Syntaxe :
- `graph_file_path` : chemin du fichier graphe
- `acm_choice` : choix de l'algorithme ACM (1=Prim, 0=Kruskal)
- `-v` : argument optionnel pour afficher les arêtes

Exemple : (pour le graphe `graphes/graphe1.txt` et l'algorithme de Prim)
```bash
$ ./programs/acm graphes/graphe1.txt 1 -v
```

### Programme `gen_graph_file`

Génération de fichiers graphes aléatoires pour les tests :

```bash
$ make programs/gen_graph_file
$ ./programs/gen_graph_file <random_seed> <distance_threshold> <number_of_vertices> <degree_of_vertices> <file_name>
```

Syntaxe :
- `random_seed` : graine aléatoire
- `distance_threshold` : seuil de distance
- `number_of_vertices` : nombre de sommets
- `degree_of_vertices` : degré des sommets
- `file_name` : nom du fichier

Exemple :
```bash
$ ./programs/gen_graph_file 0 100 10 3 graphes/graphe_random.txt
```

**Attention** :
- Le fichier généré avec grand nombre de sommets peut être très volumineux et peut causer des problèmes de mémoire. Par exemple, pour 8 388 608 sommets avec 3 voisins, le fichier généré est de 2.1 Go.

### Programme `temps_acm`

Comparaison des performances des algorithmes de Kruskal et de Prim en fonction du nombre de sommets donné :

```bash
$ make programs/temps_acm
$ ./programs/temps_acm
```

Les résultats sont affichés dans un fichier texte `ressources/results/temps_calcul_output.result` et la courbe correspondante est affichée à l'aide de Gnuplot.

**Attention** :
- Les tests avec un grand nombre de sommets peuvent causer des problèmes de mémoire (*Out-Of-Memory, OOM*) et le programme peut être tué (*process killed*).
- Par exemple, pour notre machine, le test avec plus de 8 388 608 sommets a été tué. Donc, il est recommandé de ne pas dépasser ce nombre de sommets.
- Pour les tests avec un grand nombre de sommets, il est recommandé de les exécuter sur une machine avec une grande capacité mémoire.

<!-- **Attention** : pour exécuter ce programme, il est nécessaire d'avoir compilé le programme [`gen_graph_file`](#programme-gen_graph_file) au préalable. -->


### Programme `acm_draw`
Pour compiler et executer l'interface graphique, il suffit de taper la commande suivante :
```bash
$ make ihm/programs/acm_draw
$ ./ihm/programs/acm_draw <graph_file_path>
```

Syntaxe :
- `graph_file_path` : chemin du fichier graphe

Exemple : (pour le graphe `graphes/graphe1.txt`)
```bash
$ ./ihm/programs/acm_draw graphes/graphe1.txt
```

**Attention** : Ne pas utiliser le programme d'interface graphique pour les graphes de taille supérieure à 500Mo car cela peut causer des problèmes de mémoire.


## Résultats

Les résultats des lancements du programme principal que vous étiez censé avoir sont :

### Programme `acm`

- ACM de `graphes/graphe1.txt` avec l'algorithme de Prim :
    ```bash
    $ ./programs/acm graphes/graphe1.txt 1 -v
    graph = graphes/graphe1.txt
    ACM = Prim
    display edges = true


    ( 	[ Departure:5 ; Arrival:7 ; Cost:10.000000 ]
        [ Departure:5 ; Arrival:6 ; Cost:20.000000 ]
        [ Departure:4 ; Arrival:5 ; Cost:10.000000 ]
        [ Departure:1 ; Arrival:4 ; Cost:7.000000 ]
        [ Departure:2 ; Arrival:3 ; Cost:10.000000 ]
        [ Departure:1 ; Arrival:2 ; Cost:10.000000 ]
        [ Departure:0 ; Arrival:1 ; Cost:5.000000 ]
    )
    Total cost of the ACM found: 72.000
    Time taken to find the ACM: 0.000002 seconds
    ```

- ACM de `graphes/graphe1.txt` avec l'algorithme de Kruskal :
    ```bash
    $ ./programs/acm graphes/graphe1.txt 0 -v
    graph = graphes/graphe1.txt
    ACM = Kruskal
    display edges = true


    ( 	[ Departure:6 ; Arrival:5 ; Cost:20.000000 ]
        [ Departure:7 ; Arrival:5 ; Cost:10.000000 ]
        [ Departure:2 ; Arrival:5 ; Cost:10.000000 ]
        [ Departure:2 ; Arrival:3 ; Cost:10.000000 ]
        [ Departure:1 ; Arrival:2 ; Cost:10.000000 ]
        [ Departure:1 ; Arrival:4 ; Cost:7.000000 ]
        [ Departure:0 ; Arrival:1 ; Cost:5.000000 ]
    )
    Total cost of the ACM found: 72.000
    Time taken to find the ACM: 0.000003 seconds
    ```

### Programme `gen_graph_file`

- Génération d'un graphe aléatoire, `graphes/graphe_random.txt` de 10 sommets et de degré 3 :
    ```bash
    $ ./programs/gen_graph_file 0 100 10 3 graphes/graphe_random.txt
    Generation d`un graphe aleatoire
    de seuil_distance 100.000000, avec 10 sommets et 3 voisins dans le fichier graphes/graphe_random.txt
    Sommet         9
    ```
    Vous trouverez le graphe généré, `graphe_random.txt`, dans le répertoire `graphes/`.

### Programme `temps_acm`

- Comparaison des performances des algorithmes de Kruskal et de Prim pour 8 388 608 sommets :
    ```bash
    $ ./programs/temps_acm
    Affichage et comparaison en temps de calcul de l`algorithme de Prim et de Kruskal
    On fait la moyenne de NB_TEST=1 calcul d`ACM pour calculer le temps
    Quel est le nombre maximal d`element (0..100000000) ? 8388608
    ```
    Les résultats sont affichés dans un fichier texte `ressources/results/temps_calcul_output.result` et la courbe correspondante est affichée à l'aide de Gnuplot :

    ```
    Nb Vertices     | Prim time         | Prim cost            | Kruskal time      | Kruskal cost
    ----------------------------------------------------------------------------------------------------
    2               | 0.000002          | 408.070143           | 0.000001          | 408.070143          
    4               | 0.000001          | 1066.366209          | 0.000001          | 1066.366209         
    8               | 0.000002          | 2239.728087          | 0.000002          | 2239.728087         
    16              | 0.000004          | 4811.198881          | 0.000004          | 4811.198881         
    32              | 0.000008          | 9136.424392          | 0.000011          | 9136.424392         
    64              | 0.000017          | 15780.116451         | 0.000014          | 15780.116451        
    128             | 0.000035          | 33772.148721         | 0.000028          | 33772.148721        
    256             | 0.000080          | 67470.282405         | 0.000060          | 67470.282405        
    512             | 0.000163          | 142442.892520        | 0.000123          | 142442.853800       
    1024            | 0.000359          | 280158.200930        | 0.000422          | 280157.125571       
    2048            | 0.000759          | 557911.048506        | 0.000629          | 557908.070755       
    4096            | 0.001946          | 1110238.205785       | 0.001295          | 1110231.329322      
    8192            | 0.004066          | 2208258.930580       | 0.002544          | 2208245.009918      
    16384           | 0.011576          | 4419349.697770       | 0.005273          | 4419313.756855      
    32768           | 0.024573          | 8862698.576730       | 0.012103          | 8862622.830815      
    65536           | 0.078553          | 17763515.461519      | 0.024454          | 17763402.458226     
    131072          | 0.225805          | 35355914.527965      | 0.053267          | 35355650.152532     
    262144          | 0.534805          | 70656280.005037      | 0.128510          | 70655809.353688     
    524288          | 1.140150          | 141494863.712335     | 0.251579          | 141493785.941358    
    1048576         | 2.725266          | 282906825.207622     | 0.548581          | 282904577.830249    
    2097152         | 6.642134          | 566516145.922516     | 1.260410          | 566511262.402101    
    4194304         | 14.969164         | 1132771227.542848    | 2.976517          | 1132760795.903211   
    8388608         | 32.251131         | 2265296612.985515    | 8.242899          | 2265274558.582411   
    ```

    ![ACM_800M_3_voisins](../img/ACM_800M_3_voisins.png)

### Programme `acm_draw`

- Interface graphique pour visualiser l'ACM du graphe `graphes/grapheNewYork.txt` :
    ```bash
    $ ./ihm/programs/acm_draw graphes/grapheNewYork.txt
    ```

    ![ACM_NewYork](../img/GUI_NY.png)











