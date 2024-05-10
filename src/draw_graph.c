#include "draw_graph.h"
#include <math.h>
#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif


void offset_xy(graph_t g, double *offset_x, double *offset_y, double factor)
{
  double min_x = INT_MAX;
  double min_y = INT_MAX;
  double max_x = 0;
  double max_y = 0;
  for (int i = 0; i < g->numOf_vertices; i++)
  {
    if (g->data[i]->x < min_x)
    {
      min_x = g->data[i]->x;
    }
    if (g->data[i]->y < min_y)
    {
      min_y = g->data[i]->y;
    }
    if (g->data[i]->x > max_x)
    {
      max_x = g->data[i]->x;
    }
    if (g->data[i]->y > max_y)
    {
      max_y = g->data[i]->y;
    }
  }
  // printf("min_x = %f, min_y = %f, max_x = %f, max_y = %f\n", min_x, min_y, max_x, max_y);
  *offset_x = X_CENTER_OFFSET((min_x + max_x) * factor);
  *offset_y = Y_CENTER_OFFSET((min_y + max_y) * factor);
}

GtkWindowPhelma *graph_ihm_build(graph_t g)
{
  /* Initialisation du systeme graphique */
  if (0 != ph_gtk_init())
  {
    fprintf(stderr, "%s\n", "Initialisation graphique impossible");
    exit(EXIT_FAILURE);
  }
  GtkWindowPhelma *win = ph_gtk_create_windows(DIMX, DIMY, PH_NO_RESIZE);
  return win;
}

void draw_graph(GtkWindowPhelma *win, graph_t graph, double factor)
{
  double offset_x, offset_y;
  offset_xy(graph, &offset_x, &offset_y, factor);
  // printf("offset_x = %f, offset_y = %f\n", offset_x, offset_y);

  // Draw edges
  for (int i = 0; i < graph->numOf_vertices; i++)
  {
    // Draw edges for the current vertex
    list_edge_t p = graph->data[i]->edges;
    while (p != NULL)
    {
      // Get the vertex at the other end of the edge
      vertex_t other_vertex = graph->data[p->val.id_arrival];

      // Draw the edge
      // printf("Drawing edge from %s(%f, %f) to %s(%f, %f) with cost %f\n", graph->data[i]->name, graph->data[i]->x, graph->data[i]->y, other_vertex->name, other_vertex->x, other_vertex->y, p->val.cost);
      draw_edge(win, p->val, graph->data[i]->x, graph->data[i]->y, other_vertex->x, other_vertex->y, factor, offset_x, offset_y, NONE);
      draw_edge_text(win, p->val, graph->data[i]->x, graph->data[i]->y, other_vertex->x, other_vertex->y, factor, offset_x, offset_y);

      // Move to the next edge
      p = p->next;
    }
  }
  // Draw vertices
  for (int i = 0; i < graph->numOf_vertices; i++)
  {
    // Draw vertices
    draw_vertex(win, graph->data[i], factor, i, offset_x, offset_y);
  }

  // Show the window
  ph_gtk_show_window(win);
}

void draw_vertex(GtkWindowPhelma *win, vertex_t vertex, double factor, int id, double offset_x, double offset_y)
{
  double radius = factor * VERTEX_RADIUS;
  double size = factor * VERTEX_TEXT_SIZE;
  double x_text;
  double y_text = vertex->y * factor + radius * VERTEX_TEXT_Y_OFFSET;
  if (id < 10)
    x_text = vertex->x * factor - radius * VERTEX_TEXT_X_OFFSET_1;
  else
    x_text = vertex->x * factor - radius * VERTEX_TEXT_X_OFFSET_2;
  // Draw a circle for the vertex
  ph_gtk_draw_circle(win, vertex->x * factor + offset_x, vertex->y * factor + offset_y, radius, PH_RED);
  ph_gtk_draw_disk(win, vertex->x * factor + offset_x, vertex->y * factor + offset_y, radius, PH_YELLOW);
  // Draw the vertex name at the center of the circle
  char id_str[10];
  sprintf(id_str, "%d", id);
  ph_gtk_draw_text(win, x_text + offset_x, y_text + offset_y, id_str, size, PH_BLUE);

}

void draw_edge(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y, acm_choice_t acm_choice)
{
  // Draw a line for the edge
  if (acm_choice == PRIM)
  {
    ph_gtk_draw_line_width(win, x_start * factor + offset_x, y_start * factor + offset_y, x_end * factor + offset_x, y_end * factor + offset_y, PH_GREEN, EDGE_WIDTH*5);
    return;
  }
  else if (acm_choice == KRUSKAL)
  {
    ph_gtk_draw_line_width(win, x_start * factor + offset_x, y_start * factor + offset_y, x_end * factor + offset_x, y_end * factor + offset_y, PH_MAGENTA, EDGE_WIDTH*5);
    return;
  }
  else if (acm_choice == NONE)
  {
    ph_gtk_draw_line_width(win, x_start * factor + offset_x, y_start * factor + offset_y, x_end * factor + offset_x, y_end * factor + offset_y, PH_BLACK, EDGE_WIDTH);
    return;
  }
  else
  {
    fprintf(stderr, "draw_edge : invalid acm_choice\n");
    return;
  }
}

void draw_edge_text(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y)
{
    // Convert the edge cost (double) to a string
    char cost_str[10];
    sprintf(cost_str, "%.2f", edge.cost);
    double size = factor * EDGE_TEXT_SIZE;
    double x_text;
    double y_text = (y_start + y_end) / 2 * factor + offset_y - factor * EDGE_TEXT_Y_OFFSET;
    if (edge.cost < 10)
      x_text = (x_start + x_end) / 2 * factor + offset_x - factor * EDGE_TEXT_X_OFFSET_1;
    else
      x_text = (x_start + x_end) / 2 * factor + offset_x - factor * EDGE_TEXT_X_OFFSET_2;
    // Draw the edge cost at the middle of the edge
    ph_gtk_draw_text(win, x_text, y_text, cost_str, size, PH_BLUE);
}

void draw_edge_prim_step(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y, int step)
{
  // Draw step number at the start of the edge with offset of a radius of the vertex
  char step_str[10];
  sprintf(step_str, "%d", step);
  double size = factor * EDGE_TEXT_SIZE;
  double angle = atan2(y_end - y_start, x_end - x_start);
  double radius_offset = factor * VERTEX_RADIUS;
  double x_text = x_start * factor + offset_x + radius_offset * cos(angle);
  double y_text = y_start * factor + offset_y + radius_offset * sin(angle);
  printf("angle = %f\n", angle);
  if (angle < M_PI/2 && angle > -M_PI/2)
  {
    // x_text -= factor * EDGE_TEXT_X_OFFSET_1;
    if (angle < M_PI/2 && angle > 0)
    {
      y_text += factor * EDGE_TEXT_Y_OFFSET;
    }
  }
  else // if (angle > M_PI/2 || angle < -M_PI/2) // Modify the x_text to avoid the text to be drawn under the vertex circle
  {
    x_text -= factor * EDGE_TEXT_X_OFFSET_1;
    if (angle > M_PI/2 && angle < M_PI)
    {
      y_text += factor * EDGE_TEXT_Y_OFFSET * 100;
    }
  }
  // double x_text = x_start * factor + offset_x + factor * VERTEX_RADIUS * cos(angle) /*- factor * EDGE_TEXT_X_OFFSET_1*/;
  // double y_text = y_start * factor + offset_y + factor * VERTEX_RADIUS * sin(angle) /*- factor * EDGE_TEXT_Y_OFFSET*/;
  ph_gtk_draw_text(win, x_text, y_text, step_str, size, PH_BLUE);

  // // Draw step number at the start of the edge with offset of a radius of the vertex
  // char step_str[10];
  // sprintf(step_str, "%d", step);
  // double size = factor * EDGE_TEXT_SIZE;
  // double x_text = x_start * factor + offset_x - factor * VERTEX_RADIUS * cos(atan2(y_end - y_start, x_end - x_start)) - factor * EDGE_TEXT_X_OFFSET_1;
  // double y_text = y_start * factor + offset_y - factor * VERTEX_RADIUS * sin(atan2(y_end - y_start, x_end - x_start)) - factor * EDGE_TEXT_Y_OFFSET;
  // ph_gtk_draw_text(win, x_text, y_text, step_str, size, PH_BLUE);


  // // Draw step number at the middle of the edge
  // char step_str[10];
  // sprintf(step_str, "%d", step);
  // double size = factor * EDGE_TEXT_SIZE;
  // double x_text = (x_start + x_end) / 2 * factor + offset_x - factor * EDGE_TEXT_X_OFFSET_1;
  // double y_text = (y_start + y_end) / 2 * factor + offset_y - factor * EDGE_TEXT_Y_OFFSET;
  // ph_gtk_draw_text(win, x_text, y_text, step_str, size, PH_BLUE);
}

void erase_window(GtkWindowPhelma *win)
{
  ph_gtk_draw_filledrect(win, 0, 0, DIMX, DIMY, PH_WHITE);
  ph_gtk_show_window(win);
}

void draw_graph_acm(GtkWindowPhelma *win, graph_t graph, double factor, list_edge_t acm_edges, double acm_cost, acm_choice_t ACM)
{
  double offset_x, offset_y;
  offset_xy(graph, &offset_x, &offset_y, factor);
  // Draw edges
  for (int i = 0; i < graph->numOf_vertices; i++)
  {
    // Draw edges for the current vertex
    list_edge_t p = graph->data[i]->edges;
    while (p != NULL)
    {
      // Get the vertex at the other end of the edge
      vertex_t other_vertex = graph->data[p->val.id_arrival];

      // Draw the edge
      draw_edge(win, p->val, graph->data[i]->x, graph->data[i]->y, other_vertex->x, other_vertex->y, factor, offset_x, offset_y, NONE);

      // Move to the next edge
      p = p->next;
    }
  }
  // Draw ACM edges
  list_edge_t p = acm_edges;
  int step = list_edge_length(acm_edges);
  while (p != NULL)
  {
    // Get the vertex at the other end of the edge
    vertex_t vertex_start = graph->data[p->val.id_departure];
    vertex_t vertex_end = graph->data[p->val.id_arrival];

    // Draw the edge
    draw_edge(win, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, factor, offset_x, offset_y, ACM);
    // draw_edge_text(win, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, factor, offset_x, offset_y);
    draw_edge_prim_step(win, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, factor, offset_x, offset_y, step);

    // Move to the next edge
    p = p->next;
    step--;
  }
  // Draw vertices
  for (int i = 0; i < graph->numOf_vertices; i++)
  {
    // Draw vertices
    draw_vertex(win, graph->data[i], factor, i, offset_x, offset_y);
  }

  // Convert the ACM cost (double) to a string
  char cost_str[10];
  sprintf(cost_str, "%.2f", acm_cost);
  double size = factor * EDGE_TEXT_SIZE;
  // Put the ACM choice in a string
  char acm_choice_str[10];
  if (ACM == PRIM)
  {
    sprintf(acm_choice_str, "PRIM");
  }
  else if (ACM == KRUSKAL)
  {
    sprintf(acm_choice_str, "KRUSKAL");
  }
  else
  {
    sprintf(acm_choice_str, "NONE");
  }
  // Concatenate the ACM choice and the cost
  char acm_cost_str[20];
  sprintf(acm_cost_str, "%s ACM cost = %s", acm_choice_str, cost_str);

  // Draw the ACM choice and cost at the bottom left of the window
  double x_text = factor * EDGE_TEXT_X_OFFSET_2;
  double y_text = DIMY - factor * EDGE_TEXT_Y_OFFSET;
  ph_gtk_draw_text(win, x_text, y_text, acm_cost_str, size, PH_BLUE);

  // Show the window
  ph_gtk_show_window(win);
}

void erase_vertex(GtkWindowPhelma *win, vertex_t vertex, double factor, double offset_x, double offset_y)
{
  double radius = factor * VERTEX_RADIUS + ERASE_TOLERANCE;
  ph_gtk_draw_disk(win, vertex->x * factor + offset_x, vertex->y * factor + offset_y, radius, PH_WHITE);
}

void erase_edge(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y)
{
  ph_gtk_draw_line_width(win, x_start * factor + offset_x, y_start * factor + offset_y, x_end * factor + offset_x, y_end * factor + offset_y, PH_WHITE, ERASE_TOLERANCE);
  // Convert the edge cost (double) to a string
  char cost_str[10];
  sprintf(cost_str, "%.2f", edge.cost);
  double x_text, width, height = factor * EDGE_TEXT_SIZE;
  double y_text = (y_start + y_end) / 2 * factor + offset_y - factor * EDGE_TEXT_Y_OFFSET + ERASE_TOLERANCE;
  if (edge.cost < 10)
  {
    x_text = (x_start + x_end) / 2 * factor + offset_x - factor * EDGE_TEXT_X_OFFSET_1;
    width = factor * EDGE_TEXT_SIZE + strlen(cost_str) * factor * EDGE_TEXT_SIZE / 3.25;
  }
  else
  {
    x_text = (x_start + x_end) / 2 * factor + offset_x - factor * EDGE_TEXT_X_OFFSET_2;
    width = factor * EDGE_TEXT_SIZE + strlen(cost_str) * factor * EDGE_TEXT_SIZE / 2.75;
  }
  // Draw a box at the middle of the edge
  ph_gtk_draw_filledrect(win, x_text, y_text, x_text + width, y_text - height, PH_WHITE);
  // ph_gtk_draw_text(win, x_text, y_text, cost_str, size, PH_WHITE);
}

void erase_graph(GtkWindowPhelma *win, graph_t graph, double factor)
{
  double offset_x, offset_y;
  offset_xy(graph, &offset_x, &offset_y, factor);
  // Erase vertices and edges
  for (int i = 0; i < graph->numOf_vertices; i++)
  {
    // Erase vertices
    erase_vertex(win, graph->data[i], factor, offset_x, offset_y);

    // Erase edges for the current vertex
    list_edge_t p = graph->data[i]->edges;
    while (p != NULL)
    {
      // Get the vertex at the other end of the edge
      vertex_t other_vertex = graph->data[p->val.id_arrival];

      // Erase the edge
      erase_edge(win, p->val, graph->data[i]->x, graph->data[i]->y, other_vertex->x, other_vertex->y, factor, offset_x, offset_y);

      // Move to the next edge
      p = p->next;
    }
  }
  // Show the window
  ph_gtk_show_window(win);
}



/*********************** JUNK FUNCTIONS (for reference) ***********************/

/*
// Draw an arrow
// PARAMS :
//    win : window
//    x1, y1 : coordinates of the start point
//    x2, y2 : coordinates of the end point
//    cl : color
void draw_arrow(GtkWindowPhelma *win, double x1, double y1, double x2, double y2, unsigned int cl) {
  cairo_t* cr;
  cr = cairo_create (win->surface);
  cairo_pattern_t * color= ph_argb_to_color(cl);
  cairo_set_source (cr, color);

  // Draw the line
  // cairo_move_to (cr, x1, y1);
  // cairo_rel_line_to (cr, x2 - x1, y2 - y1);
  // cairo_stroke (cr);

  // Draw the arrow
  double angle = atan2(y2 - y1, x2 - x1);
  double arrow_length = 10;
  double arrow_angle = 0.3;
  cairo_move_to (cr, x2, y2);
  cairo_rel_line_to (cr, -arrow_length * cos(angle + arrow_angle), -arrow_length * sin(angle + arrow_angle));
  cairo_move_to (cr, x2, y2);
  cairo_rel_line_to (cr, -arrow_length * cos(angle - arrow_angle), -arrow_length * sin(angle - arrow_angle));
  cairo_stroke (cr);

  cairo_pattern_destroy (color);
  cairo_destroy (cr);
  gtk_widget_queue_draw(win->window);
}

void max_xy(graph_t g, double *max_x, double *max_y, double factor)
{
  *max_x = 0;
  *max_y = 0;
  for (int i = 0; i < g->numOf_vertices; i++)
  {
    if (g->data[i]->x > *max_x)
    {
      *max_x = g->data[i]->x;
    }
    if (g->data[i]->y > *max_y)
    {
      *max_y = g->data[i]->y;
    }
  }
  *max_x = X_CENTER_OFFSET(*max_x * factor);
  *max_y = Y_CENTER_OFFSET(*max_y * factor);
}
*/


/*
static int head_color[] = {PH_RED, PH_GREEN, PH_BLUE, PH_MAGENTA, PH_CYAN, PH_YELLOW};
static int school_color[] = {PH_RED, PH_GREEN, PH_BLUE, PH_CYAN, PH_YELLOW &PH_RED, PH_MAGENTA};

static int XFILE_POS[] = {X_ARRIVEE_POS, X_PLATEAU_POS, X_VIANDE_POS, X_POISSON_POS, X_CAISSE1_POS, X_CAISSE2_POS, DIMX + XSIZE_CLIENT};
static int XFILE_INC[] = {X_ARRIVEE_INC, X_PLATEAU_INC, X_VIANDE_INC, X_POISSON_INC, X_CAISSE1_INC, X_CAISSE2_INC};
static int YFILE_POS[] = {Y_ARRIVEE_POS, Y_PLATEAU_POS, Y_VIANDE_POS, Y_POISSON_POS, Y_CAISSE1_POS, Y_CAISSE2_POS, Y_ARRIVEE_POS};
static int YFILE_INC[] = {Y_ARRIVEE_INC, Y_PLATEAU_INC, Y_VIANDE_INC, Y_POISSON_INC, Y_CAISSE1_INC, Y_CAISSE2_INC};
*/

/*
void draw_png(GtkWindowPhelma *win, char *icone, int offnl, int offnc, double alpha)
{
  cairo_surface_t *im = cairo_image_surface_create_from_png(icone);
  cairo_t *cr;
  cr = cairo_create(win->surface);
  // gdk_cairo_set_source_pixbuf(cr, pix, offnl, offnc);
  cairo_set_source_surface(cr, im, offnl, offnc);
  cairo_paint_with_alpha(cr, alpha);
  cairo_destroy(cr);
  cairo_surface_destroy(im);
  ph_gtk_show_window(win);
}

void client_erase(GtkWindowPhelma *win, client_t cl, int x, int y)
{
  ph_gtk_draw_disk(win, x, y - YSIZE_CLIENT - XSIZE_CLIENT, XSIZE_CLIENT + 1, PH_WHITE);
  ph_gtk_draw_filledrect(win, x - XSIZE_CLIENT, y - YSIZE_CLIENT, x + XSIZE_CLIENT, y, PH_WHITE);
}

void client_draw(GtkWindowPhelma *win, client_t cl, int x, int y)
{
  // Dessiner la tete
  ph_gtk_draw_disk(win, x, y - YSIZE_CLIENT - XSIZE_CLIENT, XSIZE_CLIENT, head_color[cl.id % 6]);
  // Dessiner le corps
  ph_gtk_draw_filledrect(win, x - XSIZE_CLIENT, y - YSIZE_CLIENT, x + XSIZE_CLIENT, y, school_color[cl.school]);
  // ph_gtk_show_window(win1);
}

void fifo_erase(GtkWindowPhelma *win, fifo_client_t file, int type)
{
  fifo_client_t p;
  int x = XFILE_POS[type];
  int y = YFILE_POS[type];
  if (!fifo_client_is_empty(file))
  {
    p = file;
    do
    {
      p = p->next;
      client_erase(win, p->val, x, y);
      x += (XFILE_INC[type] * XSIZE_CLIENT);
      y += YFILE_INC[type];
    } while (p != file);
  }
}

void fifo_draw(GtkWindowPhelma *win, fifo_client_t file, int type)
{
  fifo_client_t p;
  int x = XFILE_POS[type];
  int y = YFILE_POS[type];
  if (!fifo_client_is_empty(file))
  {
    p = file;
    do
    {
      p = p->next;
      client_draw(win, p->val, x, y);
      x += (XFILE_INC[type] * XSIZE_CLIENT);
      y += YFILE_INC[type];
    } while (p != file);
  }
}

typedef struct data_timer {
  GtkWindowPhelma* win; int from,to, i_timer,iarrivee; client_t cl;
} data_timer_t;


static gint TimerCallback (gpointer data_user) { double dy;
  data_timer_t* data=(data_timer_t*)data_user;

    // Animation toutes les
  if (data->i_timer < data->iarrivee-XFILE_POS[data->from]) {
    dy = (YFILE_POS[data->to] - YFILE_POS[data->from])/(double)(data->iarrivee - XFILE_POS[data->from]);
    client_erase(data->win, data->cl, XFILE_POS[data->from]+data->i_timer, YFILE_POS[data->from]+data->i_timer*dy);
    client_draw(data->win, data->cl, XFILE_POS[data->from]+data->i_timer+1, YFILE_POS[data->from]+(data->i_timer+1)*dy);
    data->i_timer++;
    return TRUE;
  }
  else return FALSE; /// Stop le timer
}

void client_move(GtkWindowPhelma* win, int from, int to, client_t cl, graph_t g) { int i,j;
  double dy;
  static data_timer_t data;
  fifo_client_t fromfile;
  int timer;

  data.win=win; data.cl=cl; data.from=from; data.to=to;
  data.i_timer=0;
  data.iarrivee=  XFILE_POS[to] ;
  switch(to) {
    case PLATEAU: data.iarrivee += (fifo_client_length(g->plateau)-1) * (XFILE_INC[PLATEAU]*XSIZE_CLIENT); break;
    case VIANDE: data.iarrivee += (fifo_client_length(g->plat[0])-1) * (XFILE_INC[VIANDE]*XSIZE_CLIENT); break;
    case POISSON: data.iarrivee += (fifo_client_length(g->plat[1])-1) * (XFILE_INC[POISSON]*XSIZE_CLIENT); break;
    case CAISSE1: data.iarrivee += (fifo_client_length(g->caisse[0])-1) * (XFILE_INC[CAISSE1]*XSIZE_CLIENT); break;
    case CAISSE2: data.iarrivee += (fifo_client_length(g->caisse[1])-1) * (XFILE_INC[CAISSE2]*XSIZE_CLIENT); break;
    case FIN: break;
  }
  switch(from) {
    case PLATEAU: fromfile=g->plateau; break;
    case VIANDE: fromfile=g->plat[0]; break;
    case POISSON: fromfile=g->plat[1]; break;
    case CAISSE1: fromfile=g->caisse[0]; break;
    case CAISSE2: fromfile=g->caisse[1]; break;
  }
  // On lance le timer
  timer = g_timeout_add (g->vitesse, TimerCallback, &data);
  // On attend la fin du deplacement entre les 2 files
  while (data.i_timer < data.iarrivee-XFILE_POS[data.from])
    gtk_main_iteration_do(TRUE);

   // On supprime le timer
  g_source_remove(timer);
  if (from !=ARRIVEE) {
    fifo_draw(win,fromfile,from);
    client_erase(win,cl,
      (fifo_client_length(fromfile))*(XFILE_INC[from]*XSIZE_CLIENT)+XFILE_POS[from],
      YFILE_POS[from]);
    ph_gtk_show_window(win);
  }
}
*/
