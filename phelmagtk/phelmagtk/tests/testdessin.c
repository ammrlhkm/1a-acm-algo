
#include <phgtk.h>

int main (int   argc, char *argv[]){
  int  n=0,dimx, dimy ;
  dimx=500; dimy=500;

  fprintf(stderr," Ce programme ouvre une premiere fenetre pour dessiner \
        un cercle, un disque, afficher un texte et attend que l'utilisateur\
        tape CR ou ENtree dans le terminal\n");
  fprintf(stderr, "Il ouvre ensuite une deuxieme fenetre pour dessiner et \
        afficher du texte, attend que l'utilisateur tape CR ou ENtree dans le terminal\
        puis passe la premiere fenetre en premier plan avant de quitter\n");

  /* Initialisation du systeme graphique */
  if ( 0 != ph_gtk_init()) {
    fprintf(stderr, "%s\n", "Initialisation graphique impossible");
    exit(EXIT_FAILURE);
  }

  /* Creation d'une premiere fenetre  */
  GtkWindowPhelma* win1=ph_gtk_create_windows(dimx,dimy,PH_NO_RESIZE);


  /* Dessiner un cercle sur win1 */
  ph_gtk_draw_circle(win1 ,  100,  50, 30, PH_YELLOW);
  /* Dessiner un disque sur win1 */
  ph_gtk_draw_disk(win1 ,  150,  150, 50, PH_MAGENTA);
  /* Afficher du texte sur win1 */
  ph_gtk_draw_text(win1, 30,300,"Mon texte",12,PH_CYAN);
  /* Mettre a jour la fenetre */
  ph_gtk_display_refresh();

  printf("Appuyer sur Return ou ENtree dans le terminal pour continuer\n");
  ph_gtk_display_until_return_pressed_in_terminal();

  /* Creation d'une deuxieme fenetre qui peut etre retailler */
  GtkWindowPhelma* win2=ph_gtk_create_windows(dimx,dimy,PH_RESIZE);

  /* Et un test pour afficher sur plusieurs fenetres */
  /* Dessiner un rectangle sur win2 */
  ph_gtk_draw_filledrect(win2 ,  10,  30, 100, 80, PH_RED);
  /* Dessiner un rectangle sur win2 */
  ph_gtk_draw_rect(win2 ,  20,  270, 170, 310, PH_BLACK);
  /* Dessiner une ligne sur win2 */
  ph_gtk_draw_line(win2 ,  5,  100, 150, 180, RGBtoUINT(0xFF,0xF0, 0xA0, 0));
  /* Afficher du texte sur win2   */
  ph_gtk_draw_text(win2, 30,300,"Mon texte",24,PH_BLACK);
  /* Mettre a jour la fenetre */
  ph_gtk_display_refresh();

  printf("Appuyer sur Return ou ENtree dans le terminal pour continuer\n");
  ph_gtk_display_until_return_pressed_in_terminal();

  /* Passer la fenetre 1 en premie plan */
  gtk_widget_grab_focus(win1->window);
  gtk_window_present( ( GtkWindow *) win1->window);
  printf("La Fenêtre graphique 1 devrait passer au 1er plan.\n");

  printf("Appuyer sur Return ou ENtree dans le terminal pour continuer\n");
  ph_gtk_display_until_return_pressed_in_terminal();

  win1=ph_gtk_destroy_windows(win1);
  win2=ph_gtk_destroy_windows(win2);
  /* Et on quitte */
  ph_gtk_quit();

}
