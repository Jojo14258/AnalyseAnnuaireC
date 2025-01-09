#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED

#include "type.h"

int compterLignesCSV(FILE *fichier);
void enregistrer_csv (FILE *fic, Client *clients, int clients_maxi, char date_execution[]);
int calculer_age(char date_aujourdhui[], char date_nais[]);
void demander_date(char *date);
void afficher_client(Client *clients, int ligne);
int ajouter_client(Client **clients, int *nb_clients, char date_ouverture[]);
void retirer_RLigne(char texte[]);
void viderBuffer();
int recherche_textuelle(int nb, Client clients[], char num_tel[], char nom[], char prenom[], char email[]);
void recherche_textuelle_FILTRE(int nb, int apparition[nb+1], Client clients[], char nom[], char prenom[], char metier[], char cp[], char age[]);
void recherche_donnee_vide(int nb, int apparition[nb+1], Client clients[]);
int est_correspondant_FILTRE(char carac1[], char motif[]);


void modifier_client(Client *clients, int nb_clients, char date_ouverture[]);
void supprimer_client(Client **clients, int *nb_clients);
void sauvegarder_clients(FILE *fic, Client* clients, int nb_clients);
int comparer_clients(const void *a, const void *b, const char *critere);
void trier_clients(Client *clients, int nb_clients, const char *critere);
void afficher_avec_tri(Client *clients, int nb_clients);



#endif // FONCTIONS_H_INCLUDED

