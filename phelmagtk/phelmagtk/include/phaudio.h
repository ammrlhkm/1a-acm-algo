#ifndef _PHAUDIO_H_
#define _PHAUDIO_H_

#include "phgtk.h"

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

// 0 si success
int ph_audio_init() ;
// 0 si success
int ph_audio_terminate() ;

/** \brief
* Envoi la fichier son .wav de nom \a filename sur la carte son pour écouter de fichier
* @return 0 si OK, 1 si erreur lecture fichier, 2 si erreur lors de l'envoi sur la carte son
*/
int ph_play_sound_wav_file(char* filename);



/** \brief
 * Charge en mémoire le signal sonore contenu dans le fichier nommé \a filename
 * Seules les 30 premières secondes du son seront chargées en mémoire.
 *
 * Les échantillons chargés sont rangés dans un tableau de char, alloué dynamiquement
 * et retourné par la fonction. Ce tableau doit être ultérieurement libéré avec free().
 * @param filename : nom du fichier son wav à charger
 * @param p_freq : *p_freq sera affecté de la fréquence d'échantillonnage du signal sonore, lue dans le fichier
 * @param p_nb_samples : *p_nb_samples sera affecté du nombre d'échantillons lus dans le fichier (*p_nb_samples <=> nombre d'elements du tableau retourné)
 * @return un tableau de char, de taille *p_nb_sample, contenant le signal sonore ou NULL si erreur
 */
char* ph_load_sound_wav_file_s8(char* filename, int * p_nb_samples, int* p_freq);

/** \brief
 * Joue le signal sonore \a son passé en paramètre.
 * Travaille avec des données en 8 bits SIGNEES.
 * @param son : tableau de unsigned char contenant le signal sonore à jouer
 * @param nb_samples : nombre d'échantillons (<=> taille du tableau)
 * @param frequence : fréquence d'échantillonnage du signal sonore
 */
int ph_play_sound_s8(char* son, int nb_samples, int frequence);

/** \brief
 * Dessine la forme d'onde (signal) à l'écran tout en jouant le signal sonore "son" passé en paramètre.
 * Travaille avec des données en 8 bits SIGNEES.
 * @param son : tableau de unsigned char contenant le signal sonore à jouer
 * @param nb_samples : nombre d'échantillons (<=> taille du tableau)
 * @param frequence : fréquence d'échantillonnage du signal sonore
 * @param f: la fenetre dasn laquelle on dessine le signal
 * @param coul : couleur pour dessiner le signal (format RGBA, sur 4*8 bits)
 */
int ph_play_draw_sound_s8(char* son, int nb_samples, int frequence, GtkWindowPhelma* f, unsigned int cl);

void ph_print_sound_s8(char* son, int nb_samples, int frequence);


/** \brief
 * Charge en mémoire le signal sonore contenu dans le fichier nommé \a filename
 * Seules les 30 premières secondes du son seront chargées en mémoire.
 *
 * Les échantillons chargés sont rangés dans un tableau de unsigned char, alloué dynamiquement
 * et retourné par la fonction. Doit être libéré avec free().
 * @param filename : nom du fichier son wav à charger
 * @param p_freq : *p_freq sera affecté de la fréquence d'échantillonnage du signal sonore, lue dans le fichier
 * @param p_nb_samples : *p_nb_samples sera affecté du nombre d'échantillons lus dans le fichier (*p_nb_samples <=> nombre d'elements du tableau retourné)
 * @return un tableau de char, de taille *p_nb_sample, contenant le signal sonore ou NULL si erreur
 */
 unsigned char* ph_load_sound_wav_file_u8(char* filename, int * p_nb_samples, int* p_freq);

/** \brief
 * Joue le signal sonore \a son passé en paramètre.
 * Travaille avec des données en 8 bits NON SIGNEES.
 * @param son : tableau de unsigned char contenant le signal sonore à jouer
 * @param nb_samples : nombre d'échantillons (<=> taille du tableau)
 * @param frequence : fréquence d'échantillonnage du signal sonore
 * @return 0 si OK
 */
int ph_play_sound_u8(unsigned char* son, int nb_samples, int frequence);

/** \brief
 * Dessine la forme d'onde (signal) à l'écran tout en jouant le signal sonore "son" passé en paramètre.
 * Travaille avec des données en 8 bits NON SIGNEES.
 * @param son : tableau de unsigned char contenant le signal sonore à jouer
 * @param nb_samples : nombre d'échantillons (<=> taille du tableau)
 * @param frequence : fréquence d'échantillonnage du signal sonore
 * @param f: la fenetre dasn laquelle on dessine le signal
 * @param coul : couleur pour dessiner le signal (format RGBA, sur 4*8 bits)
 */
int ph_play_draw_sound_u8(unsigned char* son, int nb_samples, int frequence, GtkWindowPhelma* f, unsigned int cl);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif
