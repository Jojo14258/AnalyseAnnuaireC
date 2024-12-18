#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"
#include "type.h"

#define CHEMIN "annuaire_exemple.csv"
#define MAX_CLIENTS 100

int main() {

    Client client[10];  //Nombre de client dans le tableau de structure, ici 10

    // Ouvrir le fichier CSV
    FILE * fic = fopen(CHEMIN, "r");
    if (fic == NULL) {
        printf("Echec ouverture fichier.\n");
        exit(EXIT_FAILURE);
    }


    //étape 1 : enregister les clients existants dans le fichier csv > tableau de structure client

    Client clients[MAX_CLIENTS];
    int nb_clients = enregistrer_csv(fic, clients, MAX_CLIENTS);
    printf("\nNombre de clients lus : %d\n", nb_clients);


    int choix;
    do {
        printf("\nMenu de Gestion de l'Annuaire\n");
        printf("1. Afficher l'annuaire\n");
        printf("2. Ajouter un client\n");
        printf("3. Modifier un client\n");
        printf("4. Supprimer un client\n");
        printf("5. Rechercher un client\n");
        printf("6. Afficher les clients avec données manquantes\n");
        printf("7. Trier les clients par nom\n");
        printf("8. Sauvegarder et quitter\n");
        printf("Entrez votre choix: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: //étape 2 : afficher tous les clients
                afficher_clients(clients, nb_clients);
                break;

            case 2: //étape 3 : ajouter un client dans la structure + écrire sur le fichier csv
                ajouter_client(clients, &nb_clients, MAX_CLIENTS);
                break;

            case 3:
                //char telephone[15];
                //printf("Entrez le numéro de téléphone du client à modifier: ");
                //scanf("%s", telephone);
                //modifier un client
                break;

            case 4:
                //char telephone[15];
                //printf("Entrez le numéro de téléphone du client à supprimer: ");
                //scanf("%s", telephone);
                //supprimerClient(clients, &nombreClients, telephone);
                break;

            case 5:{
                char critere[50];
                int ligne_apparition[MAX_CLIENTS];
                for(int i=0; i<MAX_CLIENTS; i++){
                    ligne_apparition[i] = '\0';
                }
                char criteres[60]; //format : telephone, nom, prénom, mail
               // printf("Entrez le critère de recherche (nom, prénom, téléphone, mail): ");
                //scanf("%s", critere);
                printf("Entrez le nom que vous souhaitez rechercher: ");

                scanf("%s", critere);
                recherche_textuelle(MAX_CLIENTS, ligne_apparition, clients, critere); //retourne un tableau tab[MAX_CLIENTS] chaque element est une ligne
                printf("Voici les lignes dans lesquelles apparait ce que vous cherchez\n\n");
                for(int y=0; ligne_apparition[y] != '\0'; y++){
                    printf("Ligne %d \n", ligne_apparition[y]);

                }

                break;
                }
            case 6:
                //afficherClientsAvecDonneesManquantes(clients, nombreClients);
                break;

            case 7:
                //trierClientsParNom(clients, nombreClients);
                //printf("Clients triés par nom.\n");
                break;

            case 8:
                printf("Données sauvegardées. Au revoir!\n");
                break;

            default:
                printf("Choix invalide. Veuillez réessayer.\n");
        }
    } while (choix != 8);





    fclose(fic);
    return 0;
}
