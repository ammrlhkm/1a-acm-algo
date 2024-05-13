#ifndef _PH_image_H_
#define _PH_image_H_
/*! \file image.h
Fonctions de creation avec allocation dynamique contigue, de destruction/liberation d'une image a l'ecran
Fonctions d'extraction des plans couleurs RGB
Fonctions de mise a jour des plans couleurs RGB
Une image est un tableau 2D de valeurs alloué dynamiquement
- sur 32 bits (unsigned int) pour la couleur,
- sur 16 bits (unsigned short)
- sur 8 bits (unsigned char) pour les niveaux de gris
\sa demo6.c pour un exemple d'utilisation
*/


#ifdef __cplusplus
extern "C" {
#endif


/** \brief  Creation dynamique d'une image 32 bits
\details L'allocation est contigue, ce qui permet d'utiliser le tableau
- soit en 2D avec des indices de lignes et colonnes : im[i][j]
- soit en 1D avec un seul indice : (*im)[i]
* @param [in] nl : le nombre de ligne de l'image
* @param [in] nc : le nombre de colonnes de l'image

* @return : le tableau 2D alloue ou NULL si allocation impossible
* Exemple de copie de 2 images im1 et im2:
int main() { int i,j,nbligne,nbcol;
  unsigned int ** im1, ** im2;
  // Lecture de l'image dans un fichier
  im1=PH_ReadIm32("lena2.bmp",&nbligne,&nbcol);
  //Creation d'une image de meme dimension
  im2=PH_CreateImage32(nbligne,nbcol);
  //Copie avec 2 indices
  for(i=0; i<nbligne; i++)
    for (j=0; j<nbcol;j++)
      im2[i][j]=im1[i][j];
  //Copie avec un seul indice
  for (i=0; i<nbligne*nbcol; i++)
    (*im2)[i]=(*im1)[i];
}
\sa demo6.c
*/
unsigned int ** PH_CreateImage32(int nl, int nc) ;

/** \brief  Creation dynamique d'une image 16 bits

* @param [in] nl : le nombre de ligne de l'image
* @param [in] nc : le nombre de colonnes de l'image
* @return : le tableau 2D alloue ou NULL si allocation impossible

*/
unsigned short ** PH_CreateImage16(int nl, int nc);
/** \brief  Creation dynamique d'une image 8 bits
* @param [in] nl : le nombre de ligne de l'image
* @param [in] nc : le nombre de colonnes de l'image
* @return : le tableau 2D alloue ou NULL si allocation impossible

*/
unsigned char ** PH_CreateImage8(int nl, int nc) ;
/** \brief  Liberation d'une image allouee contiguement
\details Fonction utilisatble avec toutes les umages allouees avec les fonctions
PH_CreateImagexx , en utilisant une conversion de type pour le parametre sous  la forme.
Si mon image est de type unsigned char :
 mon_image = (unsigned char) PH_DestroyImage((void**) mon_image);
* @param [in] im :  l'image a liberer
* @return : NULL, pour indiquer que l'image est liberee
\sa demo6.c
*/
void** PH_DestroyImage(void** im);

/** \brief  Creation d'une image 8 bits (tableau 2D d'unsigned char) a partir d'un fichier au format PGM
* \details Cette fonction lit un fichier de format pgm et retourne l'image contenue
dnas un tableau 2D allouee dymnamique et continuement de *pnl lignes et *pnc colonnes.
* @param [in] fichier : le nom du fichier conteannt l'image
* @param [out] pnl : l'adresse de la varriable contenant le nombre de ligne de l'image
* @param [out] pnc : l'adresse de la varriable contenant le nombre de colonne de l'image
* @return le tableau   2D ou NULL si la lecture est impossible
\sa demo6.c
*/
unsigned char ** PH_ReadImPgm(char* fichier, int* pnl, int* pnc) ;

/** \brief  Creation d'une image 32 bits (tableau 2D d'unsigned char) a partir d'un fichier PPM
* \details Cette fonction lit un fichier de format PPM et retourne l'image contenue
dnas un tableau 2D allouee dymnamique et continuement de *pnl lignes et *pnc colonnes.
* @param [in] fichier : le nom du fichier conteannt l'image
* @param [out] pnl : l'adresse de la varriable contenant le nombre de ligne de l'image
* @param [out] pnc : l'adresse de la varriable contenant le nombre de colonne de l'image
* @return le tableau   2D ou NULL si la lecture est impossible
\sa demo6.c
*/
unsigned int ** PH_ReadImPpm(char* fichier, int* pnl, int* pnc) ;


/** \brief  Sauvegarde d'une image 8 bits (tableau 2D d'unsigned char) dans un fichier PGM
* \details
* @param [in] fichier : le nom du fichier qui contiendra l'image
* @param [in] im :  l'image
* @param [in] nl : l'adresse de la varriable contenant le nombre de ligne de l'image
* @param [in] nc : l'adresse de la varriable contenant le nombre de colonne de l'image
* @return    0 si reussi
\sa demo6.c
*/
int PH_WriteImPgm(char* fichier, unsigned char ** im,int nl, int nc) ;

/** \brief  Sauvegarde d'une image 32 bits (tableau 2D d'unsigned char) dans un fichier PPM
* \details
* @param [in] fichier : le nom du fichier qui contiendra l'image
* @param [in] im :  l'image
* @param [in] nl : l'adresse de la varriable contenant le nombre de ligne de l'image
* @param [in] nc : l'adresse de la varriable contenant le nombre de colonne de l'image
* @return  0 si reussi
\sa demo6.c
*/
int PH_WriteImPpm(char* fichier, unsigned int ** im,int nl, int nc);

/** \brief  Extraction d'un plan couleurs
\details La fonction recupere le plan rouge de l'image 32 bits et le met dasn l'iamge 8 bits
La fonction cree et retourne une nouvelle image pour le plan couleur si necessaire ie quand le paramtre fourni vaut NULL
* @param [out] ims:  le plan Rouge obtenu sous forme d'image 8 bits
* @param [in] im :  l'image couleur 32 bit dont on extrait le plan Rouge
* @param [in] nl :  nombre de lignes
* @param [in] nc :  nombre de colonnes
* @return : le plan couleur obtenu

*/
unsigned char** PH_GetImageRed(unsigned char** ims, unsigned int** im, int nl, int nc);
/** \brief  Extraction d'un plan couleurs
\details La fonction recupere le plan vert de l'image 32 bits et le met dasn l'iamge 8 bits
La fonction cree et retourne une nouvelle image pour le plan couleur si necessaire ie quand le paramtre fourni vaut NULL
* @param [out] ims:  le plan vert obtenu sous forme d'image 8 bits
* @param [in] im :  l'image couleur 32 bit dont on extrait le plan vert
* @param [in] nl :  nombre de lignes
* @param [in] nc :  nombre de colonnes
* @return : le plan couleur obtenu

*/
unsigned char** PH_GetImageGreen(unsigned char** ims, unsigned int** im, int nl, int nc);
/** \brief  Extraction d'un plan couleurs
\details La fonction recupere le plan bleu de l'image 32 bits et le met dasn l'iamge 8 bits
La fonction cree et retourne une nouvelle image pour le plan couleur si necessaire ie quand le paramtre fourni vaut NULL
* @param [out] ims:  le plan Bleu obtenu sous forme d'image 8 bits
* @param [in] im :  l'image couleur 32 bit dont on extrait le plan bleu
* @param [in] nl :  nombre de lignes
* @param [in] nc :  nombre de colonnes
* @return : le plan couleur obtenu

*/
unsigned char** PH_GetImageBlue(unsigned char** ims, unsigned int** im, int nl, int nc);
/** \brief  Mise a jour d'un plan couleurs
\details La fonction met a jour le plan rouge de l'image 32 bits avec l'iamge 8 bits fournie
La fonction cree et retourne une nouvelle image pour le plan couleur si necessaire ie quand le paramtre fourni vaut NULL
* @param [in] im:  le plan Rouge sous forme d'image 8 bits
* @param [in] ims :  l'image couleur 32 bit dont on modifie le plan Rouge
* @param [in] nl :  nombre de lignes
* @param [in] nc :  nombre de colonnes

*/
void PH_SetImageRed(unsigned char** ims, unsigned int** im, int nl, int nc);

/** \brief  Mise a jour d'un plan couleurs
\details La fonction met a jour le plan vert de l'image 32 bits avec l'iamge 8 bits fournie
La fonction cree et retourne une nouvelle image pour le plan couleur si necessaire ie quand le paramtre fourni vaut NULL
* @param [in] im:  le plan Vert sous forme d'image 8 bits
* @param [in] ims :  l'image couleur 32 bit dont on modifie le plan Vert
* @param [in] nl :  nombre de lignes
* @param [in] nc :  nombre de colonnes

*/
void PH_SetImageGreen(unsigned char** ims, unsigned int** im, int nl, int nc);
/** \brief  Mise a jour d'un plan couleurs
\details La fonction met a jour le plan bleu de l'image 32 bits avec l'iamge 8 bits fournie
La fonction cree et retourne une nouvelle image pour le plan couleur si necessaire ie quand le paramtre fourni vaut NULL
* @param [in] im:  le plan Bleu sous forme d'image 8 bits
* @param [in] ims :  l'image couleur 32 bit dont on modifie le plan Bleu
* @param [in] nl :  nombre de lignes
* @param [in] nc :  nombre de colonnes

*/
void PH_SetImageBlue(unsigned char** ims, unsigned int** im, int nl, int nc );

/** \brief  Copie d'un image dnas un tableau 1D dans une image 2D
\details : l'image resultante est deja allouée
* @param [in] tab:  l'image dans le tableau 1D
* @param [in] im :  l'image 2D
* @param [in] nl :  nombre de lignes
* @param [in] nc :  nombre de colonnes

*/
void PH_CopyTabtoPHIm(unsigned char* tab, unsigned char** im, int nl, int nc) ;

/** \brief  Conversion  d'un image dnas un tableau 1D dans une image 2D
\details : allocaiton de l'image si necessaire

* @param [in] tab:  l'image dans le tableau 1D
* @param [in] im :  l'image 2D
* @param [in] nl :  nombre de lignes
* @param [in] nc :  nombre de colonnes

*/
unsigned char** PH_ConvertTabToPHIm(unsigned char* tab, unsigned char** im, int nl, int nc) ;
#ifdef __cplusplus
}
#endif
/**  \def PH_GetPixelRed(v)
\brief Macro pour definir l'acces en lecture a la composante Rouge d'un pixel

\param v : valeur du pixel sur 32 bits */
#define PH_GetPixelRed(v) (((v)&0x00FF0000)>>16)
/**  \def PH_GetPixelGreen(v)
\brief Macro pour definir l'acces en lecture a la composante Verte d'un pixel

\param v : valeur du pixel sur 32 bits */
/* Macro pour definir l'acces en lecture a la composante Verte d'un pixel */
#define PH_GetPixelGreen(v) (((v)&0x0000FF00)>>8)
/**  \def PH_GetPixelBlue(v)
\brief Macro pour definir l'acces en lecture a la composante Bleue d'un pixel

\param v : valeur du pixel sur 32 bits */
/* Macro pour definir l'acces en lecture a la composante bleue d'un pixel */
#define PH_GetPixelBlue(v) (((v)&0x000000FF)>>0)

#define PH_GetPixelAlpha(v) (((v)&0xFF000000)>>24)

/**  \def PH_SetPixelAlpha(v32,v8)
\brief Macro pour ecrire la composante Alpha d'un pixel

\param v32 : valeur du pixel sur 32 bits

\param v8 : valeur sur 8 bits de la composante bleue du pixel */
/* Macro pour definir l'acces en ecriture a la composante bleue d'un pixel */
#define PH_SetPixelAlpha(v32,v8) ((v32)=(v32)|((v8)<<24))


/**  \def PH_SetPixelRed(v32,v8)
\brief Macro pour ecrire la composante Rouge d'un pixel

\param v32 : valeur du pixel sur 32 bits

\param v8 : valeur sur 8 bits de la composante rouge du pixel */
/* Macro pour definir l'acces en ecriture a la composante Rouge d'un pixel */
#define PH_SetPixelRed(v32,v8) ((v32)=(v32)|((v8)<<16))

/**  \def PH_SetPixelGreen(v32,v8)
\brief Macro pour ecrire la composante Verte d'un pixel

\param v32 : valeur du pixel sur 32 bits

\param v8 : valeur sur 8 bits de la composante verte du pixel */
/* Macro pour definir l'acces en ecriture a la composante verte d'un pixel */
#define PH_SetPixelGreen(v32,v8)  ((v32)=(v32)|((v8)<<8))
/**  \def PH_SetPixelBlue(v32,v8)
\brief Macro pour ecrire la composante Bleue d'un pixel

\param v32 : valeur du pixel sur 32 bits

\param v8 : valeur sur 8 bits de la composante bleue du pixel */
/* Macro pour definir l'acces en ecriture a la composante bleue d'un pixel */
#define PH_SetPixelBlue(v32,v8) ((v32)=(v32)|((v8)<<0))

unsigned int ** ph_im8toim32(unsigned char** im, int nl, int nc);
#endif
