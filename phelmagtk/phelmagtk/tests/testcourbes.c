
#include <phgtk.h>

void ph_gtk_draw_tab_d_scale_y(GtkWindowPhelma* win,  double* tab, int nbval, double min, double max, unsigned int coul) ;
int main (int   argc, char *argv[]){
  int  n=0,dimx, dimy,i, nb;
  dimx=500; dimy=500;

  printf("Affichage de courbes contenue dnas des tableaux\n");
  if (argc !=2) {printf("Usage : %s NombredeValeurs\n",argv[0]); exit(EXIT_FAILURE);}
  /* Initialisation du systeme graphique */
  if ( 0 != ph_gtk_init()) {
    fprintf(stderr, "%s\n", "Initialisation graphique impossible");
    exit(EXIT_FAILURE);
  }

  /* Creation d'une premiere fenetre pour afficher le tapis */
  GtkWindowPhelma* win1=ph_gtk_create_windows(dimx,dimy,PH_RESIZE);

  nb=atoi(argv[1]);
  double *tab=calloc(nb,sizeof(*tab));

  printf("Trace de courbes dasn des tableaux de reels\n");
  for (i=0; i<nb; i++) tab[i]=sin(3.13159*i/1000.);
  ph_gtk_draw_tab_d_scale_y(win1, tab, nb, -2, 2, PH_RED);
  ph_gtk_display_refresh();
  printf("Appuyer sur return dasn le terminal pour continuer\n");
  ph_gtk_display_until_return_pressed_in_terminal();
  for (i=0; i<nb; i++) tab[i]= cos(3.13159*i/100.);
  ph_gtk_draw_tab_d_scale_y(win1, tab, nb, -2, 2, PH_GREEN);
  ph_gtk_display_refresh();
  printf("Appuyer sur return dasn le terminal pour continuer\n");
  ph_gtk_display_until_return_pressed_in_terminal();

   char *tab2=calloc(nb,sizeof(*tab2));

  printf("Trace de courbes dasn des tableaux d'octets \n");
  for (i=0; i<nb; i++) tab2[i]=100*sin(3.13159*i/100.); //i/100.*i/100.-10;
  ph_gtk_clear_window(win1);
  ph_gtk_draw_tab_s8(win1, tab2, nb, PH_RED);
  ph_gtk_display_refresh();
  printf("Appuyer sur return dasn le terminal pour continuer\n");
  ph_gtk_display_until_return_pressed_in_terminal();

  /* Et on quitte */
  ph_gtk_quit();
  if (win1->window) gtk_widget_destroy(win1->window);
  free(win1);
}
