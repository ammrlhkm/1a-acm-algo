#include <float.h>
#include <phgtk.h>

void ph_gtk_draw_tab_d_scale_y_part_x_sample_per_sample(GtkWindowPhelma* win,  double* tab, int nbval, double min, double max, int imin, int imax, unsigned int coul) {
  int i;
  if (nbval<=0 || min>=max) return;

  cairo_t* cr;
  // waitforwindow(win);
  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(coul);
  cairo_set_source (cr, color);

  double dw = gtk_widget_get_allocated_width (win->d_area);
  double dh = gtk_widget_get_allocated_height (win->d_area);

  double dx_tab_to_win = dw/nbval;
  double dy_tab_to_win = dh/(max-min);


  cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
  cairo_set_antialias(cr, CAIRO_ANTIALIAS_NONE);
  cairo_set_line_join(cr, CAIRO_LINE_JOIN_BEVEL);
  cairo_set_line_width(cr, 1);

  double x1 = imin * dx_tab_to_win;
  double y1 = dh/2 - tab[imin] * dy_tab_to_win;
  cairo_move_to(cr,x1, y1);
  for (i=imin+1; i<=imax; i++) {
    double x2  = i * dx_tab_to_win;
    double y2 = dh/2 - tab[i] * dy_tab_to_win;
    //printf("PROCESS %d val %d x %d y %d\n", i, tab[i], x2, y2);
    cairo_line_to(cr,x2, y2);
    x1=x2;
    y1=y2;
  }
  cairo_stroke (cr);

  if(nbval <  dw / 2) {
    for (i=imin; i<=imax; i++) {
      //printf("PROCESS SQUARE %d\n", i);
      #define SIZE_SQUARE_PIXEL 4

      double x  = i * dx_tab_to_win;
      double y = dh/2 - tab[i] * dy_tab_to_win;
      cairo_move_to (cr, x-SIZE_SQUARE_PIXEL/2, y-SIZE_SQUARE_PIXEL/2);
      cairo_rel_line_to (cr, SIZE_SQUARE_PIXEL, 0);
      cairo_rel_line_to (cr, 0, SIZE_SQUARE_PIXEL);
      cairo_rel_line_to (cr, -SIZE_SQUARE_PIXEL,0);
      cairo_fill (cr);
    }
  }

  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}

#ifndef MIN
#define MIN(a,b) (((a)<(b))?(a):(b))
#endif

#ifndef MAX
#define MAX(a,b) (((a)>(b))?(a):(b))
#endif


static void array_min_max_d(double* tab, int imin, int imax, double *pmin, double *pmax) {
  *pmin = tab[imin];
  *pmax = tab[imax];
  int i ;
  for(i=imin;i<imax;i++) {
    *pmax = MAX(*pmax, tab[i]);
    *pmin = MIN(*pmin, tab[i]);
    if(tab[i] > *pmax) {
      *pmax = tab[i];
    }
    if(tab[i] < *pmin) {
      *pmin = tab[i];
    }
  }
}




static void ph_gtk_draw_tab_d_scale_y_part_x_pixel_per_pixel(GtkWindowPhelma* win,  double* tab, int nbval, double min, double max, int imin, int imax, unsigned int coul) {
  int i;
  if (nbval<=0 || min>=max) return;

  cairo_t* cr;
  // waitforwindow(win);
  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(coul);
  cairo_set_source (cr, color);

  double dw = gtk_widget_get_allocated_width (win->d_area);
  double dh = gtk_widget_get_allocated_height (win->d_area);

  double dx_tab_to_win = dw/nbval;
  double dy_tab_to_win = dh/(max-min);

  cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
  cairo_set_antialias(cr, CAIRO_ANTIALIAS_NONE);
  cairo_set_line_join(cr, CAIRO_LINE_JOIN_BEVEL);
  cairo_set_line_width(cr, 1);

  double x = imin * dx_tab_to_win;
  double ymin = dh/2 - tab[imin] * dy_tab_to_win;
  double ymax = ymin;
  //printf("BOUCLE DESSIN\n");
  for (i=imin+1; i<=imax; i++) {
    int xnew  = i * dx_tab_to_win;
    int ynew = dh/2 - tab[i] * dy_tab_to_win;
    if(xnew == x) {
      ymin = MIN(ymin, ynew);
      ymax = MAX(ymax, ynew);
    } else {
      cairo_move_to(cr, x, ymin);
      cairo_line_to(cr, x, ymax+1); // HACK +1 au cas ou signal plat (sinon pas grave...)
      cairo_stroke (cr);
      x = xnew;
      ymin = ymax = ynew;
    }
  }
  cairo_move_to(cr, x, ymin);
  cairo_line_to(cr, x, ymax);
  cairo_stroke (cr);

  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}



void ph_gtk_draw_tab_d_scale_y_part_x(GtkWindowPhelma* win,  double* tab, int nbval, double min, double max, int imin, int imax, unsigned int coul) {
  if (nbval<=0 || min>=max) return;

  double dw = gtk_widget_get_allocated_width (win->d_area);

  if(nbval > 2 * dw) {
    ph_gtk_draw_tab_d_scale_y_part_x_pixel_per_pixel(win, tab, nbval, min, max, imin, imax, coul);
  } else {
    ph_gtk_draw_tab_d_scale_y_part_x_sample_per_sample(win, tab, nbval, min, max, imin, imax, coul);
  }
}

void ph_gtk_draw_tab_d_scale_y(GtkWindowPhelma* win,  double* tab, int nbval, double min, double max, unsigned int coul) {
  ph_gtk_draw_tab_d_scale_y_part_x(win, tab, nbval, min, max, 0, nbval-1, coul);
}

void ph_gtk_draw_tab_d(GtkWindowPhelma* win,  double* tab, int nbval, unsigned int coul) {
  ph_gtk_draw_tab_d_scale_y_part_x(win, tab, nbval, -DBL_MAX, DBL_MAX, 0, nbval-1, coul);
}


void ph_gtk_draw_tab_s8_scale_y_part_x_sample_per_sample(GtkWindowPhelma* win,  char* tab, int nbval, char min, char max, int imin, int imax, unsigned int coul) {
  int i, i1,val1,i2,val2;
  if (nbval<=0 || min>=max) return;

  cairo_t* cr;
  // waitforwindow(win);
  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(coul);
  cairo_set_source (cr, color);

  double dw = gtk_widget_get_allocated_width (win->d_area);
  double dh = gtk_widget_get_allocated_height (win->d_area);

  double dx_tab_to_win = dw/nbval;
  double dy_tab_to_win = dh/(max-min);


  cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
  cairo_set_antialias(cr, CAIRO_ANTIALIAS_NONE);
  cairo_set_line_join(cr, CAIRO_LINE_JOIN_BEVEL);
  cairo_set_line_width(cr, 1);

  int x1 = imin * dx_tab_to_win;
  int y1 = dh/2 - tab[imin] * dy_tab_to_win;
  cairo_move_to(cr,x1, y1);
  for (i=imin+1; i<=imax; i++) {
    int x2  = i * dx_tab_to_win;
    int y2 = dh/2 - tab[i] * dy_tab_to_win;
    //printf("PROCESS %d val %d x %d y %d\n", i, tab[i], x2, y2);
    cairo_line_to(cr,x2, y2);
    x1=x2;
    y1=y2;
  }
  cairo_stroke (cr);

  if(nbval <  dw / 2) {
    for (i=imin; i<=imax; i++) {
      //printf("PROCESS SQUARE %d\n", i);
      #define SIZE_SQUARE_PIXEL 4

      int x  = i * dx_tab_to_win;
      int y = dh/2 - tab[i] * dy_tab_to_win;
      cairo_move_to (cr, x-SIZE_SQUARE_PIXEL/2, y-SIZE_SQUARE_PIXEL/2);
      cairo_rel_line_to (cr, SIZE_SQUARE_PIXEL, 0);
      cairo_rel_line_to (cr, 0, SIZE_SQUARE_PIXEL);
      cairo_rel_line_to (cr, -SIZE_SQUARE_PIXEL,0);
      cairo_fill (cr);
    }
  }

  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}

#ifndef MIN
#define MIN(a,b) (((a)<(b))?(a):(b))
#endif

#ifndef MAX
#define MAX(a,b) (((a)>(b))?(a):(b))
#endif


static void array_min_max_u8(char* tab, int imin, int imax, char *pmin, char *pmax) {
  *pmin = tab[imin];
  *pmax = tab[imax];
  int i ;
  for(i=imin;i<imax;i++) {
    *pmax = MAX(*pmax, tab[i]);
    *pmin = MIN(*pmin, tab[i]);
    if(tab[i] > *pmax) {
      *pmax = tab[i];
    }
    if(tab[i] < *pmin) {
      *pmin = tab[i];
    }
  }
}




static void ph_gtk_draw_tab_s8_scale_y_part_x_pixel_per_pixel(GtkWindowPhelma* win,  char* tab, int nbval, char min, char max, int imin, int imax, unsigned int coul) {
  int i, i1,val1,i2,val2;
  if (nbval<=0 || min>=max) return;

  cairo_t* cr;
  // waitforwindow(win);
  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(coul);
  cairo_set_source (cr, color);

  double dw = gtk_widget_get_allocated_width (win->d_area);
  double dh = gtk_widget_get_allocated_height (win->d_area);

  double dx_tab_to_win = dw/nbval;
  double dy_tab_to_win = dh/(max-min);

  cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
  cairo_set_antialias(cr, CAIRO_ANTIALIAS_NONE);
  cairo_set_line_join(cr, CAIRO_LINE_JOIN_BEVEL);
  cairo_set_line_width(cr, 1);

  int x = imin * dx_tab_to_win;
  int ymin = dh/2 - tab[imin] * dy_tab_to_win;
  int ymax = ymin;
  //printf("BOUCLE DESSIN\n");
  for (i=imin+1; i<=imax; i++) {
    int xnew  = i * dx_tab_to_win;
    int ynew = dh/2 - tab[i] * dy_tab_to_win;
    if(xnew == x) {
      ymin = MIN(ymin, ynew);
      ymax = MAX(ymax, ynew);
    } else {
      cairo_move_to(cr, x, ymin);
      cairo_line_to(cr, x, ymax+1); // HACK +1 au cas ou signal plat (sinon pas grave...)
      cairo_stroke (cr);
      x = xnew;
      ymin = ymax = ynew;
    }
  }
  cairo_move_to(cr, x, ymin);
  cairo_line_to(cr, x, ymax);
  cairo_stroke (cr);

  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}



void ph_gtk_draw_tab_s8_scale_y_part_x(GtkWindowPhelma* win,  char* tab, int nbval, char min, char max, int imin, int imax, unsigned int coul) {
  int i, i1,val1,i2,val2;
  if (nbval<=0 || min>=max) return;

  double dw = gtk_widget_get_allocated_width (win->d_area);

  if(nbval > 2 * dw) {
    ph_gtk_draw_tab_s8_scale_y_part_x_pixel_per_pixel(win, tab, nbval, min, max, imin, imax, coul);
  } else {
    ph_gtk_draw_tab_s8_scale_y_part_x_sample_per_sample(win, tab, nbval, min, max, imin, imax, coul);
  }
}

void ph_gtk_draw_tab_s8_scale_y(GtkWindowPhelma* win,  char* tab, int nbval, char min, char max, unsigned int coul) {
  ph_gtk_draw_tab_s8_scale_y_part_x(win, tab, nbval, min, max, 0, nbval-1, coul);
}

void ph_gtk_draw_tab_s8(GtkWindowPhelma* win,  char* tab, int nbval, unsigned int coul) {
  ph_gtk_draw_tab_s8_scale_y_part_x(win, tab, nbval, -128, 127, 0, nbval-1, coul);
}


void ph_gtk_draw_audio_marker(GtkWindowPhelma* win,  int nbval,  int oldval, int curval, unsigned int coul) {
  cairo_t* cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(coul);
  cairo_set_source (cr, color);

  double dw = gtk_widget_get_allocated_width (win->d_area);
  double dh = gtk_widget_get_allocated_height (win->d_area);
  double dx_tab_to_win = dw/nbval;
  // double dy_tab_to_win = dh/(max-min);

  double x1 ;

  if(oldval != -1){
    x1 = oldval * dx_tab_to_win;
    cairo_set_operator (cr, CAIRO_OPERATOR_ADD);
    cairo_move_to(cr,x1, 0);
    cairo_line_to(cr,x1, dh-1);
    cairo_stroke (cr);
  }

  if(curval != -1){
    x1 = curval * dx_tab_to_win;
    cairo_set_operator (cr, CAIRO_OPERATOR_DIFFERENCE);
    cairo_move_to(cr,x1, 0);
    cairo_line_to(cr,x1, dh-1);
    cairo_stroke (cr);
  }

  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}

void ph_gtk_draw_grid(GtkWindowPhelma* f1, int nl, int nc,int diml, int dimc, int offsetx, int offsety, int cl) {  int i;
  for (i=0; i<=nl; i++)  /* Lignes horizontales */
      ph_gtk_draw_line (f1,offsetx,offsety+(i*diml),offsetx+dimc*nc,offsety+(i*diml), cl);
  for (i=0; i<=nc; i++)  /* Lignes verticales */
      ph_gtk_draw_line (f1,offsetx+(i*dimc),offsety,offsetx+(i*dimc),offsety+diml*nl, cl);
}
