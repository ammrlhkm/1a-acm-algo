
#include <phgtk.h>

// Le texte affiche dans le label
#define TEXTE " Valeur de rep :"

// Une structure conteneant tous les objets graphiques et les
// donnees de l'application
typedef struct {
  GtkWindowPhelma* win;
  GtkWidget*   label;
  int rep; char* msg; } appli_data_t;

// les objets graphiques pourraient etre declarer en variable globale

// La fonction qui gère le premier bouton
// Elle dessine un rectangle au hazard
// Elle ajoute 1 à la donnee rep
// Elle affiche la valeur de rep dnas le label en bas à droite
static void print_rect (GtkWidget *widget,gpointer   data){
  appli_data_t* d=(appli_data_t*)data;
  char tmp[256];
  int dw = gtk_widget_get_allocated_width (d->win->d_area);
  int dh = gtk_widget_get_allocated_height (d->win->d_area);

  double x1=random()%dw;
  double y1=random()%dh;
  double x2=x1+random()%15;
  double y2=y1+random()%15;
  ph_gtk_draw_filledrect(d->win, x1,y1,x2,y2, PH_RED);
  printf("Ancienne valeur de rep %d, message %s\n", d->rep,d->msg);
  d->rep += 1;
  printf("Nouvelle valeur de rep %d, fin de printHello1\n", d->rep);
  sprintf(tmp,TEXTE" %d ",d->rep);
  gtk_label_set_text((GtkLabel *)d->label,tmp);
}

static void print_disk (GtkWidget *widget,gpointer   data){
  appli_data_t* d=(appli_data_t*)data;
  char tmp[256];
  int dw = gtk_widget_get_allocated_width (d->win->d_area);
  int dh = gtk_widget_get_allocated_height (d->win->d_area);
  double x1=random()%dw;
  double y1=random()%dh;
  ph_gtk_draw_disk(d->win,x1,y1,random()%20,PH_GREEN);
  printf("Ancienne valeur de rep %d, message %s\n", d->rep,d->msg);
  d->rep += 2;
  printf("Nouvelle valeur de rep %d, fin de printHello2\n", d->rep);
  sprintf(tmp,TEXTE" %d ",d->rep);
  gtk_label_set_text((GtkLabel *)d->label,tmp);
}


static void print_line (GtkWidget *widget,gpointer   data){
  appli_data_t* d=(appli_data_t*)data;
  char tmp[256];
  int dw = gtk_widget_get_allocated_width (d->win->d_area);
  int dh = gtk_widget_get_allocated_height (d->win->d_area);
  double x1=random()%dw;
  double y1=random()%dh;
  double x2=x1+random()%30;
  double y2=y1+random()%30;
  ph_gtk_draw_line_width (d->win,x1,y1,x2,y2,PH_BLUE,2);
  printf("Ancienne valeur de rep %d, message %s\n", d->rep,d->msg);
  d->rep += 3;
  printf("Nouvelle valeur de rep %d, fin de printHello3\n", d->rep);
  sprintf(tmp,TEXTE" %d ",d->rep);
  gtk_label_set_text((GtkLabel *)d->label,tmp);
}

static void print_text(GtkWidget *widget,gpointer   data){
  appli_data_t* d=(appli_data_t*)data;
  char tmp[256];
  int dw = gtk_widget_get_allocated_width (d->win->d_area);
  int dh = gtk_widget_get_allocated_height (d->win->d_area);
  double x1=random()%dw;
  double y1=random()%dh;
  ph_gtk_draw_text(d->win,x1,y1,"Phelma",8,PH_BLACK);
  printf("Ancienne valeur de rep %d, message %s\n", d->rep,d->msg);
  d->rep += 4;
  printf("Nouvelle valeur de rep %d, fin de printHello1\n", d->rep);
  sprintf(tmp,TEXTE" %d ",d->rep);
  gtk_label_set_text((GtkLabel *)d->label,tmp);
}

int main (int   argc, char *argv[]){
  int  n=0,dimx, dimy ;
  dimx=600; dimy=400;
  // les données de l'applicaiton
  appli_data_t mydata;

  mydata.msg="Gestion de bouton ";
  mydata.rep=0;

  fprintf(stderr, "Ce programme illustre l'ajout de boutons et les actions\
      que ces boutons peuvent avoir sur les données de l'application\n" );

  fprintf(stderr, "Il affiche d'abord une fenetre avec des dessins\
    puis ajoute 5 boutons à en bas de la fenetre graphique\n" );
  /* Initialisation du systeme graphique */
  if ( 0 != ph_gtk_init()) {
    fprintf(stderr, "%s\n", "Initialisation graphique impossible");
    exit(EXIT_FAILURE);
  }


  /* Creation d'une  fenetre qui peut etre retaillee */
  mydata.win=ph_gtk_create_windows(dimx,dimy,PH_RESIZE);

  /* Dessiner un rectangle sur win */
  ph_gtk_draw_filledrect(mydata.win ,  10,  30, 100, 80, PH_RED);
  /* Dessiner un rectangle sur win */
  ph_gtk_draw_rect(mydata.win ,  20,  270, 170, 310, PH_BLACK);
  /* Dessiner une ligne sur win */
  ph_gtk_draw_line(mydata.win ,  5,  100, 150, 180, RGBtoUINT(0xFF,0xF0, 0xA0, 0));
  // Afficher du texte
  ph_gtk_draw_text(mydata.win, 30,300,"Mon texte",24,PH_BLACK);
  // Affichage de la fenetre
  ph_gtk_show_window(mydata.win);

  printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
  ph_gtk_display_until_escape_or_n_pressed();

  /* On peut ajouter d'autres boutons si on veut */


  // Creation de la grille qui acceuillera les boutons
  GtkWidget*  grid = gtk_grid_new ();
  // La grille est attache a la fenetre win, en bas
  gtk_grid_attach (GTK_GRID (mydata.win->grid),grid,  0,1, 1, 1);

  // Creation d'un premier bouton
  GtkWidget* button = gtk_button_new_with_label ("Rectangle");
  // La fonction qui sera utilisee quand on clique sur ce bouton
  // on lui passe l'adresse des mydata.
  g_signal_connect (button, "clicked", G_CALLBACK (print_rect), &mydata);
  // le premier bouton est a gauche dnas la grille en position 1
  gtk_grid_attach (GTK_GRID (grid),button, 1, 0, 1, 1);

  // idem deuxieme bouton, en positon 2
  GtkWidget* button2 = gtk_button_new_with_label ("Disque");
  g_signal_connect (button2, "clicked", G_CALLBACK (print_disk), &mydata);
  gtk_grid_attach (GTK_GRID (grid),button2, 2, 0, 1, 1);

  // idem troisieme bouton, en positon 3
  GtkWidget* button3 = gtk_button_new_with_label ("ligne");
  g_signal_connect (button3, "clicked", G_CALLBACK (print_line), &mydata);
  gtk_grid_attach (GTK_GRID (grid),button3, 3, 0, 1, 1);

  // idem quatrieme bouton, en positon 4
  GtkWidget* button4 = gtk_button_new_with_label ("Texte");
  g_signal_connect (button4, "clicked", G_CALLBACK (print_text), &mydata);
  gtk_grid_attach (GTK_GRID (grid),button4, 4, 0, 1, 1);

  // Un label pour afficher du texte simple
  mydata.label=gtk_label_new (TEXTE" 0  ");
  gtk_label_set_justify(GTK_LABEL(mydata.label), GTK_JUSTIFY_CENTER);
  // Taille du texte dans le bouton
  PangoAttribute *attr = pango_attr_size_new_absolute(15 * PANGO_SCALE);
  PangoAttrList *attrlist = pango_attr_list_new();
  pango_attr_list_insert(attrlist, attr);
  gtk_label_set_attributes(GTK_LABEL(mydata.label),attrlist);
  gtk_grid_attach (GTK_GRID (grid),mydata.label, 5, 0, 1, 1);

  // On met a jour la fenetre
  gtk_widget_show_all (mydata.win->window);

  printf("Simple raffraichissement fenêtre graphique => après ajout de widgets. Des boutons devraient être visible dans la fenêtre (mais pas actifs)\n");
  ph_gtk_display_refresh();

  printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
  ph_gtk_display_until_escape_or_n_pressed();

  ph_gtk_destroy_windows(mydata.win);
  /* Et on quitte */
  ph_gtk_quit();

}
