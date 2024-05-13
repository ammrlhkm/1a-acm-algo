#ifndef _PHGTK_H_
#define _PHGTK_H_

#include <gtk/gtk.h>
#include <gdk/gdk.h>
#include <X11/Xlib.h>
#include <math.h>
#include "image.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Indique si on fait une mise a l'echelle quand on redimensionne la fenetre */
typedef enum { PH_NO_RESIZE, PH_RESIZE } ph_resize_t;

/* Position des bits de couleur en ARGB */
#define PH_ALPHA_BIT_POS 24
#define PH_RED_BIT_POS 16
#define PH_GREEN_BIT_POS 8
#define PH_BLUE_BIT_POS 0

/* Masque pour isoler les couleurs en ARGB */
#define PH_ALPHA_MASK (0xFF<<PH_ALPHA_BIT_POS)
#define PH_RED_MASK (0xFF<<PH_RED_BIT_POS)
#define PH_GREEN_MASK (0xFF<<PH_GREEN_BIT_POS)
#define PH_BLUE_MASK (0xFF<<PH_BLUE_BIT_POS)

/* Passer de ARGB a un unsigned int */
#define RGBtoUINT(a,r,g,b) (((a)&0xFF)<<PH_ALPHA_BIT_POS | (((r)&0xFF)<<PH_RED_BIT_POS)|\
                          ((g&0xFF)<<PH_GREEN_BIT_POS)| (((b)&0xFF)<<PH_BLUE_BIT_POS) )
/* Passer d'un unsigned int 32 bits aux couleurs sur 8 bits*/
/* Attention, en interne Gtk, les couleurs sont des reels compris entre 0 et 1 */
#define UINTtoRGB(cl,a,r,g,b) {a = ((cl&PH_ALPHA_MASK)>>24); r = ((cl&PH_RED_MASK)>>16);\
                              g = ((cl&PH_GREEN_MASK)>>8); b= ((cl&PH_BLUE_MASK));}

/* Couleurs predefinies */
#define PH_RED RGBtoUINT(255,255,0,0)
#define PH_GREEN RGBtoUINT(255,0,255,0)
#define PH_BLUE RGBtoUINT(255,0,0,255)
#define PH_BLACK RGBtoUINT(255,0,0,0)
#define PH_WHITE RGBtoUINT(255,255,255,255)
#define PH_YELLOW RGBtoUINT(255,255,255,0)
#define PH_MAGENTA RGBtoUINT(255,255,0,255)
#define PH_CYAN  RGBtoUINT(255,0,255,255)

/* La structure de fenetre Phelma */
typedef struct
{ GtkWidget *window; /* La fenetre principale */
  GtkWidget *grid;   /* qui contient une grille pour ajouter d'autres widgets */
  GtkWidget *d_area; /* widget sur lequel dessiner, inclus dans la grille */
  cairo_t   *cr;    /* surface de dessin */
  cairo_surface_t   *surface;    /* surface de dessin */
  int nl,nc;
  ph_resize_t resize; /* On fait la mise a l'echelle si la fenetre est redimensionnee */
} GtkWindowPhelma;


void ph_gtk_display_until_escape_or_n_pressed();
void ph_gtk_display_until_return_pressed_in_terminal();
void ph_gtk_display_refresh();



void ph_gtk_clear_window (GtkWindowPhelma *g_p);
GtkWindowPhelma* ph_gtk_create_windows( int nl, int nc,  ph_resize_t resize) ;
int ph_gtk_init() ;
void ph_gtk_quit() ;
void ph_gtk_show_window(GtkWindowPhelma* win) ;
GtkWindowPhelma* ph_gtk_destroy_windows(GtkWindowPhelma* win) ;


void ph_gtk_draw_filledrect (GtkWindowPhelma *win,  double x1, double y1, double x2, double y2, unsigned int cl) ;
void ph_gtk_draw_rect (GtkWindowPhelma *win,  double x1, double y1, double x2, double y2, unsigned int cl) ;
void ph_gtk_draw_line (GtkWindowPhelma *win,  double x1, double y1, double x2, double y2, unsigned int cl) ;
void ph_gtk_draw_image_32(GtkWindowPhelma* win, unsigned int** im, int nl, int nc, int offnl, int offnc);
void ph_gtk_draw_circle(GtkWindowPhelma *win,  double x, double y, double r, unsigned int cl) ;
void ph_gtk_draw_disk(GtkWindowPhelma *win,  double x, double y, double r, unsigned int cl) ;
void ph_gtk_draw_text(GtkWindowPhelma *win,  double x, double y,char* text, int ft_size,unsigned int cl);
void ph_gtk_draw_image_8(GtkWindowPhelma* win, unsigned char** im, int nl, int nc, int offnl, int offnc) ;
int ph_gtk_get_drawable_width(GtkWindowPhelma* win) ;
int ph_gtk_get_drawable_height(GtkWindowPhelma* win) ;
void ph_gtk_draw_line_width (GtkWindowPhelma *win,  double x1, double y1, double x2, double y2, unsigned int cl, int w) ;
void ph_gtk_draw_grid(GtkWindowPhelma* f1, int nl, int nc,int diml, int dimc, int offsetx, int offsety,int cl);
cairo_pattern_t * ph_argb_to_color(unsigned int cl) ;

/** \brief  Affichage partiel d'une courbe continue dans un tableau sur une fenetre graphique en spécifiant l'axe des X et l'echelle de l'axe des ordonnées.
* \details : affiche la courbe contenue dans le tableau \a tab (valeur sur 8 bits entre -128 et 127) de \a nbpoints points
* avec la couleur \a coul. Seuls les points dont les indices sont compris entre \a imin et \a imax seront dessinés. L'axe des
* orodnnées est compris entre les valeurs fournies \a min et \a max.

* L'axe des X est compris entre \a imin et \a imax
* Seule cette partie de la courbe est affichée

* L'axe des Y est compris entre \a min et \a max
* c'est à dire que la courbe n'est pas pleine echelle en Y

* @param [in] f1 : la fenetre d'affichage
* @param [in] tab : les valeurs a dessiner
* @param [in] nbpoints : le nombre de points du tableau à dessiner
* @param [in] imin : l'indice de début des valeurs à dessiner
* @param [in] imax : l'incide de fin des valeurs à dessiner
* @param [in] min : la valeur min de l'axe des ordonnées
* @param [in] max : la valeur max de l'axe des ordonnées
* @param [in] coul : la couleur pour dessiner la courbe

*/
void ph_gtk_draw_tab_s8_scale_y_part_x(GtkWindowPhelma* win,  char* tab, int nbval,  char min,  char max, int imin, int imax, unsigned int coul) ;

void ph_gtk_draw_tab_s8_scale_y(GtkWindowPhelma* win,  char* tab, int nbval, char min, char max, unsigned int coul);

void ph_gtk_draw_tab_s8(GtkWindowPhelma* win,  char* tab, int nbval, unsigned int coul) ;

void ph_gtk_draw_audio_marker(GtkWindowPhelma* win,  int nbval,  int oldval, int curval, unsigned int coul) ;

void ph_gtk_draw_tab_d_scale_y_part_x(GtkWindowPhelma* win,  double* tab, int nbval,  double min,  double max, int imin, int imax, unsigned int coul) ;

void ph_gtk_draw_tab_d_scale_y(GtkWindowPhelma* win,  double* tab, int nbval, double min, double max, unsigned int coul);

void ph_gtk_draw_tab_d(GtkWindowPhelma* win,  double* tab, int nbval, unsigned int coul) ;

#ifdef __cplusplus
}
#endif

#endif
