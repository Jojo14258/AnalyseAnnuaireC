#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "type.h"
#define MAX_CLIENTS 100





int enregistrer_csv(FILE *fic, Client *clients, int max_clients) {
    char ligne[300];
    int client_count = 0;

    while (fgets(ligne, sizeof(ligne), fic) && client_count < max_clients) {
        char *token;
        token = strtok(ligne, ",");

        // Lire les champs et les stocker
        if (token) strcpy(clients[client_count].prenom, token);
        token = strtok(NULL, ",");
        if (token) strcpy(clients[client_count].nom, token);
        token = strtok(NULL, ",");
        if (token) strcpy(clients[client_count].ville_cp, token);
        token = strtok(NULL, ",");
        if (token) strcpy(clients[client_count].telephone, token);
        token = strtok(NULL, ",");
        if (token) strcpy(clients[client_count].adresse_mel, token);
        token = strtok(NULL, ",");
        if (token) strcpy(clients[client_count].profession, token);
        token = strtok(NULL, ",");
        if (token) strcpy(clients[client_count].date_naissance, token);

        client_count++;
    }

    return client_count; // Retourne le nombre de clients lus
}


void afficher_clients(Client *clients, int nb_clients) {
    for (int i = 0; i < nb_clients; i++) {
        printf("\nClient %d:\n%s %s, %s\n%s, %s\n%s, %s\n",
            i + 1,
            clients[i].prenom,
            clients[i].nom,
            clients[i].ville_cp,
            clients[i].telephone,
            clients[i].adresse_mel,
            clients[i].profession,
            clients[i].date_naissance);
        }

}

int ajouter_client(Client *clients, int *nb_clients, int max_clients) {
    FILE * fic = fopen("annuaire_test.csv", "a");
    if (fic == NULL) {
        printf("Échec ouverture fichier.\n");
        exit(EXIT_FAILURE);
    }

    if (*nb_clients >= max_clients) {
        printf("Erreur : le tableau des clients est plein.\n");
        return 0;
    }

    printf("Ajout d'un nouveau client :\n");

    // Lecture des informations du nouveau client
    printf("Prénom : ");
    scanf("%69s", clients[*nb_clients].prenom);

    printf("Nom : ");
    scanf("%69s", clients[*nb_clients].nom);

    printf("Ville et CP : ");
    scanf(" %69[^\n]", clients[*nb_clients].ville_cp);

    printf("Téléphone : ");
    scanf("%69s", clients[*nb_clients].telephone);

    printf("Adresse e-mail : ");
    scanf("%69s", clients[*nb_clients].adresse_mel);

    printf("Profession : ");
    scanf("%69s", clients[*nb_clients].profession);

    printf("Date de naissance (jj/mm/aaaa) : ");
    scanf("%69s", clients[*nb_clients].date_naissance);

     if (fic) {
        fprintf(fic, "%s,%s,%s,%s,%s,%s,%s\n",
                clients[*nb_clients].prenom,
                clients[*nb_clients].nom,
                clients[*nb_clients].ville_cp,
                clients[*nb_clients].telephone,
                clients[*nb_clients].adresse_mel,
                clients[*nb_clients].profession,
                clients[*nb_clients].date_naissance);
    } else {
        printf("Erreur : impossible d'écrire dans le fichier.\n");
        return 0;
    }

    // Incrémenter le compteur de clients
    (*nb_clients)++;

    printf("Client ajouté avec succès.\n");
    return 1;
}



int recherche_textuelle(int n, int apparition[n], Client clients[], char motif[]){
    int longueur;
    int long_motif = taille(motif);
    int nb[n];
    int indice=0; //indice du tableau
    for(int i=0; i<n;i++){  //On parcourt les d'elements du tableau
        if(est_correspondant(clients[i].prenom, motif) == 0){ //Si tous les caracteres du motif correspondent
            apparition[indice] = i+1;  //On enregistre les lignes d'apparition dans un tableau
            indice++;
        }
    }
    return 1;
}


int est_correspondant(char carac1[], char motif[]){
        int y = 0;
        int nb = 0;
        int longueur = taille(carac1);
        int long_motif = taille(motif);
        while((y < longueur) && (y < long_motif)){  //Tant que les caracteres des 2 chaines ne sont pas tous parcourus...
            if(carac1[y] == motif[y]){
                nb += 1;
            }
            y++;
        }

        if(nb == long_motif){ //Si tous les caractères du motif correspondent
            return 0;
        }
        return 1; //False

}



int taille(char motif[]){
    int i = 0;
    while(motif[i] != '\0'){
        i++;
    }
    return i;
}


