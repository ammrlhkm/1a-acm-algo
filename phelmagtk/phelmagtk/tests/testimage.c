#include "phgtk.h"
#include "image.h"



int main (int   argc, char *argv[]){
  int  nl,nc,nl2,nc2,i,j ;

  if (argc!=3) {
    fprintf(stderr,"Usage : %s image1.ppm image2.pgm\n",argv[0]);
    exit(EXIT_FAILURE);
  }

  fprintf(stderr,"Ce programme ouvre une fenetre, affiche la premiere image en couleur\
    eh haut a gauche, puis l'image en niveau de gris en bas a droite et attend que\
    l'utilisateur tape ESC ou N dans la fenetre\n");
  fprintf(stderr, "Ensuite,Il inverse et affiche à nouveau l'image en niveau de gris,\
    puis attend ESC ou N dans la fenetre\n");
  /* Initialisation du systeme graphique */
  ph_gtk_init();

  /* Lecture de la premiere image en couleur */
  unsigned int ** im = PH_ReadImPpm(argv[1],&nl,&nc);
  if (im==NULL) {
    fprintf(stderr,"Erreur lecture image %s\n",argv[1]);
    exit(EXIT_FAILURE);
  }
  /* Lecture de la deuxieme image en niveau de gris */
  unsigned char** im2 = PH_ReadImPgm(argv[2],&nl2,&nc2);
  if (im2==NULL) {
    fprintf(stderr,"Erreur lecture image %s\n",argv[2]);
    exit(EXIT_FAILURE);
  }
  /* Creation d'une  fenetre pour afficher les images */
  GtkWindowPhelma* win1=ph_gtk_create_windows(2*nc,2*nl,1);

  /* affichage de l'image en couleur */
  ph_gtk_draw_image_32(win1, im,nl,nc,0,0);

  /* affichage de l'image en niveau de gris */
  ph_gtk_draw_image_8(win1, im2,nl2,nc2,nl,nc);

  printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
  ph_gtk_display_until_escape_or_n_pressed();

  /* On inverse l'image en niveau de gris */
  for (i=0; i<nl2; i++)
    for (j=0; j<nc2; j++)
      im2[i][j] = 255-im2[i][j];

      /* affichage de l'image en niveau de gris inverse*/
  ph_gtk_draw_image_8(win1, im2,nl2,nc2,nl,nc);

  printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
  ph_gtk_display_until_escape_or_n_pressed();

  /* On libere la fenetre */
  win1=ph_gtk_destroy_windows(win1);
  /* On libere les images */
  PH_DestroyImage((void**)im);
  PH_DestroyImage((void**)im2);

  /* Et on quitte */
  ph_gtk_quit();}
