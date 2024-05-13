
#include <phgtk.h>


// La fonction utilisee quand un bouton est relache dans la zone de dessin
static gboolean button_release_event_cb (GtkWidget*widget,GdkEventButton *event,gpointer data){
  if (event->button == GDK_BUTTON_PRIMARY)
      printf("Clic gauche relache a %lf %lf\n", event->x, event->y);
  else if (event->button == GDK_BUTTON_SECONDARY)
      printf("Clic droit relache a %lf %lf\n", event->x, event->y);
  return TRUE;
}

// La fonction utilisee quand un bouton est presse dans la zone de dessin
static gboolean button_press_event_cb (GtkWidget*widget,GdkEventButton *event,gpointer data){
  if (event->button == GDK_BUTTON_PRIMARY)
      printf("Clic gauche presse a %lf %lf\n", event->x, event->y);
  else if (event->button == GDK_BUTTON_SECONDARY)
      printf("Clic droit presse a %lf %lf\n", event->x, event->y);
  return TRUE;
}

// La fonction utilisee quand la souris est deplacee dans la zone de dessin
static gboolean motion_notify_event_cb (GtkWidget*widget,GdkEventButton *event,gpointer data){
  //if (event->state & GDK_BUTTON1_MASK)
    printf("Souris en a %lf %lf\n", event->x, event->y);
  return TRUE;
}


int main (int   argc, char *argv[]){
  int dimx, dimy ;
  dimx=500; dimy=500;

  fprintf(stderr, "Ce programme montre la gestion de la souris \
        dans la fenetre graphique a l'aide de fonction dite \
        callback. Une fontion est definie par action sur chaque objet \
        graphique. \n" );
  fprintf(stderr, "Il ouvre une fentre graphique et dessine\
      Si l'utilisation bouge la souris dans cette fenetre, \
      le programme affiche les coordonnées de la souris\n" );
  fprintf(stderr, "Si l'utilisation clique dans cette fenetre, \
            le programme affiche les coordonnées de la souris au moment \
            où le bouton est presse et au moment \
            où le bouton est relache \n" );
    /* Initialisation du systeme graphique */
  ph_gtk_init();

  /* Creation d'une premiere fenetre pour afficher le tapis */
  GtkWindowPhelma* win1=ph_gtk_create_windows(dimx,dimy,PH_RESIZE);

    /* Ajout de la gestion de la souris sur la drawing area */
    // La fonction utilisee quand la souris est deplacee
    // dans la zone de dessin
  g_signal_connect (win1->d_area, "motion-notify-event",
                    G_CALLBACK (motion_notify_event_cb), NULL);
    // La fonction utilisee quand un bouton est presse
    // dans la zone de dessin
  g_signal_connect (win1->d_area, "button-press-event",
                    G_CALLBACK (button_press_event_cb), NULL);

    // La fonction utilisee quand un bouton est relache
    // dans la zone de dessin
  g_signal_connect (win1->d_area, "button-release-event",
                    G_CALLBACK (button_release_event_cb), NULL);

  gtk_widget_show_all (win1->window);
  /* Dessiner un disque sur win1 */
  ph_gtk_draw_circle(win1 ,  100,  50, 30, PH_RED);
  ph_gtk_draw_disk(win1 ,  150,  150, 50, PH_GREEN);
  ph_gtk_draw_text(win1, 30,300,"Mon texte",12,PH_BLACK);

  printf("Simple raffraichissement fenêtre graphique\n");
  ph_gtk_display_refresh();

  printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
  ph_gtk_display_until_escape_or_n_pressed();

  win1=ph_gtk_destroy_windows(win1);
  /* Et on quitte */
  ph_gtk_quit();

}
