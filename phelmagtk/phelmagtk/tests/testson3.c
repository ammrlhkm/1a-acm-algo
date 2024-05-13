#include <stdlib.h>
#include <stdio.h>

#include <phgtk.h>
#include <phaudio.h>


char * gen_sine(int nb_samples, char max, int fsin, int fs) {
  char * son = calloc(nb_samples, sizeof(*son));
  int i;
  for(i = 0 ; i < nb_samples ; i ++) {
      son[i] = max * sin(2*M_PI*fsin*((double)i)/fs);
  }
  return son;
}

char * gen_dirac(int nb_samples, char max, int f_dirac, int fs) {
  int delta_samples = fs / f_dirac;
  char * son = calloc(nb_samples, sizeof(*son));
  int i;
  for(i = 0 ; i < nb_samples ; i ++) {
      son[i] = 0;
      if(i%delta_samples ==0){
        son[i] = max;
      }
  }
  return son;
}


// genere son sin court chaque seconde
char * gen_test_latence(int nb_samples, int fs) {
  char * son = calloc(nb_samples, sizeof(*son));

  int i; // nb sec
  for(i = 0 ; i < nb_samples / fs ; i ++) {
    char * sontmp = NULL;
    int nb_sample_burst = 0.1*fs;
    if(i%4 == 0) {
      sontmp = gen_sine(nb_sample_burst, 127, 400, fs);
    } else {
      sontmp = gen_sine(nb_sample_burst, 100, 200, fs);
    }
    memcpy(son + i*fs, sontmp, nb_sample_burst * sizeof(*son));
    free(sontmp);
  }
  return son;
}



int main(int argc, char * argv[]) {
    /* Les tableaux contenant les donnees */
    char* son=NULL;

    int nb_samples, fs;

    int  dimx, dimy ;
    dimx=1200; dimy=400;

    /* Initialisation du systeme graphique */
    if ( 0 != ph_gtk_init()) {
      fprintf(stderr, "%s\n", "Initialisation graphique impossible");
      exit(EXIT_FAILURE);
    }

    if ( ph_audio_init() != 0 ) {
      fprintf(stderr, "%s\n", "Initialisation son impossible");
      exit(EXIT_FAILURE);
    }


    /* Creation d'une  fenetre */
    GtkWindowPhelma* win1=ph_gtk_create_windows(dimx,dimy,PH_NO_RESIZE);

    fs = 44100;
    nb_samples = fs*8;
    son = gen_test_latence(nb_samples, fs);
    printf("dessine et joue son test latence pour %d secondes\n", nb_samples/fs);
    ph_play_draw_sound_s8(son, nb_samples, fs, win1, PH_GREEN);
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();
    free(son);

    ph_gtk_clear_window(win1);
    nb_samples = 44100;
    son = calloc(44100, sizeof(*son));
    printf("dessine signal plat %d ech\n", nb_samples);
    ph_gtk_draw_tab_s8_scale_y(win1,  son, nb_samples, -128, 127, RGBtoUINT(100,0,0,255));
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();
    free(son);

    ph_gtk_clear_window(win1);
    nb_samples = 70;
    son = calloc(nb_samples, sizeof(*son));
    printf("dessine signal plat %d ech\n", nb_samples);
    ph_gtk_draw_tab_s8_scale_y(win1,  son, nb_samples, -128, 127, RGBtoUINT(100,255,0,255));
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();
    free(son);

    ph_gtk_clear_window(win1);
    nb_samples = 70;
    son = gen_sine(nb_samples, 100, 100, fs);
    printf("dessine sinus %d ech\n", nb_samples);
    ph_gtk_draw_tab_s8(win1,  son, nb_samples, RGBtoUINT(100,0,0,0));
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();
    free(son);

    ph_gtk_clear_window(win1);
    nb_samples = 800;
    son = gen_sine(nb_samples, 100, 100, fs);
    printf("dessine sinus %d ech\n", nb_samples);
    ph_gtk_draw_tab_s8(win1,  son, nb_samples, RGBtoUINT(100,255,0,0));
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();
    free(son);

    ph_gtk_clear_window(win1);
    nb_samples = 200;
    son = gen_dirac(nb_samples, 100, 1000, fs);
    printf("dessine dirac 200 ech a 1000 Hz\n");
    ph_gtk_draw_tab_s8(win1,  son, nb_samples, RGBtoUINT(100,0,255,255));
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();
    free(son);

    ph_gtk_clear_window(win1);
    nb_samples = 44100;
    son = gen_sine(nb_samples, 100, 442, fs);
    printf("joue sinus 1s avec affichage\n");
    ph_play_draw_sound_s8(son, nb_samples, fs, win1, PH_GREEN);
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();
    free(son);

    ph_gtk_clear_window(win1);
    nb_samples = 44100;
    son = gen_dirac(nb_samples, 110, 10, fs);
    printf("joue dirac 1s avec affichage\n");
    ph_play_draw_sound_s8(son, nb_samples, fs, win1, PH_BLUE);
    printf("Appuyer sur ESC ou N dans la fenetre graphique pour continuer\n");
    ph_gtk_display_until_escape_or_n_pressed();
    free(son);

    /* Et on quitte */
    if (win1->window) gtk_widget_destroy(win1->window);
    free(win1);

    ph_gtk_quit();
    ph_audio_terminate();

    return EXIT_SUCCESS;
}
