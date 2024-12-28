#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED

#include "type.h"

int compterLignesCSV(FILE *fichier);
void enregistrer_csv (FILE *fic, Client *clients, int clients_maxi, char date_execution[]);
int calculer_age(char date_aujourdhui[], char date_nais[]);
void demander_date(char *date);
void afficher_client(Client *clients, int ligne);
int ajouter_client(Client *clients, int *nb_clients, int max_clients);
void retirer_RLigne(char texte[]);
void viderBuffer();
void recherche_textuelle(int n, int apparition[n+1], Client clients[], char num_tel[], char nom[], char prenom[], char email[]);
void recherche_textuelle_FILTRE(int n, int apparition[n+1], Client clients[], char nom[], char prenom[], char metier[], char cp[], char age[]);
void recherche_donnee_vide(int n, int apparition[n+1], Client clients[]);
int taille(char motif[]);
int est_correspondant(char carac1[], char carac2[]);
int est_correspondant_FILTRE(char carac1[], char motif[]);

#endif // FONCTIONS_H_INCLUDED

