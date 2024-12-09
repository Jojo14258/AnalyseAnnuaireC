#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED
#include "type.h"

#include <stdio.h>

void enregistrer_csv (FILE *fic, CLIENT *clients) ;
void afficherClient(CLIENT client[]) ;

int recherche_textuelle(int n, CLIENT clients[], char motif[]);
int taille(char motif[]);
int est_correspondant(char carac1[], char carac2[]);
#endif // FONCTIONS_H_INCLUDED


