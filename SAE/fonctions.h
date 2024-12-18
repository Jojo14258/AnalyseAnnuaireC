#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED

#include "type.h"

int enregistrer_csv (FILE *fic, Client *clients, int MAX_CLIENTS) ;
void afficher_clients(Client *clients, int nb_clients) ;
int ajouter_client(Client *clients, int *nb_clients, int max_clients);

int recherche_textuelle(int n, int *apparition[n], Client clients[], char motif[]);
int taille(char motif[]);
int est_correspondant(char carac1[], char carac2[]);


#endif // FONCTIONS_H_INCLUDED

