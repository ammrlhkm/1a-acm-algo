#include <draw_graph_struct.h>
#include <math.h>
#include <prim.h>
#include <kruskal.h>
#include "list_edge.h"
#include <phgtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


static gboolean on_check_prim_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    if (gtk_toggle_button_get_active(togglebutton))
    {
        app->acm_choice = PRIM;
    }
    // ihm_draw(app);
    return FALSE;
}

static gboolean on_check_kruskal_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    if (gtk_toggle_button_get_active(togglebutton))
    {
        app->acm_choice = KRUSKAL;
    }
    // ihm_draw(app);
    return FALSE;
}

static gboolean on_check_acm_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_acm = gtk_toggle_button_get_active(togglebutton);
    if (!app->show_acm)
    {
        app->acm_choice = NONE;
    }
    else
    {
        if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->radio_prim)))
        {
            app->acm_choice = PRIM;
        }
        else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->radio_kruskal)))
        {
            app->acm_choice = KRUSKAL;
        }
    }
    gtk_widget_set_sensitive(app->radio_prim, app->show_acm);
    gtk_widget_set_sensitive(app->radio_kruskal, app->show_acm);
    // ihm_draw(app);
    return FALSE;
}

static gboolean on_check_vertex_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_vertex = gtk_toggle_button_get_active(togglebutton);
    // ihm_draw(app);
    return FALSE;
}

static gboolean on_check_edge_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_edge = gtk_toggle_button_get_active(togglebutton);
    // ihm_draw(app);
    return FALSE;
}

static gboolean on_check_acm_step_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_acm_step = gtk_toggle_button_get_active(togglebutton);
    // ihm_draw(app);
    return FALSE;
}

static gboolean on_check_edge_text_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_edge_text = gtk_toggle_button_get_active(togglebutton);
    // ihm_draw(app);
    return FALSE;
}

static gboolean on_button_zoom_in_clicked(GtkButton *button, GtkWindowGraph app);

static gboolean on_button_zoom_out_clicked(GtkButton *button, GtkWindowGraph app);

void update_label_graph_name(GtkWindowGraph app)
{
    gtk_label_set_text((GtkLabel *)app->label_graph_name, app->graph->name);
    // gtk_label_set_text((GtkLabel *)app->label_graph_name, "Graph name");
}

void update_label_info(GtkWindowGraph app)
{
    char str[100];
    sprintf(str, "Vertices: %d\nEdges: %d", app->graph->numOf_vertices, app->graph->numOf_egdes);
    gtk_label_set_text((GtkLabel *)app->label_info, str);
}

void update_label_acm_cost(GtkWindowGraph app)
{
    char str[100];
    if (app->acm_choice == PRIM)
    {
        sprintf(str, "ACM cost: %f", app->prim_cost);
    }
    else if (app->acm_choice == KRUSKAL)
    {
        sprintf(str, "ACM cost: %f", app->kruskal_cost);
    }
    else
    {
        sprintf(str, "ACM cost: 0");
    }
    gtk_label_set_text((GtkLabel *)app->label_acm_cost, str);
}

void update_label_acm_type(GtkWindowGraph app)
{
    char str[100];
    switch (app->acm_choice)
    {
    case NONE:
        sprintf(str, "ACM type: NONE");
        break;
    case PRIM:
        sprintf(str, "ACM type: Prim");
        break;
    case KRUSKAL:
        sprintf(str, "ACM type: Kruskal");
        break;
    default:
        sprintf(str, "ACM type: NONE");
        break;
    }
    gtk_label_set_text((GtkLabel *)app->label_acm_type, str);
}

void calculate_factor(GtkWindowGraph app)
{
    // double width = gtk_widget_get_allocated_width(app->window->d_area);
    // double height = gtk_widget_get_allocated_height(app->window->d_area);
    double width = DIMX;
    double height = DIMY;
    double max_x = -INT_MAX;
    double max_y = -INT_MAX;
    double min_x = INT_MAX;
    double min_y = INT_MAX;
    // fprintf(stderr, "width = %lf\theight = %lf\n", width, height);
    for (int i = 0; i < app->graph->numOf_vertices; i++)
    {
        if (app->graph->data[i].x > max_x)
        {
            max_x = app->graph->data[i].x;
        }
        if (app->graph->data[i].y > max_y)
        {
            max_y = app->graph->data[i].y;
        }
        if (app->graph->data[i].x < min_x)
        {
            min_x = app->graph->data[i].x;
        }
        if (app->graph->data[i].y < min_y)
        {
            min_y = app->graph->data[i].y;
        }
    }
    // app->factor = fmin((width - 15) / max_x, (height - 15) / max_y);
    // fprintf(stderr, "max_x = %lf\tmax_y = %lf\tfactor = %lf\n", max_x, max_y, app->factor);
    app->factor = fmin((width - 15) / (max_x - min_x), (height - 15) / (max_y - min_y));
    // fprintf(stderr, "delta_x = %lf\tdelta_y = %lf\tfactor = %lf\n", max_x - min_x, max_y - min_y, app->factor);
}

static gboolean on_button_update_clicked(GtkButton *button, GtkWindowGraph app);

void calculate_offset(GtkWindowGraph app)
{
    double min_x = INT_MAX;
    double min_y = INT_MAX;
    double max_x = -INT_MAX;
    double max_y = -INT_MAX;
    for (int i = 0; i < app->graph->numOf_vertices; i++)
    {
        if (app->graph->data[i].x < min_x)
        {
            min_x = app->graph->data[i].x;
        }
        if (app->graph->data[i].y < min_y)
        {
            min_y = app->graph->data[i].y;
        }
        if (app->graph->data[i].x > max_x)
        {
            max_x = app->graph->data[i].x;
        }
        if (app->graph->data[i].y > max_y)
        {
            max_y = app->graph->data[i].y;
        }
    }
    app->offset_x = X_CENTER_OFFSET((min_x + max_x) * app->factor);
    app->offset_y = Y_CENTER_OFFSET((min_y + max_y) * app->factor);
}

// GtkWindowGraph ihm_build(graph_t g, double factor)
GtkWindowGraph ihm_build(graph_t g)
{
    GtkWindowGraph app = calloc(1, sizeof(*app));
    if (app == NULL)
    {
        fprintf(stderr, "ihm_build : malloc failed\n");
        return NULL;
    }
    app->graph = g;

    app->prim_edges = primACM_binHeap(graph_get_idDepart_prim(app->graph), app->graph);
    // app->kruskal_edges = kruskalACM(app->graph);
    app->kruskal_edges = list_edge_new();
    app->prim_cost = list_edge_total_cost(app->prim_edges);
    app->kruskal_cost = list_edge_total_cost(app->kruskal_edges);
    // fprintf(stderr, "prim_cost = %lf\tkruskal_cost = %lf\n", app->prim_cost, app->kruskal_cost);

    if (0 != ph_gtk_init())
    {
        fprintf(stderr, "ihm_build : ph_gtk_init failed\n");
        return NULL;
    }
    app->window = ph_gtk_create_windows(DIMX, DIMY, PH_NO_RESIZE);
    if (app->window == NULL)
    {
        fprintf(stderr, "ihm_build : ph_gtk_create_window failed\n");
        return NULL;
    }
    app->factor = 100;
    calculate_factor(app);
    calculate_offset(app);
    app->erase_tolerance = ERASE_TOLERANCE;
    app->acm_choice = NONE;
    app->show_acm = false;
    app->show_vertex = true;
    app->show_edge = true;
    app->show_acm_step = false;
    app->show_edge_text = true;

    // Create an vertical box at the right of the window
    app->vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_grid_attach(GTK_GRID(app->window->grid), app->vbox, 1, 0, 1, 1);
    gtk_grid_set_column_spacing(GTK_GRID(app->window->grid), 10);
    gtk_widget_show(app->vbox);

    // Create a Title of the app and put in the app->vbox
    GtkWidget *label_title = gtk_label_new("Projet ACM");
    gtk_label_set_markup(GTK_LABEL(label_title), "<span font_desc='20'>Projet ACM</span>");
    gtk_box_pack_start(GTK_BOX(app->vbox), label_title, TRUE, TRUE, 5);
    gtk_widget_show(label_title);

    // Create a separator and put in the app->vbox
    GtkWidget *separator1 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(app->vbox), separator1, TRUE, FALSE, 0);
    gtk_widget_show(separator1);

    // Create a box to put the labels
    GtkWidget *label_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_pack_start(GTK_BOX(app->vbox), label_box, TRUE, TRUE, 5);
    gtk_widget_show(label_box);

    // // Create an open file button and put in the app->vbox
    // GtkWidget *button_open_file = gtk_button_new_with_label("Open file");
    // gtk_box_pack_start(GTK_BOX(label_box), button_open_file, TRUE, TRUE, 5);
    // gtk_widget_show(button_open_file);

    // // Connect the button to the app
    // g_signal_connect(button_open_file, "clicked", G_CALLBACK(on_button_open_file_clicked), app);

    // Create a label to display the name of the graph and put in the app->vbox
    // app->label_graph_name = gtk_label_new(g->name);
    app->label_graph_name = gtk_label_new("Graph name");
    gtk_label_set_markup(GTK_LABEL(app->label_graph_name), "<span font_desc='15'>Graph name</span>");
    gtk_box_pack_start(GTK_BOX(label_box), app->label_graph_name, TRUE, TRUE, 5);
    gtk_widget_show(app->label_graph_name);

    // Create a label to display the number of vertices and edges and put in the app->vbox
    app->label_info = gtk_label_new("Vertices: 0\nEdges: 0");
    gtk_box_pack_start(GTK_BOX(label_box), app->label_info, TRUE, TRUE, 5);
    gtk_widget_show(app->label_info);

    // Create a label to display the type of ACM (if acm checkbox is on) and put in the app->vbox
    app->label_acm_type = gtk_label_new("ACM type: NONE");
    gtk_box_pack_start(GTK_BOX(label_box), app->label_acm_type, TRUE, TRUE, 5);
    gtk_widget_show(app->label_acm_type);

    // Create a label to display the total cost of the ACM (if acm checkbox is on) and put in the app->vbox
    app->label_acm_cost = gtk_label_new("ACM cost: 0");
    gtk_box_pack_start(GTK_BOX(label_box), app->label_acm_cost, TRUE, TRUE, 5);
    gtk_widget_show(app->label_acm_cost);

    // Create a separator and put in the app->vbox
    GtkWidget *separator2 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(app->vbox), separator2, TRUE, FALSE, 0);
    gtk_widget_show(separator2);

    // Create a box to put the options and put in the app->vbox
    GtkWidget *option_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_pack_start(GTK_BOX(app->vbox), option_box, TRUE, TRUE, 5);
    gtk_widget_show(option_box);

    // Create a label and put in the app->vbox
    GtkWidget *label_option = gtk_label_new("Options :");
    gtk_label_set_markup(GTK_LABEL(label_option), "<span font_desc='13'>Options :</span>");
    gtk_box_pack_start(GTK_BOX(option_box), label_option, TRUE, TRUE, 5);
    gtk_widget_show(label_option);

    // Create 5 checkboxes and put in the app->vbox
    app->check_acm = gtk_check_button_new_with_label("ACM :");
    app->radio_prim = gtk_radio_button_new_with_label(NULL, "\tPrim");
    app->radio_kruskal = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(app->radio_prim), "\tKruskal");
    app->check_vertex = gtk_check_button_new_with_label("Vertex");
    app->check_edge = gtk_check_button_new_with_label("Edge");
    app->check_acm_step = gtk_check_button_new_with_label("ACM step");
    app->check_edge_text = gtk_check_button_new_with_label("Edge text");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(app->check_acm), app->show_acm);
    gtk_widget_set_sensitive(app->radio_prim, app->show_acm);
    gtk_widget_set_sensitive(app->radio_kruskal, app->show_acm);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(app->check_vertex), app->show_vertex);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(app->check_edge), app->show_edge);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(app->check_acm_step), app->show_acm_step);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(app->check_edge_text), app->show_edge_text);
    gtk_box_pack_start(GTK_BOX(option_box), app->check_acm, TRUE, TRUE, 2);
    gtk_box_pack_start(GTK_BOX(option_box), app->radio_prim, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(option_box), app->radio_kruskal, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(option_box), app->check_vertex, TRUE, TRUE, 2);
    gtk_box_pack_start(GTK_BOX(option_box), app->check_edge, TRUE, TRUE, 2);
    gtk_box_pack_start(GTK_BOX(option_box), app->check_acm_step, TRUE, TRUE, 2);
    gtk_box_pack_start(GTK_BOX(option_box), app->check_edge_text, TRUE, TRUE, 2);
    gtk_widget_show_all(option_box);

    // Connect the checkboxes to the app
    g_signal_connect(app->check_acm, "toggled", G_CALLBACK(on_check_acm_toggled), app);
    g_signal_connect(app->radio_prim, "toggled", G_CALLBACK(on_check_prim_toggled), app);
    g_signal_connect(app->radio_kruskal, "toggled", G_CALLBACK(on_check_kruskal_toggled), app);
    g_signal_connect(app->check_vertex, "toggled", G_CALLBACK(on_check_vertex_toggled), app);
    g_signal_connect(app->check_edge, "toggled", G_CALLBACK(on_check_edge_toggled), app);
    g_signal_connect(app->check_acm_step, "toggled", G_CALLBACK(on_check_acm_step_toggled), app);
    g_signal_connect(app->check_edge_text, "toggled", G_CALLBACK(on_check_edge_text_toggled), app);

    // Create a separator and put in the app->vbox
    GtkWidget *separator3 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(app->vbox), separator3, TRUE, FALSE, 0);
    gtk_widget_show(separator3);

    // Create a box to put the zoom in and zoom out buttons
    GtkWidget *zoom_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(app->vbox), zoom_box, TRUE, TRUE, 5);
    gtk_widget_show(zoom_box);

    // Create a zoom in and zoom out buttons and put in the app->vbox
    GtkWidget *button_zoom_in = gtk_button_new_with_label("Zoom in");
    GtkWidget *button_zoom_out = gtk_button_new_with_label("Zoom out");
    gtk_box_pack_start(GTK_BOX(zoom_box), button_zoom_in, TRUE, TRUE, 5);
    gtk_box_pack_start(GTK_BOX(zoom_box), button_zoom_out, TRUE, TRUE, 5);
    gtk_widget_show_all(zoom_box);

    // Connect the buttons to the app
    g_signal_connect(button_zoom_in, "clicked", G_CALLBACK(on_button_zoom_in_clicked), app);
    g_signal_connect(button_zoom_out, "clicked", G_CALLBACK(on_button_zoom_out_clicked), app);

    // Create a update button and put in the app->vbox
    GtkWidget *button_update = gtk_button_new_with_label("Update");
    gtk_box_pack_start(GTK_BOX(app->vbox), button_update, TRUE, TRUE, 5);
    gtk_widget_show(button_update);

    // Connect the button to the app
    g_signal_connect(button_update, "clicked", G_CALLBACK(on_button_update_clicked), app);

    // gtk_button_clicked(GTK_BUTTON(button_open_file));

    ihm_draw(app);
    return app;
}

GtkWindowGraph ihm_destroy(GtkWindowGraph app)
{
    if (app == NULL)
    {
        fprintf(stderr, "ihm_destroy : win is NULL\n");
        return NULL;
    }
    if (app->window != NULL)
    {
        ph_gtk_destroy_windows(app->window); // Destroy the window and all of its children
    }
/*
    if(app->vbox != NULL)
    {
        gtk_widget_destroy(app->vbox);
    }
    if (app->label_graph_name != NULL)
    {
        gtk_widget_destroy(app->label_graph_name);
    }
    if (app->label_info != NULL)
    {
        gtk_widget_destroy(app->label_info);
    }
    if (app->label_acm_type != NULL)
    {
        gtk_widget_destroy(app->label_acm_type);
    }
    if (app->label_acm_cost != NULL)
    {
        gtk_widget_destroy(app->label_acm_cost);
    }
    if (app->check_acm != NULL)
    {
        gtk_widget_destroy(app->check_acm);
    }
    if (app->radio_prim != NULL)
    {
        gtk_widget_destroy(app->radio_prim);
    }
    if (app->radio_kruskal != NULL)
    {
        gtk_widget_destroy(app->radio_kruskal);
    }
    if (app->check_vertex != NULL)
    {
        gtk_widget_destroy(app->check_vertex);
    }
    if (app->check_edge != NULL)
    {
        gtk_widget_destroy(app->check_edge);
    }
    if (app->check_acm_step != NULL)
    {
        gtk_widget_destroy(app->check_acm_step);
    }
    if (app->check_edge_text != NULL)
    {
        gtk_widget_destroy(app->check_edge_text);
    }
*/
    if (app->prim_edges != NULL)
    {
        list_edge_delete(app->prim_edges);
    }
    if (app->kruskal_edges != NULL)
    {
        list_edge_delete(app->kruskal_edges);
    }
    free(app);
    return NULL;
}

void ihm_draw_vertex(GtkWindowPhelma *win, vertex_t *vertex, double factor, int id, double offset_x, double offset_y)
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

void ihm_draw_edge(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y, acm_choice_t acm_choice)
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

void ihm_draw_edge_text(GtkWindowPhelma *win, edge_t edge, double x_start, double y_start, double x_end, double y_end, double factor, double offset_x, double offset_y)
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

void ihm_draw(GtkWindowGraph app)
{
    /*
    // Print the ihm structure
    fprintf(stderr, "\n## ihm_draw\n");
    fprintf(stderr, "app->factor = %f\n", app->factor);
    fprintf(stderr, "app->erase_tolerance = %d\n", app->erase_tolerance);
    fprintf(stderr, "app->acm_choice = %d\n", app->acm_choice);
    fprintf(stderr, "app->acm_cost = %f\n", app->acm_cost);
    fprintf(stderr, "app->show_acm = %d\n", app->show_acm);
    fprintf(stderr, "app->show_vertex = %d\n", app->show_vertex);
    fprintf(stderr, "app->show_edge = %d\n", app->show_edge);
    fprintf(stderr, "app->show_acm_step = %d\n", app->show_acm_step);
    fprintf(stderr, "app->show_edge_text = %d\n", app->show_edge_text);

    // Print the graph structure
    fprintf(stderr, "app->graph->name = %s\n", app->graph->name);
    fprintf(stderr, "app->graph->numOf_vertices = %d\n", app->graph->numOf_vertices);
    fprintf(stderr, "app->graph->numOf_egdes = %d\n", app->graph->numOf_egdes);
    */

    // Draw the edges
    if (app->show_edge)
    {
        for (int i = 0; i < app->graph->numOf_vertices; i++)
        {
            list_edge_t p = app->graph->data[i].edges;
            while (p != NULL)
            {
                vertex_t *vertex_start = &app->graph->data[i];
                vertex_t *vertex_end = &app->graph->data[p->val.id_arrival];
                ihm_draw_edge(app->window, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, app->factor, app->offset_x, app->offset_y, NONE);
                if (app->show_edge_text)
                {
                    ihm_draw_edge_text(app->window, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, app->factor, app->offset_x, app->offset_y);
                }
                p = p->next;
            }
        }
    }

    // Draw the ACM
    if (app->show_acm)
    {
        if (app->acm_choice == PRIM)
        {
            list_edge_t p = app->prim_edges;
            while (p != NULL)
            {
                vertex_t *vertex_start = &app->graph->data[p->val.id_departure];
                vertex_t *vertex_end = &app->graph->data[p->val.id_arrival];
                ihm_draw_edge(app->window, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, app->factor, app->offset_x, app->offset_y, app->acm_choice);
                if (app->show_edge_text)
                {
                    ihm_draw_edge_text(app->window, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, app->factor, app->offset_x, app->offset_y);
                }
                p = p->next;
            }
            list_edge_delete(p);
        }
        else if (app->acm_choice == KRUSKAL)
        {
            list_edge_t p = app->kruskal_edges;
            while (p != NULL)
            {
                vertex_t *vertex_start = &app->graph->data[p->val.id_departure];
                vertex_t *vertex_end = &app->graph->data[p->val.id_arrival];
                ihm_draw_edge(app->window, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, app->factor, app->offset_x, app->offset_y, app->acm_choice);
                if (app->show_edge_text)
                {
                    ihm_draw_edge_text(app->window, p->val, vertex_start->x, vertex_start->y, vertex_end->x, vertex_end->y, app->factor, app->offset_x, app->offset_y);
                }
                p = p->next;
            }
            list_edge_delete(p);
        }
    }

    // Draw the vertices
    if (app->show_vertex)
    {
        for (int i = 0; i < app->graph->numOf_vertices; i++)
        {
            ihm_draw_vertex(app->window, &app->graph->data[i], app->factor, i, app->offset_x, app->offset_y);
        }
    }

    update_label_graph_name(app);
    update_label_info(app);
    update_label_acm_cost(app);
    update_label_acm_type(app);

    // Show the window
    ph_gtk_show_window(app->window);
}

void ihm_erase(GtkWindowGraph app)
{
    ph_gtk_clear_window(app->window);
}

static gboolean on_button_update_clicked(GtkButton *button, GtkWindowGraph app)
{
    ihm_erase(app);
    update_label_graph_name(app);
    update_label_info(app);
    update_label_acm_cost(app);
    update_label_acm_type(app);
    ihm_draw(app);
    return FALSE;
}

static gboolean on_button_zoom_in_clicked(GtkButton *button, GtkWindowGraph app)
{
    ihm_erase(app);
    app->factor *= 1.1;
    calculate_offset(app);
    ihm_draw(app);
    return FALSE;
}

static gboolean on_button_zoom_out_clicked(GtkButton *button, GtkWindowGraph app)
{
    ihm_erase(app);
    app->factor /= 1.1;
    calculate_offset(app);
    ihm_draw(app);
    return FALSE;
}

/*
void open_file(char *filename, GtkWindowGraph app)
{
    // fprintf(stderr, "open_file : %s\n", filename);
    graph_t g = read_graph_file("graphes/graphe0.txt");
    if (g == NULL)
    {
        fprintf(stderr, "open_file : read_graph failed\n");
        return;
    }
    graph_print(g);
    graph_delete(app->graph);
    app->graph = g;
    calculate_factor(app);

    update_label_graph_name(app);
    update_label_info(app);
    update_label_acm_cost(app);
    update_label_acm_type(app);
    ihm_draw(app);
}

static gboolean on_button_open_file_clicked(GtkButton *button, GtkWindowGraph app)
{
    GtkWidget *dialog;
    GtkFileChooserAction action = GTK_FILE_CHOOSER_ACTION_OPEN;
    gint res;

    dialog = gtk_file_chooser_dialog_new("Open File",
                                         GTK_WINDOW(app->window->window),
                                         action,
                                         "Cancel",
                                         GTK_RESPONSE_CANCEL,
                                         "Open",
                                         GTK_RESPONSE_ACCEPT,
                                         NULL);

    res = gtk_dialog_run(GTK_DIALOG(dialog));
    if (res == GTK_RESPONSE_ACCEPT)
    {
        char *filename;
        GtkFileChooser *chooser = GTK_FILE_CHOOSER(dialog);
        filename = gtk_file_chooser_get_filename(chooser);
        open_file(filename, app);
        g_free(filename);
    }

    gtk_widget_destroy(dialog);

    // ihm_draw(app);
    return FALSE;
}
*/
