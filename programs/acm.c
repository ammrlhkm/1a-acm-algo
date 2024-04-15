#include <stdio.h>
#include <stdlib.h>

// Ce fichier est destiné a accueillir 
// la fonction main du programme principal final acm

// Dans sa version fournie, il se contente 
// de réécrire dans le Terminal les arguments passés au programme
// sur la ligne de commande

int main(int argc, char * argv[]) {
  int i;
  
  printf("Hello world !\n");

  printf("Number of arguments passed to the program : %d\n", argc);
  
  printf("Arguments :\n");
  for( i = 0 ; i < argc ; i++ ) {
    printf("\t%s\n", argv[i]);
  }
  
  printf("My tailor is rich. Bye!\n");

  return EXIT_SUCCESS;
}
