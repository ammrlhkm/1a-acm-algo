#include "draw_graph_struct.h"
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static gboolean on_check_prim_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    if (gtk_toggle_button_get_active(togglebutton))
    {
        app->acm_choice = PRIM;
        app->show_acm = true;
    }
    else
    {
        app->show_acm = false;
    }
    ihm_draw(app);
    return FALSE;
}

static gboolean on_check_kruskal_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    if (gtk_toggle_button_get_active(togglebutton))
    {
        app->acm_choice = KRUSKAL;
        app->show_acm = true;
    }
    else
    {
        app->show_acm = false;
    }
    // ihm_draw(app);
    return FALSE;
}

static gboolean on_check_acm_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_acm = gtk_toggle_button_get_active(togglebutton);
    ihm_draw(app);
    return FALSE;
}

static gboolean on_check_vertex_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_vertex = gtk_toggle_button_get_active(togglebutton);
    ihm_draw(app);
    return FALSE;
}

static gboolean on_check_edge_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_edge = gtk_toggle_button_get_active(togglebutton);
    ihm_draw(app);
    return FALSE;
}

static gboolean on_check_acm_step_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_acm_step = gtk_toggle_button_get_active(togglebutton);
    ihm_draw(app);
    return FALSE;
}

static gboolean on_check_edge_text_toggled(GtkToggleButton *togglebutton, GtkWindowGraph app)
{
    app->show_edge_text = gtk_toggle_button_get_active(togglebutton);
    ihm_draw(app);
    return FALSE;
}

static gboolean on_button_zoom_in_clicked(GtkButton *button, GtkWindowGraph app)
{
    app->factor *= 1.1;
    ihm_draw(app);
    return FALSE;
}

static gboolean on_button_zoom_out_clicked(GtkButton *button, GtkWindowGraph app)
{
    app->factor /= 1.1;
    ihm_draw(app);
    return FALSE;
}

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
    sprintf(str, "ACM cost: %f", app->acm_cost);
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

GtkWindowGraph ihm_build(graph_t g, double factor)
{
    GtkWindowGraph app = calloc(1, sizeof(*app));
    if (app == NULL)
    {
        fprintf(stderr, "ihm_build : malloc failed\n");
        return NULL;
    }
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
    app->graph = g;
    app->factor = factor;
    app->erase_tolerance = ERASE_TOLERANCE;
    app->acm_choice = NONE;
    app->acm_cost = 0;
    app->show_acm = false;
    app->show_vertex = true;
    app->show_edge = true;
    app->show_acm_step = false;
    app->show_edge_text = true;

    // Create an vertical box at the right of the window
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_grid_attach(GTK_GRID(app->window->grid), vbox, 1, 0, 1, 1);
    gtk_grid_set_column_spacing(GTK_GRID(app->window->grid), 10);
    gtk_widget_show(vbox);

    // Create a Title of the app and put in the vbox
    GtkWidget *label_title = gtk_label_new("Projet ACM");
    gtk_label_set_markup(GTK_LABEL(label_title), "<span font_desc='20'>Projet ACM</span>");
    gtk_box_pack_start(GTK_BOX(vbox), label_title, TRUE, TRUE, 5);
    gtk_widget_show(label_title);

    // Create a separator and put in the vbox
    GtkWidget *separator1 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(vbox), separator1, TRUE, FALSE, 0);
    gtk_widget_show(separator1);

    // Create a box to put the labels
    GtkWidget *label_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_pack_start(GTK_BOX(vbox), label_box, TRUE, TRUE, 5);
    gtk_widget_show(label_box);

    // Create a label to display the name of the graph and put in the vbox
    app->label_graph_name = gtk_label_new(g->name);
    // app->label_graph_name = gtk_label_new("Graph name");
    gtk_label_set_markup(GTK_LABEL(app->label_graph_name), "<span font_desc='15'>Graph name</span>");
    gtk_box_pack_start(GTK_BOX(label_box), app->label_graph_name, TRUE, TRUE, 5);
    gtk_widget_show(app->label_graph_name);

    // Create a label to display the number of vertices and edges and put in the vbox
    app->label_info = gtk_label_new("Vertices: 0\nEdges: 0");
    gtk_box_pack_start(GTK_BOX(label_box), app->label_info, TRUE, TRUE, 5);
    gtk_widget_show(app->label_info);

    // Create a label to display the type of ACM (if acm checkbox is on) and put in the vbox
    app->label_acm_type = gtk_label_new("ACM type: NONE");
    gtk_box_pack_start(GTK_BOX(label_box), app->label_acm_type, TRUE, TRUE, 5);
    gtk_widget_show(app->label_acm_type);

    // Create a label to display the total cost of the ACM (if acm checkbox is on) and put in the vbox
    app->label_acm_cost = gtk_label_new("ACM cost: 0");
    gtk_box_pack_start(GTK_BOX(label_box), app->label_acm_cost, TRUE, TRUE, 5);
    gtk_widget_show(app->label_acm_cost);

    // Create a separator and put in the vbox
    GtkWidget *separator2 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(vbox), separator2, TRUE, FALSE, 0);
    gtk_widget_show(separator2);

    // Create a box to put the options and put in the vbox
    GtkWidget *option_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_pack_start(GTK_BOX(vbox), option_box, TRUE, TRUE, 5);
    gtk_widget_show(option_box);

    // Create a label and put in the vbox
    GtkWidget *label_option = gtk_label_new("Options :");
    gtk_label_set_markup(GTK_LABEL(label_option), "<span font_desc='15'>Options :</span>");
    gtk_box_pack_start(GTK_BOX(option_box), label_option, TRUE, TRUE, 5);
    gtk_widget_show(label_option);

    // Create 5 checkboxes and put in the vbox
    GtkWidget *check_acm = gtk_check_button_new_with_label("ACM :");
    GtkWidget *radio_prim = gtk_radio_button_new_with_label(NULL, "\tPrim");
    GtkWidget *radio_kruskal = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(radio_prim), "\tKruskal");
    GtkWidget *check_vertex = gtk_check_button_new_with_label("Vertex");
    GtkWidget *check_edge = gtk_check_button_new_with_label("Edge");
    GtkWidget *check_acm_step = gtk_check_button_new_with_label("ACM step");
    GtkWidget *check_edge_text = gtk_check_button_new_with_label("Edge text");
    // gtk_check_button_set_active(GTK_CHECK_BUTTON(check_acm), app->show_acm);
    // gtk_check_button_set_active(GTK_CHECK_BUTTON(check_vertex), app->show_vertex);
    // gtk_check_button_set_active(GTK_CHECK_BUTTON(check_edge), app->show_edge);
    // gtk_check_button_set_active(GTK_CHECK_BUTTON(check_acm_step), app->show_acm_step);
    // gtk_check_button_set_active(GTK_CHECK_BUTTON(check_edge_text), app->show_edge_text);
    gtk_box_pack_start(GTK_BOX(option_box), check_acm, TRUE, TRUE, 2);
    gtk_box_pack_start(GTK_BOX(option_box), radio_prim, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(option_box), radio_kruskal, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(option_box), check_vertex, TRUE, TRUE, 2);
    gtk_box_pack_start(GTK_BOX(option_box), check_edge, TRUE, TRUE, 2);
    gtk_box_pack_start(GTK_BOX(option_box), check_acm_step, TRUE, TRUE, 2);
    gtk_box_pack_start(GTK_BOX(option_box), check_edge_text, TRUE, TRUE, 2);
    gtk_widget_show_all(option_box);

    // Connect the checkboxes to the app
    g_signal_connect(check_acm, "toggled", G_CALLBACK(on_check_acm_toggled), app);
    g_signal_connect(radio_prim, "toggled", G_CALLBACK(on_check_prim_toggled), app);
    g_signal_connect(radio_kruskal, "toggled", G_CALLBACK(on_check_kruskal_toggled), app);
    g_signal_connect(check_vertex, "toggled", G_CALLBACK(on_check_vertex_toggled), app);
    g_signal_connect(check_edge, "toggled", G_CALLBACK(on_check_edge_toggled), app);
    g_signal_connect(check_acm_step, "toggled", G_CALLBACK(on_check_acm_step_toggled), app);
    g_signal_connect(check_edge_text, "toggled", G_CALLBACK(on_check_edge_text_toggled), app);

    // Create a separator and put in the vbox
    GtkWidget *separator3 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(vbox), separator3, TRUE, FALSE, 0);
    gtk_widget_show(separator3);

    // Create a box to put the zoom in and zoom out buttons
    GtkWidget *zoom_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(vbox), zoom_box, TRUE, TRUE, 5);
    gtk_widget_show(zoom_box);

    // Create a zoom in and zoom out buttons and put in the vbox
    GtkWidget *button_zoom_in = gtk_button_new_with_label("Zoom in");
    GtkWidget *button_zoom_out = gtk_button_new_with_label("Zoom out");
    gtk_box_pack_start(GTK_BOX(zoom_box), button_zoom_in, TRUE, TRUE, 5);
    gtk_box_pack_start(GTK_BOX(zoom_box), button_zoom_out, TRUE, TRUE, 5);
    gtk_widget_show_all(zoom_box);

    // Connect the buttons to the app
    g_signal_connect(button_zoom_in, "clicked", G_CALLBACK(on_button_zoom_in_clicked), app);
    g_signal_connect(button_zoom_out, "clicked", G_CALLBACK(on_button_zoom_out_clicked), app);

    update_label_graph_name(app);
    update_label_info(app);
    update_label_acm_cost(app);
    update_label_acm_type(app);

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
        ph_gtk_destroy_windows(app->window);
    }
    if (app->label_info != NULL)
    {
        gtk_widget_destroy(app->label_info);
    }
    if (app->label_acm_cost != NULL)
    {
        gtk_widget_destroy(app->label_acm_cost);
    }
    if (app->label_acm_type != NULL)
    {
        gtk_widget_destroy(app->label_acm_type);
    }
    free(app);
    return NULL;
}

void ihm_draw(GtkWindowGraph app)
{
    printf("ihm_draw\n");
}
