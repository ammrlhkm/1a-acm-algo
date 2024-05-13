#include <stdarg.h>
#include <unistd.h>
#include <stdlib.h>

#include <sndfile.h>
#include <portaudio.h>
#include <limits.h>

//#include "phgtk.h"
// Audio
#include "phaudio.h"

// 0 si success
int ph_audio_init()  {
  PaError err = Pa_Initialize();
  if( err != paNoError ) {
    fprintf(stderr, "cannot initialise audio : %s\n", Pa_GetErrorText(err));
    return 1;
  }
  return 0;
}
// 0 si success
int ph_audio_terminate() {
  return Pa_Terminate();
}

int ph_play_sound_wav_file(char* filename){
  int nb_samples;
  int freq;
  char* son =  ph_load_sound_wav_file_s8(filename, &nb_samples, &freq);
  if(NULL == son) {
    return 1;
  }
  int ret = ph_play_sound_s8(son, nb_samples, freq);
  free(son);

  if(0 != ret) {
    return 2;
  }
  return 0;
}

#define PH_GTK_MAX_AUDIO_DURATION_SEC 30

char* ph_load_sound_wav_file_s8(char* filename, int * p_nb_samples, int* p_freq){
  SNDFILE		*infile = NULL ;
  SF_INFO		sfinfo ;
  int 	ret = 1 ;

  memset (&sfinfo, 0, sizeof (sfinfo)) ;

  if ((infile = sf_open (filename, SFM_READ, &sfinfo)) == NULL){
    fprintf (stderr, "ph_load_sound_wav_file_s8 : %s - %s \n", sf_strerror (NULL ), filename) ;
    return NULL;
  }

  int nb_frames_to_read = sfinfo.frames;
  if(  sfinfo.frames / sfinfo.samplerate > PH_GTK_MAX_AUDIO_DURATION_SEC) {
    nb_frames_to_read = sfinfo.samplerate * PH_GTK_MAX_AUDIO_DURATION_SEC;
  }

  short *short_buf = (short*)calloc (nb_frames_to_read * sfinfo.channels, sizeof(*short_buf));
  if (NULL == short_buf){
    fprintf (stderr, "ph_load_sound_wav_file_s8 : error : Out of memory #1.\n") ;
    sf_close(infile);
    return NULL ;
  }

  sf_count_t readcount = sf_readf_short (infile, short_buf, nb_frames_to_read);
  if(readcount != nb_frames_to_read) {
    fprintf (stderr, "ph_load_sound_wav_file_s8 : error : cannot read requested frames.\n") ;
    free(short_buf);
    sf_close(infile);
    return NULL ;
  }

  char *uchar_buf = (char*)calloc (nb_frames_to_read * sfinfo.channels, sizeof(*uchar_buf));
  if (NULL == uchar_buf){
    fprintf (stderr, "ph_load_sound_wav_file_s8 : error : Out of memory #2.\n\n") ;
    free(short_buf);
    sf_close(infile);
    return NULL ;
  }

  sf_count_t frame_id;
  for(frame_id = 0 ; frame_id < nb_frames_to_read ; frame_id ++) {
    float sample_first_channel = short_buf[ frame_id * sfinfo.channels];
    sample_first_channel = (sample_first_channel*CHAR_MAX)/SHRT_MAX;
    uchar_buf[frame_id] = (char) sample_first_channel;
  }

  free(short_buf);
  sf_close(infile);

  *p_nb_samples = nb_frames_to_read;
  *p_freq = sfinfo.samplerate;

  return uchar_buf;
}


int ph_play_sound_s8(char* son, int nb_samples, int frequence) {
  return ph_play_draw_sound_s8(son, nb_samples, frequence, NULL, 0);
}


/* //////////////////////////////////////////////////////
// version de ph_play_draw_sound_s8avec API portaudio bloquante (sans callback, sans thread)
// //////////////////////////////////////////////////////*/
int ph_play_draw_sound_s8(char* son, int nb_samples, int frequence, GtkWindowPhelma* win, unsigned int color) {
  PaStream *stream;
  PaStreamParameters outputParameters;
  int frames_per_buffer ;

  // printf("frequence %d nb_samples %d frames_per_buffer %d\n", frequence, nb_samples, frames_per_buffer);
  PaError err;

  int width = 0;

  if(NULL != win){
    ph_gtk_draw_tab_s8_scale_y_part_x(win, son, nb_samples, -128, 127, 0, nb_samples-1, color);
    while(gtk_events_pending()) {
      gtk_main_iteration_do(TRUE);
    }
    width = gtk_widget_get_allocated_width (win->d_area);
  }

  outputParameters.device = Pa_GetDefaultOutputDevice(); /* default output device */
  outputParameters.channelCount = 1;
  outputParameters.sampleFormat = paInt8;
  outputParameters.suggestedLatency = Pa_GetDeviceInfo( outputParameters.device )->defaultHighOutputLatency;
  outputParameters.hostApiSpecificStreamInfo = NULL;

  // Ajout echantillons tous les dizieme de secondes
  // gros buffer necessaire sinon underrun sur MV !
  frames_per_buffer = 0.1 * frequence;
  // frames_per_buffer = 128; // valeur usuelle

  err = Pa_OpenStream(
    &stream,
    NULL,
    &outputParameters,
    frequence,
    frames_per_buffer,
    paClipOff,      /* we won't output out of range samples so don't bother clipping them */
    NULL, /* no callback, use blocking API */
    NULL ); /* no callback, so no callback userData */
  if( err != paNoError ) {
    fprintf(stderr, "cannot open audio stream : %s\n", Pa_GetErrorText(err));
    return 1;
  }
  // printf("outputParameters.suggestedLatency %lf seconds\n", outputParameters.suggestedLatency);
  // printf("Pa_GetStreamInfo(stream).outputLatency %lf seconds\n", Pa_GetStreamInfo(stream)->outputLatency);

  /* -- start stream -- */
  err = Pa_StartStream( stream );
  if( err != paNoError ) {
    fprintf(stderr, "cannot start audio stream : %s\n", Pa_GetErrorText(err));
    Pa_CloseStream( stream );
    return 2;
  }


  /* -- Here's the loop where we pass data from input to output -- */
  int next_frame_to_write = 0 ;
  int display_frame_id_old = -1;
  int cur_seconde = -1;

  // printf("Playing second %d\n", cur_seconde);


  while( next_frame_to_write < nb_samples )
  {
    int nb_to_write = (next_frame_to_write + frames_per_buffer < nb_samples ? frames_per_buffer :  nb_samples - next_frame_to_write);

    // appel bloquant
    err = Pa_WriteStream( stream, son + next_frame_to_write , nb_to_write );
    if( err ) {
      fprintf(stderr, "error Pa_WriteStream() : %s\n", Pa_GetErrorText(err));
    }

    next_frame_to_write += nb_to_write;

    // On ne sait pas si Pa_GetStreamInfo(stream)->outputLatency prend en compte la taille du buffer frames_per_buffer
    //   Apparemment oui => il faut enlever nb_t_write
    // int display_frame_id = next_frame_to_write - Pa_GetStreamInfo(stream)->outputLatency * frequence;
    int display_frame_id = next_frame_to_write - nb_to_write - Pa_GetStreamInfo(stream)->outputLatency * frequence;

    //printf("playing frame %d\n", display_frame_id);


    if(NULL != win){
      ph_gtk_draw_audio_marker(win,  nb_samples, display_frame_id_old,   display_frame_id, color);
      //ph_gtk_draw_tab_s8_scale_y_part_x(win, son, nb_samples, -128, 127, frame_id_old, frame_id-1, color);
      while(gtk_events_pending()) {
        gtk_main_iteration_do(TRUE);
      }
    } else {
      if(display_frame_id / frequence != cur_seconde) {
        cur_seconde = display_frame_id / frequence;
        //printf("Playing second %d\n", cur_seconde);
      }
    }
    display_frame_id_old = display_frame_id;
  }

  if(NULL != win){
    ph_gtk_draw_audio_marker(win,  nb_samples, display_frame_id_old,  -1, color);
    while(gtk_events_pending()) {
      gtk_main_iteration_do(TRUE);
    }
  }
  err = Pa_StopStream( stream );
  if( err != paNoError ) {
    fprintf(stderr, "error Pa_StopStream() : %s\n", Pa_GetErrorText(err));
  }

  err = Pa_CloseStream( stream );
  if( err != paNoError ) {
    fprintf(stderr, "error Pa_CloseStream() : %s\n", Pa_GetErrorText(err));
  }
  return 0;
}



// /* //////////////////////////////////////////////////////
// // Callback portaudio pour les deux versions de ph_play_draw_sound_s8
// // qui utilisent l'API "callback" (standard) de portaudio
// // //////////////////////////////////////////////////////*/
//
// /* Portaudio stream data. stream mono uniquement */
// typedef struct
// {
//   char * samples;
//   // int suffit
//   int nb_samples;
//   int nb_samples_played;
//
//   // pour dessin dans ph_play_draw_sound_s8_timeoutcb
//   PaStreamParameters * outputParameters;
//   PaStream * stream;
//   int frequence;
//   int color;
//   GtkWindowPhelma* win;
//   int frame_id_old ;
// }
// playaudio_callback_data_t;
//
// /* Portaudio stream callback. stream mono uniquiment*/
// static int pa_callback(
//   const void *inputBuffer,
//   void *outputBuffer,
//   unsigned long framesPerBuffer,
//   const PaStreamCallbackTimeInfo* timeInfo,
//   PaStreamCallbackFlags statusFlags,
//   void *userData ) {
//   playaudio_callback_data_t *data = (playaudio_callback_data_t*)userData;
//   char *out = (char*)outputBuffer;
//   unsigned long i;
//
//   (void) timeInfo; /* Prevent unused variable warnings. */
//   (void) statusFlags;
//   (void) inputBuffer;
//
//   for( i=0; i<framesPerBuffer ; i++ )
//   {
//     if(data->nb_samples_played + i < data->nb_samples) {
//       *out++ = data->samples[data->nb_samples_played + i];  /* left */
//     } else {
//       *out++ = 0;
//     }
//   }
//   data->nb_samples_played = data->nb_samples_played + framesPerBuffer ;
//   if( data->nb_samples_played >= data->nb_samples) {
//     data->nb_samples_played = data->nb_samples;
//   }
//
//   if( data->nb_samples_played >= data->nb_samples) {
//     printf("pa_callback paComplete\n");
//     return paComplete; // devraient jouer jusqu'à fin de tous les buffers audio
//     // mais BUG NC : Bug portaudio ? Sous la MV,
//     // retourner paComplete arrête le stream immédiatement ?
//   }
//
//   return paContinue;
// }
//
// // necessaire pour detecter le vrai arrêt du streamq
// void pa_stream_finished_callback(void *userData) {
//   playaudio_callback_data_t *data = (playaudio_callback_data_t*)userData;
//   printf("pa_stream_finished_callback\n");
// }

// /* //////////////////////////////////////////////////////
// // version de ph_play_draw_sound_s8 avec l'API "callback"- (standard) de portaudio
// // mais SANS timer pour l'affichage
// // //////////////////////////////////////////////////////*/
//
// int ph_play_draw_sound_s8(char* son, int nb_samples, int frequence, GtkWindowPhelma* win, unsigned int color) {
//   /* -- setup  output -- */
//   PaStream *stream;
//   PaStreamParameters outputParameters;
//
//   playaudio_callback_data_t data;
//   data.samples = son;
//   data.nb_samples = nb_samples;
//   data.nb_samples_played = 0;
//
//   // int frames_per_buffer = 128;
//   int frames_per_buffer = paFramesPerBufferUnspecified;
//
//   printf("frequence %d nb_samples %d frames_per_buffer %d\n", frequence, nb_samples, frames_per_buffer);
//   PaError err;
//
//   outputParameters.device = Pa_GetDefaultOutputDevice(); /* default output device */
//   outputParameters.channelCount = 1;
//   outputParameters.sampleFormat = paInt8;
//   outputParameters.suggestedLatency = Pa_GetDeviceInfo( outputParameters.device )->defaultHighOutputLatency;
//   // outputParameters.suggestedLatency = 1;
//   outputParameters.hostApiSpecificStreamInfo = NULL;
//
//
//   /* -- setup stream -- */
//   err = Pa_OpenStream(
//           &stream,
//           NULL, /* no input */
//           &outputParameters,
//           frequence,
//           frames_per_buffer,
//           paClipOff,      /* we won't output out of range samples so don't bother clipping them */
//           pa_callback,
//           &data );
//   if( err != paNoError ) {
//     fprintf(stderr, "cannot open audio stream\n");
//     return 1;
//   }
//
//   printf("outputParameters.suggestedLatency %lf seconds\n", outputParameters.suggestedLatency);
//   printf("Pa_GetStreamInfo(stream).outputLatency %lf seconds\n", Pa_GetStreamInfo(stream)->outputLatency);
//
//   int width = 0;
//   if(NULL != win){
//     width = gtk_widget_get_allocated_width (win->d_area);
//     ph_gtk_draw_tab_s8_scale_y_part_x(win, son, nb_samples, -128, 127, 0, nb_samples-1, color);
//     while(gtk_events_pending()) {
//       gtk_main_iteration_do(TRUE);
//     }
//   }
//
//   /* -- start stream -- */
//   err = Pa_StartStream( stream );
//   if( err != paNoError ) {
//     fprintf(stderr, "cannot start audio stream\n");
//     Pa_CloseStream( stream );
//     return 2;
//   }
//  // PaTime starttime = Pa_GetStreamTime	(	stream	);
//
//   int frame_id_old =0;
//
//   while(Pa_IsStreamActive(stream)>0) {
//     // PaTime time = Pa_GetStreamTime	(	stream	);  fontion HS sous Linuw avec pulseaudio !
//     // printf("time %lf %lf\n", time - starttime);
//     // int frame_id = (time - starttime) * frequence;
//
//     //int => atomic => OK MAIS pas précis a cause de la latence de 1s sur le buffer audio
//     int frame_id = data.nb_samples_played ;
//
//     // TODO amérliorer compensation latence !
//     //printf("%d %d\n", frame_id, frequence);
//     frame_id = frame_id - Pa_GetStreamInfo(stream)->outputLatency * frequence;
//     // exit(1);
//     if(frame_id > nb_samples) {
//       frame_id = nb_samples;
//     }
//     if(NULL != win){
//       ph_gtk_draw_audio_marker(win,  nb_samples, frame_id_old,  frame_id, color);
//       //ph_gtk_draw_tab_s8_scale_y_part_x(win, son, nb_samples, -128, 127, frame_id_old, frame_id-1, color);
//       while(gtk_events_pending()) {
//         gtk_main_iteration_do(TRUE);
//       }
//     } else {
//       printf("Playing sample %d out of %d\n", frame_id, nb_samples);
//       Pa_Sleep(10);
//     }
//     frame_id_old = frame_id;
//   }
//   if(NULL != win){
//     ph_gtk_draw_audio_marker(win,  nb_samples, frame_id_old,  -1, color);
//   }
//   /* -- Now we stop the stream -- */
//   err = Pa_StopStream( stream );
//   if( err != paNoError ) {
//     fprintf(stderr, "error Pa_StopStream()\n");
//   }
//
//   /* -- don't forget to cleanup! -- */
//   err = Pa_CloseStream( stream );
//   if( err != paNoError ) {
//     fprintf(stderr, "error Pa_CloseStream()\n");
//   }
//   return 0;
// }



// /* //////////////////////////////////////////////////////
// // version de ph_play_draw_sound_s8 avec l'API "callback"- (standard) de portaudio
// // mais SANS timer pour l'affichage
// // //////////////////////////////////////////////////////*/
//
//
// static gboolean ph_play_draw_sound_s8_timeoutcb (gpointer user_data)
// {
//   printf("ph_play_draw_sound_s8_timeoutcb\n");
//   playaudio_callback_data_t *data = (playaudio_callback_data_t*) user_data;
//   int frame_id = data->nb_samples_played ;
//
//   // TODO amérliorer compensation latence !
//   frame_id = frame_id - Pa_GetStreamInfo(data->stream)->outputLatency * data->frequence;
//   //printf("%d %d\n", frame_id, frequence);
//
//   if(frame_id > data->nb_samples) {
//     frame_id = data->nb_samples;
//   }
//   printf("ph_gtk_draw_audio_marker %d %d \n", data->frame_id_old, frame_id);
//   ph_gtk_draw_audio_marker(data->win,  data->nb_samples, data->frame_id_old,  frame_id, data->color);
//   data->frame_id_old = frame_id;
//   printf("ph_play_draw_sound_s8_timeoutcb calls Pa_IsStreamActive %p\n", data->stream);
//
//   if(Pa_IsStreamActive(data->stream)>0){
//     printf("ph_play_draw_sound_s8_timeoutcb returns TRUE\n");
//     return TRUE;
//   }
//   printf("ph_play_draw_sound_s8_timeoutcb returns FALSE\n");
//   return FALSE;
// }
//
//
// int ph_play_draw_sound_s8(char* son, int nb_samples, int frequence, GtkWindowPhelma* win, unsigned int color) {
//   /* -- setup  output -- */
//   int gtk_timeout_id ;
//   PaStream *stream;
//   PaStreamParameters outputParameters;
//
//   playaudio_callback_data_t data;
//   data.samples = son;
//   data.nb_samples = nb_samples;
//   data.nb_samples_played = 0;
//
//   //int frames_per_buffer = 128;
//   int frames_per_buffer = paFramesPerBufferUnspecified;
//
//   printf("frequence %d nb_samples %d frames_per_buffer %d\n", frequence, nb_samples, frames_per_buffer);
//   PaError err;
//
//   outputParameters.device = Pa_GetDefaultOutputDevice(); /* default output device */
//   outputParameters.channelCount = 1;
//   outputParameters.sampleFormat = paInt8;
//   // outputParameters.suggestedLatency = Pa_GetDeviceInfo( outputParameters.device )->defaultHighOutputLatency;
//   outputParameters.suggestedLatency = 0.5;
//   outputParameters.hostApiSpecificStreamInfo = NULL;
//
//   /* -- setup stream -- */
//   err = Pa_OpenStream(
//           &stream,
//           NULL, /* no input */
//           &outputParameters,
//           frequence,
//           frames_per_buffer,
//           paClipOff,      /* we won't output out of range samples so don't bother clipping them */
//           pa_callback,
//           &data );
//   if( err != paNoError ) {
//     fprintf(stderr, "cannot open audio stream\n");
//     return 1;
//   }
//
//   Pa_SetStreamFinishedCallback(stream, pa_stream_finished_callback);
//
//   int width = 0;
//   if(NULL != win){
//     width = gtk_widget_get_allocated_width (win->d_area);
//     ph_gtk_draw_tab_s8_scale_y_part_x(win, son, nb_samples, -128, 127, 0, nb_samples-1, color);
//     while(gtk_events_pending()) {
//       gtk_main_iteration_do(TRUE);
//     }
//     data.win = win;
//     data.color = color;
//     data.outputParameters = &outputParameters;
//     data.frequence = frequence;
//     data.frame_id_old = -1;
//     data.stream = stream;
//
//
//     gtk_timeout_id = g_timeout_add (50,
//                         ph_play_draw_sound_s8_timeoutcb,
//                         &data);
//   }
//
//   /* -- start stream -- */
//   err = Pa_StartStream( stream );
//   if( err != paNoError ) {
//     fprintf(stderr, "cannot start audio stream\n");
//     Pa_CloseStream( stream );
//     return 2;
//   }
//  // PaTime starttime = Pa_GetStreamTime	(	stream	);
//
//   int frame_id_old =0;
//   printf("Pa_IsStreamActive(stream) ? %p %d\n", stream, Pa_IsStreamActive(stream));
//
//   while(Pa_IsStreamActive(stream)>0) {
//     if(NULL != win){
//       // ph_gtk_draw_audio_marker(win,  nb_samples, frame_id_old,  frame_id, color);
//       //ph_gtk_draw_tab_s8_scale_y_part_x(win, son, nb_samples, -128, 127, frame_id_old, frame_id-1, color);
//       while(gtk_events_pending()) {
//         gtk_main_iteration_do(TRUE);
//       }
//     } else {
//       printf("Playing sample %d out of %d\n", data.nb_samples_played, nb_samples);
//       Pa_Sleep(50);
//     }
//   }
//   printf("Pa_IsStreamActive(stream) ? %p %d\n", stream, Pa_IsStreamActive(stream));
//
//   while(gtk_events_pending()) {
//     printf("A\n");
//     gtk_main_iteration_do(TRUE);
//   }
//   printf("REMOVE TIMEOUT\n");
//   g_source_remove(gtk_timeout_id);
//   while(gtk_events_pending()) {
//     printf("B\n");
//     gtk_main_iteration_do(TRUE);
//   }
//   if(NULL != win){
//     printf("ph_gtk_draw_audio_marker %d %d \n", data.frame_id_old, -1);
//     ph_gtk_draw_audio_marker(win,  nb_samples, data.frame_id_old,  -1, color);
//     while(gtk_events_pending()) {
//       printf("C\n");
//       gtk_main_iteration_do(TRUE);
//     }
//   }
//   // printf("SLEEPS\n");
//
//   // sleep(5);
//   /* -- Now we stop the stream -- */
//   err = Pa_StopStream( stream );
//   if( err != paNoError ) {
//     fprintf(stderr, "error Pa_StopStream()\n");
//   }
//
//   /* -- don't forget to cleanup! -- */
//   err = Pa_CloseStream( stream );
//   if( err != paNoError ) {
//     fprintf(stderr, "error Pa_CloseStream()\n");
//   }
//   return 0;
// }

void ph_print_sound_s8(char* son, int nb_samples, int frequence) {
  int i;
  int max = 0;
  for(i = 0 ; i  < nb_samples ; i ++) {
    printf("ech %5d => %hhd\n", i, son[i]);
    if(abs(son[i]) > max ) {
      max = abs(son[i]);
    }
  }
  printf("MAX %d\n", max);
}
