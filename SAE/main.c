#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"
#include "type.h"

#define CHEMIN "annuaire_exemple.csv"
#define MAX_CLIENTS 5001


int main() {
    char date_ouverture[11] = "00/00/0000";

    // Ouvrir le fichier CSV
    FILE * fic = fopen(CHEMIN, "r");
    if (fic == NULL) {
        printf("Echec ouverture fichier.\n");
        exit(EXIT_FAILURE);
    }

    demander_date(date_ouverture);
    //étape 1 : enregister les clients existants dans le fichier csv > tableau de structure client

    Client clients[MAX_CLIENTS];
    int nb_clients = enregistrer_csv(fic, clients, MAX_CLIENTS, date_ouverture);
    printf("\nNombre de clients lus : %d\n", nb_clients);
    int choix;
    do {
        printf("\nMenu de Gestion de l'Annuaire\n");
        printf("1. Afficher l'annuaire\n");
        printf("2. Ajouter un client\n");
        printf("3. Modifier un client\n");
        printf("4. Supprimer un client\n");
        printf("5. Rechercher un client\n");
        printf("6. Rechercher un/des clients avec filtre\n");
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
                char num_tel[50];
                char nom[50];
                char prenom[50];
                char email[50];
                int ligne_apparition[MAX_CLIENTS];
                for(int i=0; i<MAX_CLIENTS; i++){
                    ligne_apparition[i] = '\0';
                }
               // printf("Entrez le critère de recherche (nom, prénom, téléphone, mail): ");
                //scanf("%s", critere);
                viderBuffer();
                printf("Saisissez le numero de telephone (obligatoire) : \n");

                fgets(num_tel, 51, stdin);
                while(num_tel[0] == '\n'){   //Si l'utilisateur n'a pas saisi de numéro de téléphone
                    printf("Vous devez saisir un num de tel : \n");
                    fgets(num_tel, 51, stdin);
                }
                retirer_RLigne(num_tel);
                printf("Saisissez le nom (Optionnel - Faire 'Entree' pour ne rien saisir) : \n");
                fgets(nom, 51, stdin);
                retirer_RLigne(nom);
                printf("Saisissez le prenom (Optionnel - Faire 'Entree' pour ne rien saisir) : \n");
                fgets(prenom, 51, stdin);
                retirer_RLigne(prenom);
                printf("Saisissez l'email (Optionnel - Faire 'Entree' pour ne rien saisir) : \n");
                fgets(email, 51, stdin);
                retirer_RLigne(email);
                //printf("\n %s %s %s %s \n", num_tel, nom, prenom, email);
                //printf("\n %d %d %d %d \n", taille(num_tel), taille(nom), taille(prenom), taille(email));
                recherche_textuelle(MAX_CLIENTS, ligne_apparition, clients, num_tel, nom, prenom, email); //retourne un tableau tab[MAX_CLIENTS] chaque element est une ligne
                printf("Voici les lignes dans lesquelles apparait ce que vous cherchez\n\n");
                for(int y=0; ligne_apparition[y] != '\0'; y++){
                    printf("Ligne %d \n", ligne_apparition[y]);

                }
                break;
                }
            case 6:{
                char nom[50];
                char prenom[50];
                char metier[50];
                char cp[15];
                char age[6];
                int ligne_apparition[MAX_CLIENTS];
                for(int i=0; i<MAX_CLIENTS; i++){
                    ligne_apparition[i] = '\0';
                }
                viderBuffer();
                printf("Saisissez le nom (Optionnel - Faire 'Entree' pour ne rien saisir) : \n");
                fgets(nom, 51, stdin);
                retirer_RLigne(nom);
                printf("Saisissez le prenom (Optionnel - Faire 'Entree' pour ne rien saisir) : \n");
                fgets(prenom, 51, stdin);
                retirer_RLigne(prenom);
                printf("Saisissez la profession (Optionnel - Faire 'Entree' pour ne rien saisir) : \n");
                fgets(metier, 51, stdin);
                retirer_RLigne(metier);
                printf("Saisissez le code postal (Optionnel - Faire 'Entree' pour ne rien saisir) : \n");
                fgets(cp, 16, stdin);
                retirer_RLigne(cp);
                printf("Saisissez l'age (Optionnel - Faire 'Entree' pour ne rien saisir) : \n");
                fgets(age, 16, stdin);
                retirer_RLigne(age);
                recherche_textuelle_FILTRE(MAX_CLIENTS, ligne_apparition, clients, nom, prenom, metier, cp, age); //retourne un tableau tab[MAX_CLIENTS] chaque element est une ligne
                printf("Voici les lignes dans lesquelles apparait ce que vous cherchez\n\n");
                for(int y=0; ligne_apparition[y] != '\0'; y++){
                    printf("Ligne %d \n", ligne_apparition[y]);

                }
                }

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
