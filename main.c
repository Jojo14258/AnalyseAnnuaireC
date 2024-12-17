#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"
#include "type.h"

#define CHEMIN "annuaire_exemple.csv"

int main() {
    CLIENT client[10];  //Nombre de client dans le tableau de structure, ici 10

    // Ouvrir le fichier CSV
    FILE * fic = fopen(CHEMIN, "r");
    if (fic == NULL) {
        printf("Échec ouverture fichier.\n");
        exit(EXIT_FAILURE);
    }

 
    //étape 1 : enregister les clients existants dans le fichier csv > tableau de structure client
    enregistrer_csv (fic, client);



    printf("%d", recherche_textuelle(10, client, "Remy"));

    int choix;
    do {
        printf("\nMenu de Gestion de l'Annuaire\n");
        printf("1. Afficher tous les clients\n");
        printf("2. Ajouter un nouveau client\n");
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
                for (int i = 0; i < 10; i++) {
                    printf("client %d : ", i);
                    afficherClient(client[i]);
                }
                break;

            case 2: //étape 3 : ajouter un client dans la structure + écrire sur le fichier csv
                ajouter_client(client, fic);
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

            case 5:
                //char critere[50];
                //printf("Entrez le critère de recherche (nom, prénom, téléphone, mél): ");
                //scanf("%s", critere);
                //rechercherClient(clients, nombreClients, critere);
                break;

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