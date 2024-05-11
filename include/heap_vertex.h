#ifndef _HEAP_H
#define _HEAP_H

#include "vertex.h"

typedef struct {
    vertex_t* vertex;
    int max_size;
    int number;
} heap_t;

// Création d'un tas vide pouvant contenir au maximum m éléments.
heap_t heap_new(int m);

// Retourne 1 si le tas est vide et 0 sinon. 
// Un tas vide a un nombre actuel (number) nul.
int heap_is_empty(heap_t tas);

// Ajoute un arc au tas en respectant la propriété d'ordre partiel; 
// Retourne 1 si réussi et 0 sinon. Le tas est passe par adresse.
int heap_add(vertex_t valeur, heap_t* ptas);

// Retourne la racine du tas sans la supprimer.
int heap_get_min(heap_t tas);

// Supprime la racine du tas 
// et réorganise le tas pour maintenir sa propriété d'ordre partiel. 
// Retourne 1 si réussi et 0 sinon. Le tas est passe par adresse.
int heap_remove_min(heap_t* ptas);

// Supprime tous les éléments, libère la mémoire.
void heap_delete(heap_t* ptas);

// Retourne 1 si le tas respecte bien la propriété d'ordre partiel, 0 sinon.
int heap_verification(heap_t tas);

// Affiche le contenu du tas
void heap_print(heap_t tas);

// Macro pour calculer les indices du père d'un élément 
// et des fils d'un élément
#define HEAP_FATHER(i) (((i)-1)/2)
#define HEAP_LEFTSON(i) (2*(i)+1)
#define HEAP_RIGHTSON(i) (2*((i)+1))

#endif