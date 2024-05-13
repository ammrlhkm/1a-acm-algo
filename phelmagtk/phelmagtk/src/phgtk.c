#include <stdarg.h>
#include <unistd.h>
#include <stdlib.h>
#include <termios.h>
#include <sys/ioctl.h>

#include "phgtk.h"
//#define PH_GTK_DEBUG

int kbhit(void) {
    int nbbytes;
    static int initflag = 0;
    struct termios term;

    if (!initflag) {
        tcgetattr(STDIN_FILENO, &term);
        term.c_lflag &= ~ICANON;
        tcsetattr(STDIN_FILENO, TCSANOW, &term);
        setbuf(stdin, NULL);
        initflag = 1;
    }
    ioctl(STDIN_FILENO, FIONREAD, &nbbytes);
    return nbbytes;
}

void disable_raw_mode()
{
    struct termios term;
    tcgetattr(0, &term);
    term.c_lflag |= ICANON | ECHO;
    tcsetattr(0, TCSANOW, &term);
}


/* Handle button press events by either drawing a rectangle
* or clearing the surface, depending on which button was pressed.
* The ::button-press signal handler receives a GdkEventButton
* struct which contains this information.
*/

// handler pour quitter boucle event quand event clavier touche ESC ou n
static gboolean key_press_event_handler (GtkWidget*widget, GdkEventKey*event,gpointer data){
  GtkWindowPhelma *g_p = (GtkWindowPhelma *) data;
  //if (g_p->surface) cairo_surface_destroy(g_p->surface);
  //gtk_widget_destroy(g_p->window);g_p->window=NULL;
  //gtk_main_quit ();
  #ifdef PH_GTK_DEBUG
  printf("key_press_event_handler \n");
  #endif
  if (event->keyval == GDK_KEY_Escape || event->keyval == GDK_KEY_n) {
    #ifdef PH_GTK_DEBUG
    printf("   esc pressed => calls gtk_main_quit \n");
    #endif
    if(gtk_main_level() > 0){
      gtk_main_quit();
    }
    return TRUE;
  }
  return FALSE;
}


void ph_gtk_display_refresh(){
  #ifdef PH_GTK_DEBUG
  printf("ENTER  ph_gtk_display_refresh\n");
  #endif

  while(gtk_events_pending()) {
    #ifdef PH_GTK_DEBUG
    printf("ph_gtk_display_refresh gtk_events_pending\n");
    #endif
    gtk_main_iteration_do(TRUE);
  }

  // HACK NC : je ne comprends aps pourquoi le while qui précède n'est pas suffisant
  // peut etre un timer mis en place dans gtk qui arrive un peu plus tard ?
  // Tentative de hack... qui ne marchera pas a tous les coups...
  // #define PH_GTK_NB_PROCESS_PENDING_EVENTS 100000
  // int i;
  // for(i = 0 ; i < PH_GTK_NB_PROCESS_PENDING_EVENTS ; i ++){
  //   gtk_main_iteration_do(FALSE);
  // }

  // //Slepp un moment ne corrige pas le pb...
  // //printf("sleeps\n");
  // useconds_t nb_micro_sec = 10000;
  // usleep(nb_micro_sec);
  // //printf("END sleeps\n");
  //
  //   while(gtk_events_pending()) {
  // #ifdef PH_GTK_DEBUG
  //     printf("ph_gtk_display_refresh gtk_events_pending\n");
  // #endif
  //      gtk_main_iteration_do(TRUE);
  //   }

  #ifdef PH_GTK_DEBUG
  printf("LEAVES  ph_gtk_display_refresh\n");
  #endif
}

void ph_gtk_display_until_return_pressed_in_terminal(){
  int buffer,nb;
  #ifdef PH_GTK_DEBUG
    printf("ENTER  ph_gtk_display_until_return_pressed_in_terminal\n");
  #endif
    while((nb=kbhit())==0) {
      // printf("ph_gtk_display_refresh gtk_events_pending\n");
      gtk_main_iteration_do(FALSE);
    }
    if ((read(STDIN_FILENO, &buffer, sizeof(char))) == -1) {
        fprintf(stderr, "Erreur durant la lecture.\n");
    }
    disable_raw_mode();
    #ifdef PH_GTK_DEBUG
      printf("LEAVES  ph_gtk_display_until_return_pressed_in_terminal\n");
    #endif
}


void ph_gtk_display_until_escape_or_n_pressed(){
  #ifdef PH_GTK_DEBUG
  printf("ENTER  ph_gtk_display_until_escape_or_n_pressed\n");
  #endif

  gtk_main ();

  #ifdef PH_GTK_DEBUG
  printf("LEAVES  ph_gtk_display_until_escape_or_n_pressed\n");
  #endif

}


static gboolean  on_area_size_allocate (GtkWidget *area,GdkRectangle *rect, gpointer data){
  GtkWindowPhelma *win = (GtkWindowPhelma *)data;

  cairo_t *cr;
  /* Sauvegarde de l'ancien dessin */
  cairo_surface_t *old_surface = win->surface;
  double dw = gtk_widget_get_allocated_width (win->d_area);
  double dh = gtk_widget_get_allocated_height (win->d_area);
  win->surface = gdk_window_create_similar_surface (gtk_widget_get_window (win->window),
                    CAIRO_CONTENT_COLOR_ALPHA, dw,dh);
                       /* Creation du nouveau dessin */

  if (win->resize==PH_RESIZE) {
    // Version qui gere l'echelle a l'agrandissement
    cairo_matrix_t mat;

    cr = cairo_create (win->surface);
    //cairo_save (cr);
    cairo_matrix_init_identity (& mat);
    cairo_matrix_scale (& mat, dw/win->nc, dh/win->nl);
    cairo_set_matrix (cr, & mat);
    cairo_pattern_set_filter (cairo_get_source (cr), CAIRO_FILTER_BEST);
    cairo_set_source_surface (cr,old_surface, 0, 0);
    //cairo_set_operator (cr, CAIRO_OPERATOR_SOURCE);
    cairo_paint (cr);
    //cairo_restore(cr);
    cairo_destroy (cr);
    if (old_surface)  cairo_surface_destroy (old_surface);
  }
  else {
    // Version ou on ne redimensionne pas le contenu
    // mais ou on redessine l'ancienne fenetre sur la nouvelle
    /* Le contexte graphique pour afficher */
    cr = cairo_create (win->surface);
    /* en blanc */
    cairo_set_source_rgb (cr, 1, 1, 1);
    cairo_paint (cr);
    cairo_destroy (cr);
    /* On restaure l'ancienne surface */
    if (old_surface) {
      cr = cairo_create (win->surface);
      cairo_set_source_surface (cr,old_surface, 0, 0);
      //cairo_set_operator (cr, CAIRO_OPERATOR_SOURCE);
      cairo_paint (cr);
      cairo_destroy (cr);
      cairo_surface_destroy (old_surface);
    }
  }
  win->nl=dh;
  win->nc=dw;
  while(gtk_events_pending()) {
    #ifdef PH_GTK_DEBUG
    printf("on_area_size_allocate gtk_events_pending\n");
    #endif
    gtk_main_iteration_do(FALSE);
  }
  return FALSE;
}

/*
Pour attendre la creation de la fenetre qui est dnas un autre thread
Pas beau du tout, mais pas de thread en Gtk.
*/
 static void waitforwindow(GtkWindowPhelma* win) {
   struct timespec remaining, request = {0,1000000};
   double dw = gtk_widget_get_allocated_width (win->d_area);
   double dh = gtk_widget_get_allocated_height (win->d_area);
   while (dw!=win->nc || dh!=win->nl) {
     dh=gtk_widget_get_allocated_height (win->d_area);
     dw= gtk_widget_get_allocated_width (win->d_area);
   //sleep(1);
    nanosleep(&request, &remaining);
  }
}

static gboolean delete_event_handler (GtkWidget*widget, GdkEvent*event,gpointer data){
  GtkWindowPhelma *g_p = (GtkWindowPhelma *) data;
  if (g_p->surface) cairo_surface_destroy(g_p->surface);
  gtk_widget_destroy(g_p->window);g_p->window=NULL;
  gtk_main_quit ();
  return FALSE;
}

static gboolean draw_event_handler (GtkWidget *widget, cairo_t   *cr, gpointer   data){
  GtkWindowPhelma *g_p = (GtkWindowPhelma *)data;
  cairo_set_source_surface (cr, g_p->surface, 0, 0);
  cairo_paint (cr);
  return FALSE;
}

int ph_gtk_init() {
  // XInitThreads();
   gtk_init (0,NULL);
   return 0;
}

void ph_gtk_quit() {
}

void ph_gtk_show_window(GtkWindowPhelma* win) {
  gtk_widget_queue_draw(win->window);
  while(gtk_events_pending()) {
    #ifdef PH_GTK_DEBUG
    printf("ph_gtk_show_window gtk_events_pending\n");
    #endif
    gtk_main_iteration_do(FALSE);
  }
}

GtkWindowPhelma* ph_gtk_destroy_windows(GtkWindowPhelma* win) {
  if (win) {
    if (win->window) gtk_widget_destroy(win->window);
    if (win->surface) cairo_surface_destroy(win->surface);
    free(win);
    return NULL;
  }
  return NULL;
}

GtkWindowPhelma* ph_gtk_create_windows( int nl, int nv, ph_resize_t resize) {
  GtkWindowPhelma* g_p;
  g_p= (GtkWindowPhelma *)calloc(1,sizeof(GtkWindowPhelma));
  g_p->nl=nl;
  g_p->nc=nv;
  g_p->resize=resize;
  /* création de la fenêtre */
  g_p->window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
  gtk_window_set_default_size (GTK_WINDOW (g_p->window), nl,nv);
  gtk_container_set_border_width (GTK_CONTAINER (g_p->window), 10);
  if( g_p->resize == PH_NO_RESIZE) {
    gtk_window_set_resizable (GTK_WINDOW(g_p->window), 0);
  }
  g_signal_connect (g_p->window, "delete_event", G_CALLBACK (delete_event_handler), g_p);
  gtk_widget_show_all (g_p->window);

  // NC pour gtk_quit() quand clic sur N ou ESC
  g_signal_connect (g_p->window, "key_press_event", G_CALLBACK (key_press_event_handler), g_p);


  /* Le container grid pour le cas ou on veut mettre plusieurs widgets */
  g_p->grid = gtk_grid_new ();
  gtk_container_add (GTK_CONTAINER (g_p->window), g_p->grid);
  gtk_widget_show_all (g_p->window);

  /* création du widget sur lequel dessiner, une drawing area */
  g_p->d_area = gtk_drawing_area_new ();
  gtk_widget_set_size_request (g_p->d_area, nl, nv);
  g_p->surface = gdk_window_create_similar_surface (gtk_widget_get_window (g_p->window),CAIRO_CONTENT_COLOR_ALPHA,nv,nl);
  /* On indique que la drawing area prend le maximum de place disponible */
  gtk_widget_set_hexpand (g_p->d_area, TRUE);
  gtk_widget_set_vexpand (g_p->d_area, TRUE);

  gtk_grid_attach (GTK_GRID (g_p->grid), g_p->d_area, 0, 0, 1, 1);
  //gtk_container_add (GTK_CONTAINER (g_p->grid), g_p->d_area);
  gtk_widget_show_all (g_p->window);

  /* On ecoute les evenements suivants */
  gtk_widget_add_events(g_p->window,GDK_CONFIGURE);
  gtk_widget_add_events(g_p->d_area,GDK_BUTTON_PRESS_MASK|GDK_BUTTON_RELEASE_MASK|GDK_POINTER_MOTION_HINT_MASK| GDK_POINTER_MOTION_MASK );

  /* Le callback de dessin de la zone dessinable */
  g_signal_connect (g_p->d_area, "draw", G_CALLBACK (draw_event_handler),g_p);
  /* Le callback avec mise a l'echelle ou ajoutant un fond blanc selon la valeur de win->resize */
  g_signal_connect (g_p->d_area, "size-allocate",G_CALLBACK (on_area_size_allocate), g_p);
  //g_signal_connect (g_p->d_area, "configure-event",G_CALLBACK (on_area_size_allocate), g_p);

  //ph_gtk_clear_window (g_p);

  while(gtk_events_pending()) {
    #ifdef PH_GTK_DEBUG
    printf("ph_gtk_create_windows gtk_events_pending\n");
    #endif
    gtk_main_iteration_do(FALSE);
  }
  // Ajout MD, remplace le HACK NC
  double dw= gtk_widget_get_allocated_width (g_p->d_area);
  double dh=gtk_widget_get_allocated_height (g_p->d_area);
  while (dw!=g_p->nc || dh!=g_p->nl) {
    dh=gtk_widget_get_allocated_height (g_p->d_area);
    dw= gtk_widget_get_allocated_width (g_p->d_area);
    if (gtk_events_pending()) gtk_main_iteration_do(FALSE);
  }
  return g_p;
}


cairo_pattern_t * ph_argb_to_color(unsigned int cl) {
  cairo_pattern_t * color;
  double red, green, blue, alpha;
  UINTtoRGB(cl, alpha, red, green, blue)
  alpha/=255. ; red /=255.; green/=255.; blue/=255.;
  color= cairo_pattern_create_rgba (red, green, blue, alpha);
  return color;
}

// Couleur en 32 bits ARGB
void ph_gtk_draw_filledrect(GtkWindowPhelma *win,  double x1, double y1, double x2, double y2, unsigned int cl) {
  cairo_t* cr;
  // waitforwindow(win);
  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(cl);
  cairo_set_source (cr, color);

  cairo_rectangle (cr, x1, y1,x2-x1,y2-y1);
  cairo_fill (cr);
  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}

void ph_gtk_draw_rect(GtkWindowPhelma *win,  double x1, double y1, double x2, double y2, unsigned int cl) {
  cairo_t* cr;
  // waitforwindow(win);
  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(cl);
  cairo_set_source (cr, color);

  cairo_move_to (cr, x1, y1);
  cairo_rel_line_to (cr, x2-x1, 0);
  cairo_rel_line_to (cr, 0, y2-y1);
  cairo_rel_line_to (cr, -x2+x1, 0);
  cairo_rel_line_to (cr, 0,-y2+y1);
  cairo_stroke (cr);
  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}

void ph_gtk_draw_line (GtkWindowPhelma *win,  double x1, double y1, double x2, double y2, unsigned int cl) {
  ph_gtk_draw_line_width (win, x1, y1, x2, y2, cl, 1) ;
}

void ph_gtk_draw_line_width (GtkWindowPhelma *win,  double x1, double y1, double x2, double y2, unsigned int cl, int width) {
  cairo_t* cr;
  // waitforwindow(win);
  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(cl);
  cairo_set_source (cr, color);
  cairo_set_antialias(cr,CAIRO_ANTIALIAS_FAST);
  cairo_set_line_width (cr, width);
  cairo_move_to(cr,x1, y1);
  cairo_line_to(cr,x2, y2);
  cairo_stroke (cr);
  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}

void ph_gtk_draw_circle(GtkWindowPhelma *win,  double x, double y, double r, unsigned int cl) {
  cairo_t* cr;
  // waitforwindow(win);

  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(cl);
  cairo_set_source (cr, color);
  //cairo_set_line_width(cr, 0.5);
  cairo_arc(cr,x,y,r, 0, 2*M_PI);
  cairo_stroke (cr);
  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}

void ph_gtk_draw_disk(GtkWindowPhelma *win,  double x, double y, double r, unsigned int cl) {
  cairo_t* cr;
  // waitforwindow(win);

  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(cl);
  cairo_set_source (cr, color);

  cairo_arc(cr,x,y,r, 0, 2*M_PI);
  cairo_fill (cr);
  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}


void ph_gtk_clear_window(GtkWindowPhelma *g_p){
  cairo_t *cr;
  cr = cairo_create (g_p->surface);
  cairo_set_source_rgb (cr, 1, 1, 1);
  cairo_paint (cr);
  cairo_destroy (cr);

  while(gtk_events_pending()) {
    #ifdef PH_GTK_DEBUG
    printf("ph_gtk_clear_window gtk_events_pending\n");
    #endif
    gtk_main_iteration_do(FALSE);
  }
}


void ph_gtk_draw_image_32(GtkWindowPhelma* win, unsigned int** im, int nl, int nc, int offnl, int offnc) {
  cairo_t *cr;
  cairo_matrix_t mat;
  // waitforwindow(win);

  cairo_surface_t* source = cairo_image_surface_create_for_data ((unsigned char*) *im,CAIRO_FORMAT_ARGB32,nc,nl,nc*sizeof(**im));
  cr = cairo_create (win->surface);
  cairo_set_source_surface (cr,source,offnc, offnl);
  /* POur une interpolation quand on resize la fenetre */
  cairo_pattern_set_filter (cairo_get_source (cr), CAIRO_FILTER_BEST);
  cairo_paint (cr);
  cairo_destroy (cr);
  cairo_surface_destroy(source);
  //ph_gtk_show_window(win); // Plutot un refresh et en dehors de la fonction
  gtk_widget_queue_draw(win->window); // Remplace le show_window
}

void ph_gtk_draw_text(GtkWindowPhelma *win,  double x, double y,char* text, int font_size, unsigned int cl) {
  cairo_t* cr;
  // waitforwindow(win);

  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(cl);
  cairo_set_source (cr, color);
  cairo_select_font_face(cr, "sans-serif",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_NORMAL );
  cairo_set_font_size(cr, font_size);

  cairo_move_to(cr, x,y);
  cairo_show_text(cr,text);
  //gtk_widget_queue_draw(win->window);

  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);

}

void ph_gtk_draw_image_8(GtkWindowPhelma* win, unsigned char** im, int nl, int nc, int offnl, int offnc) {
  unsigned int** ims=ph_im8toim32(im,nl,nc);
  if (ims==NULL) return;
  ph_gtk_draw_image_32(win,ims,nl,nc,offnl, offnc);
  PH_DestroyImage((void**) ims);
  //ph_gtk_show_window(win); // Plputot un refresh et en dehors de la fonction
}

int ph_gtk_get_drawable_width(GtkWindowPhelma* win) {
  return win->d_area ? gtk_widget_get_allocated_width(win->d_area) :-1;
}

int ph_gtk_get_drawable_height(GtkWindowPhelma* win) {
  return win->d_area ? gtk_widget_get_allocated_height(win->d_area) :-1;
}
