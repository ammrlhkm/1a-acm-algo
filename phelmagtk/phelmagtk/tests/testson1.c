#include <stdlib.h>
#include <stdio.h>

#include <phgtk.h>
#include <phaudio.h>


int main(int argc, char * argv[]) {
    /* Les tableaux contenant les donnees */
    char* son=NULL;
    int nb_samples, fs;

    if(argc != 2) {
      printf("Usage : %s <audio_file_name>\n", argv[0]);
      return EXIT_FAILURE;
    }

    char * audiofilename = argv[1];


    /* Initialisation du systeme graphique */
    // if ( (tgtk=ph_gtk_init())==(pthread_t)0) {
    //   fprintf(stderr, "%s\n", "Initialisation graphique impossible");
    //   exit(EXIT_FAILURE);
    // }
    if ( ph_audio_init() != 0 ) {
      fprintf(stderr, "%s\n", "Initialisation son impossible");
      exit(EXIT_FAILURE);
    }

    puts("Ecouter le son initial: tapez une touche");
    getchar();
    /* Jouer le son contenu dans le fichier*/
    if( 0 != ph_play_sound_wav_file(audiofilename)) {
      fprintf(stderr, "Erreur lecture %s\n", audiofilename);
      exit(EXIT_FAILURE);
    }

    /* Charger un fichier son dans un tableau */
    if ( (son = ph_load_sound_wav_file_s8(audiofilename, &nb_samples, &fs))==NULL) {
      fprintf(stderr, "Erreur chargement %s\n", audiofilename);
      exit(EXIT_FAILURE);
    }

    // ph_print_sound_s8(son, nb_samples, fs);

    /* ecouter*/
    printf("le fichier %s a %d echantillons et une frequence d'echantillonage de %d\n", audiofilename, nb_samples, fs);
    puts("Ecouter le son recupere: tapez une touche");
    getchar();

    int ret = ph_play_sound_s8(son, nb_samples, fs);
    if(ret != 0 ) {
      fprintf(stderr, "lecture son impossible : %d\n", ret);
    }

    free(son);

    ph_audio_terminate();

    return EXIT_SUCCESS;
}
