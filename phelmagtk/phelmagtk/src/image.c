/*! \file image.c
Fonctions de creation avec allocation dynamique contigue, de destruction/liberation d'une image a l'ecran
Fonctions d'extraction des plans couleurs RGB
Fonctions de mise a jour des plans couleurs RGB
Une image est un tableau 2D de valeurs alloué dynamiquement
- sur 32 bits (unsigned int) pour la couleur,
- sur 16 bits (unsigned short)
- sur 8 bits (unsigned char) pour les niveaux de gris
*/

#include "image.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>


unsigned int ** PH_CreateImage32(int nl, int nc) { int i;
  unsigned int** p;
  if ( (p=(unsigned int**)calloc(nl,sizeof(*p)))==NULL) return NULL;
  if ( (*p=(unsigned int*)calloc(nl*nc,sizeof(**p)))==NULL) return NULL;
  for (i=1; i<nl; i++) p[i]=p[i-1]+nc;
  return p;
}


unsigned short ** PH_CreateImage16(int nl, int nc) { int i;
  unsigned short** p;
  if ( (p=(unsigned short**)calloc(nl,sizeof(*p)))==NULL) return NULL;
  if ( (*p=(unsigned short*)calloc(nl*nc,sizeof(**p)))==NULL) return NULL;
  for (i=1; i<nl; i++) p[i]=p[i-1]+nc;
  return p;
}


unsigned char ** PH_CreateImage8(int nl, int nc) { int i;
  unsigned char** p;
  if ( (p=(unsigned char**)calloc(nl,sizeof(*p)))==NULL) return NULL;
  if ( (*p=(unsigned char*)calloc(nl*nc,sizeof(**p)))==NULL) return NULL;
  for (i=1; i<nl; i++) p[i]=p[i-1]+nc;
  return p;
}


void** PH_DestroyImage(void ** im) { free(*im); free(im); return NULL;}

static char lectureBlancEtCommentaire(FILE* fp) { char s[1024];
  char c;
  do {  c=fgetc(fp);   } while(isspace(c));
  if (c=='#') fgets(s,1023,fp);
  else ungetc(c,fp);
  return c;
}


unsigned char ** PH_ReadImPgm(char* fichier, int* pnl, int* pnc) {
  FILE* fp=fopen(fichier,"r");
  char s[1024],c;
  int valmax=0;

  if (fp==NULL) return NULL;
  if ( (fscanf(fp,"%s",s) !=1) || strncmp(s,"P5",2)) return NULL;
  do { c=lectureBlancEtCommentaire(fp);
  } while(c=='#');
  if (fscanf(fp,"%d %d ",pnc,pnl)!=2) return NULL;
  unsigned char** im=PH_CreateImage8(*pnl,*pnc);
  do { c=lectureBlancEtCommentaire(fp);
  } while(c=='#');
  if (fscanf(fp,"%d",&valmax)!=1) return NULL;
  if (fread(*im,1,*pnl * *pnc,fp)<*pnl * *pnc) return NULL;
  fclose(fp);
  return im;
}


unsigned int ** PH_ReadImPpm(char* fichier, int* pnl, int* pnc) {
  FILE* fp=fopen(fichier,"r");
  char s[1024],c;
  int valmax=0,i;

  if (fp==NULL) return NULL;
  if ( (fscanf(fp,"%s",s) !=1) || strncmp(s,"P6",2)) return NULL;
  do { c=lectureBlancEtCommentaire(fp);
  } while(c=='#');
  if (fscanf(fp,"%d %d ",pnc,pnl)!=2) return NULL;
  unsigned int ** im=PH_CreateImage32(*pnl,*pnc);
  unsigned int *p=*im;
  unsigned char val;
  do { c=lectureBlancEtCommentaire(fp); } while(c=='#');
  if (fscanf(fp,"%d",&valmax)!=1) return NULL;
  fread(&val,1 ,1,fp);
  for (i=0;i<  *pnl * *pnc; i++) {
    if (fread(&val,1 ,1,fp)!=1) return NULL;
    PH_SetPixelRed(*p,val);
    if (fread(&val,1,1,fp)!=1) return NULL;
    PH_SetPixelGreen(*p,val);
    if (fread(&val,1,1,fp)!=1) return NULL;
    PH_SetPixelBlue(*p,val);
    val=255;
    PH_SetPixelAlpha(*p,val);
    p++;
  }
  fclose(fp);
  return im;
}


int PH_WriteImPgm(char* fichier, unsigned char ** im,int nbligne, int nbcolonne) {
  FILE* fp=fopen(fichier,"w");

  if (fp==NULL) return -1;
  fprintf(fp,"%s","P5\n");
  fprintf(fp,"%d %d\n",nbcolonne,nbligne);
  fprintf(fp,"%d\n",255);
  fwrite(*im,nbcolonne*nbligne,sizeof(**im),fp);
  fclose(fp);
  return 0;
}


int PH_WriteImPpm(char* fichier, unsigned int ** im,int nbligne, int nbcolonne) {
  FILE* fp=fopen(fichier,"w");
  int i;
  unsigned char val=0;
  unsigned int*p = *im;

  fprintf(fp,"%s","P6\n");
  fprintf(fp,"%d %d\n",nbcolonne,nbligne);
  fprintf(fp,"%d\n",255);
  for (i=0;i<  nbligne * nbcolonne; i++) {
    val=PH_GetPixelRed(*p);
    if (fwrite(&val,1,1,fp)!=1) return -1;
    val=PH_GetPixelGreen(*p);
    if (fwrite(&val,1,1,fp)!=1) return -1;
    val=PH_GetPixelBlue(*p);
    if (fwrite(&val,1,1,fp)!=1) return -1;
    p++;
  }
  fclose(fp);
  return 0;
}


unsigned char** PH_GetImageRed(unsigned char** ims,unsigned int** im,int nl,int nc) { int i,j;
  if (ims==NULL) ims=PH_CreateImage8(nl,nc);
  for (i=0; i< nl; i++) for (j=0; j< nc; j++) ims[i][j]=PH_GetPixelRed(im[i][j]);
  return ims;
}


unsigned char** PH_GetImageGreen(unsigned char** ims,unsigned int** im,int nl,int nc) { int i,j;
  if (ims==NULL) ims=PH_CreateImage8(nl,nc);
  for (i=0; i< nl; i++) for (j=0; j< nc; j++) ims[i][j]=PH_GetPixelGreen(im[i][j]);
  return ims;
}


unsigned char** PH_GetImageBlue(unsigned char** ims,unsigned int** im,int nl,int nc) { int i,j;
  if (ims==NULL) ims=PH_CreateImage8(nl,nc);
  for (i=0; i< nl; i++) for (j=0; j< nc; j++) ims[i][j]=PH_GetPixelBlue(im[i][j]);
  return ims;
}


void PH_SetImageRed(unsigned char**im, unsigned int** ims, int nl, int nc) { int i,j;
   for (i=0; i< nl; i++) for (j=0; j< nc; j++) PH_SetPixelRed(ims[i][j],im[i][j]);
}


void PH_SetImageGreen(unsigned char**im, unsigned int** ims, int nl, int nc) { int i,j;
   for (i=0; i< nl; i++) for (j=0; j< nc; j++) PH_SetPixelGreen(ims[i][j],im[i][j]);
}


void PH_SetImageBlue(unsigned char**im, unsigned int** ims, int nl, int nc) { int i,j;
   for (i=0; i< nl; i++) for (j=0; j< nc; j++) PH_SetPixelBlue(ims[i][j],im[i][j]);
}

void PH_CopyTabtoPHIm(unsigned char* tab, unsigned char** im, int nl, int nc) {
  int i;
  for (i=0; i<nl; i++) memcpy(im[i],tab+i*nc,nc);
}

unsigned char** PH_ConvertTabToPHIm(unsigned char* tab, unsigned char** im, int nl, int nc) {
  if (im==NULL) im=PH_CreateImage8(nl,nc);
  PH_CopyTabtoPHIm(tab,im,nl,nc);
  return im;
}


unsigned int ** ph_im8toim32(unsigned char** im, int nl, int nc) { int i;
  unsigned int **ims=PH_CreateImage32(nl,nc),v;
  if (ims!=NULL) {
    for (i=0; i<nl*nc; i++) {
      v=(*im)[i];
      (*ims)[i]=0xFF000000|v<<16|v<<8|v;
    }
  }
  return ims;
}
