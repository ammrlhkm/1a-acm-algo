#include <stdlib.h>
#include <stdio.h>

#include <phgtk.h>
#include <phaudio.h>

int main(int argc, char * argv[]) {
    /* Les tableaux contenant les donnees */
    char* son=NULL;

    if(argc != 2) {
      printf("Usage : %s <audio_file_name>\n", argv[0]);
      return EXIT_FAILURE;
    }

    char * audiofilename = argv[1];


    int nb_samples, fs;

    int  dimx, dimy ;
    dimx=1024; dimy=500;

    /* Initialisation du systeme graphique */
    if ( 0 != ph_gtk_init()) {
      fprintf(stderr, "%s\n", "Initialisation graphique impossible");
      exit(EXIT_FAILURE);
    }

    if ( ph_audio_init() != 0 ) {
      fprintf(stderr, "%s\n", "Initialisation son impossible");
      exit(EXIT_FAILURE);
    }

    /* Charger un fichier son dans un tableau */
    if ( (son = ph_load_sound_wav_file_s8(audiofilename, &nb_samples, &fs))==NULL) {
      fprintf(stderr, "Erreur ouverture %s\n", audiofilename);
      exit(EXIT_FAILURE);
    }

    /* afficher ses caracteristiques et l'ecouter*/
    printf("le fichier %s a %d echantillons et une frequence d'echantillonage de %d\n", audiofilename, nb_samples, fs);


    /* Creation d'une  fenetre */
    GtkWindowPhelma* win1=ph_gtk_create_windows(dimx,dimy,PH_NO_RESIZE);

    puts("Visualiser le son recupere");
    ph_gtk_draw_tab_s8_scale_y_part_x(win1,  son, nb_samples, -128, 127, 0, nb_samples-1, PH_BLUE);

    puts("Ecouter le son recupere avec affichage graphique");
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();

    // ecouter son visualiser signal
    int ret = ph_play_draw_sound_s8(son, nb_samples, fs, win1, PH_RED);
    if(ret != 0 ) {
      fprintf(stderr, "lecture son impossible : %d\n", ret);
    }

    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();

    free(son);

    /* Et on quitte */
    ph_gtk_quit();
    if (win1->window) gtk_widget_destroy(win1->window);
    free(win1);

    ph_audio_terminate();

    return EXIT_SUCCESS;
}
