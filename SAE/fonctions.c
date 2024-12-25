#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "type.h"
#define MAX_CLIENTS 5001;




int taille(char motif[]){
    /**
    * @param[in] motif: chaîne de caractères
    * @pre motif est une chaîne de caractères valide
    * @post Renvoie la longueur de motif
    * @return int
    */
    int i = 0;
    while(motif[i] != '\0'){
        i++;
    }
    return i;
}
int calculer_age(char date_aujourdhui[], char date_nais[]){
    /**
    * @param[in] date_aujourdhui: chaîne de caractères
    * @param[in] date_nais: chaîne de caractères
    * @pre date_aujourdhui est une chaîne valide représentant une date au format "JJ/MM/AAAA"
    * @pre date_nais est une chaîne valide représentant une date au format "JJ/MM/AAAA"
    * @post Calcule l'âge en années à partir de la date de naissance (date_nais) et de la date actuelle (date_aujourdhui)
    * @post Si l'anniversaire n'est pas encore passé dans l'année courante, l'âge est réduit de 1
    * @return int, représentant l'âge calculé
    * Réalisé par Jordan
    */
    int jour_aujourdhui, mois_aujourdhui, annee_aujourdhui;
    int jour_nais, mois_nais, annee_nais;

    // Extraction des dates
    sscanf(date_aujourdhui, "%d/%d/%d", &jour_aujourdhui, &mois_aujourdhui, &annee_aujourdhui);
    sscanf(date_nais, "%d/%d/%d", &jour_nais, &mois_nais, &annee_nais);
    int age = annee_aujourdhui - annee_nais;
    // cas ou l'anniv n'est pas encore passé
    if (mois_aujourdhui < mois_nais || (mois_aujourdhui == mois_nais && jour_aujourdhui < jour_nais)) {
        age--;  // Réduire l'âge de 1 an
    }

    return age;

}

int est_correspondant(char carac1[], char motif[]){
    /**
     * @param[in] carac1: chaîne de caractères
     * @param[in] motif: chaîne de caractères
     * @pre carac1 et motif sont des chaînes de caractères valides
     * @post Renvoie 1 si carac1 et motif correspondent exactement, 0 sinon
     * @return 1 ou 0
     */
        int y = 0;
        int longueur = taille(carac1);
        int long_motif = taille(motif);
        if(long_motif == 0){  //Si le motif est vide
            return 1;
        }
        else if(longueur != long_motif){  //Les motifs pas de même longueurs ne correspondent pas
            return 0;
        }
        while(y < longueur){  //Tant que les caracteres des 2 chaines ne sont pas tous parcourus...
            if(carac1[y] != motif[y]){  //Si un des caractères ne correspond pas..
                return 0;
            }
            y++;
        }
        return 1;
}

int est_correspondant_FILTRE(char carac1[], char motif[]){
    /**
    * @param[in] carac1: chaîne de caractères
    * @param[in] motif: chaîne de caractères
    * @pre carac1 et motif sont des chaînes de caractères valides
    * @post Renvoie 1 si motif correspond partiellement à carac1, 0 sinon
    * @return 1 ou 0
    */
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
            return 1;
        }
        return 0; //False

}

int enregistrer_csv (FILE *fic, Client *clients, int clients_maxi, char date_execution[]){
    /**
    * @param[in] fic: pointeur vers un FILE
    * @param[in,out] clients: tableau de structures Client
    * @param[in] clients_maxi: int
    * @param[in] date_execution: chaîne de caractères
    * @pre fic est un fichier valide ouvert en lecture
    * @pre clients est un tableau de structures Client contenant au moins clients_maxi éléments
    * @pre date_execution est une chaîne valide représentant une date au format "JJ/MM/AAAA"
    * @post Alloue dynamiquement de la mémoire pour les champs des clients (prénom, nom, ville, etc.) et remplit les champs avec les données extraites du fichier fic
    * @post Calcule et attribue l'âge des clients en utilisant date_execution et leur date de naissance, si renseignée
    * @post Initialise l'âge à "NA" (non disponible) si la date de naissance n'est pas renseignée
    * @return int, représentant le nombre de clients ajoutés dans la structure
    * Fonction réalisé par Jordan
    */
    //Cette fonction ajoute par effet de bord les données de l'annuaire.csv à la structure client.
    char ligne[300];

    int client_index = 0;

    while (fgets(ligne, sizeof(ligne), fic) && client_index < clients_maxi) {
        int index = 0;
        char temp[70];

        // Recupération du premier champ (prenom)
        int i = 0;
        while (ligne[index] != ',' && ligne[index] != '\n') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].prenom = calloc(strlen(temp) + 1, sizeof(char)); //Taille du tableau dynamique
        strcpy(clients[client_index].prenom, temp);
        index++;
        i = 0;

         // Recupération du 2ème champ (nom)
        while (ligne[index] != ',' && ligne[index] != '\n') {   //
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].nom = calloc(strlen(temp) + 1, sizeof(char));
        strcpy(clients[client_index].nom, temp);
        index++;
        i = 0;

        if(ligne[index] == ','){  //Cas spécial :Si il y a ni ville ni code postal
            clients[client_index].ville = calloc(1, sizeof(char));
            clients[client_index].cp = calloc(1, sizeof(char));
            strcpy(clients[client_index].ville, "");
            strcpy(clients[client_index].cp, "");

        }
        else{
            //Récupération du 3ème champ (Ville)
            while((ligne[index] != ' ') || ((ligne[index+1] > 'A') && (ligne[index+1] < 'Z'))) { //Cas spécial : recupérer les villes à plusieurs mots (ex : ST Etienne)
                temp[i++] = ligne[index++];
                }
            temp[i] = '\0';
            clients[client_index].ville = calloc(strlen(temp) + 1, sizeof(char));
            strcpy(clients[client_index].ville, temp);
            index++;
            i = 0;
            //Récupération du 4ème champ (code postal)
            while (ligne[index] != ',' && ligne[index] != '\n') {   //
                temp[i++] = ligne[index++];
            }
            temp[i] = '\0';
            clients[client_index].cp = calloc(strlen(temp) + 1, sizeof(char));
            strcpy(clients[client_index].cp, temp);
            i = 0;

        }

        index++;
        //Récupération du 5ème champ (telephone)
        while (ligne[index] != ',' && ligne[index] != '\n') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].telephone = calloc(strlen(temp) + 1, sizeof(char));
        strcpy(clients[client_index].telephone, temp);
        index++;
        i = 0;

        //recupération du 6ème champ (email)
        while (ligne[index] != ',' && ligne[index] != '\n') {   //
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].adresse_mel = calloc(strlen(temp) + 1, sizeof(char));
        strcpy(clients[client_index].adresse_mel, temp);
        index++;
        i = 0;

        //Récupération du 7ème champ (profession)
        while (ligne[index] != ',' && ligne[index] != '\n') {   //
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].profession = calloc(strlen(temp) + 1, sizeof(char));
        strcpy(clients[client_index].profession, temp);
        index++;
        i = 0;
        //Récupération du 8ème champ (date de naissance)
        while (ligne[index] != ',' && ligne[index] != '\n') {   //
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(clients[client_index].date_naissance, temp);
        index++;
        i = 0;
        strcpy(clients[client_index].age, "NA\0");
        if(clients[client_index].date_naissance[0] != '\0'){ //Calcul de l'âge si la date de naissance est renseignée
            int age = calculer_age(date_execution, clients[client_index].date_naissance);
            snprintf(clients[client_index].age, 4, "%d", age); // Conversion de l'âge en chaine de caractere
        }

        client_index++;
    }
    return client_index;
}



void demander_date(char *date){
    /**
    * @param[out] date: chaîne de caractères
    * @pre date est un pointeur valide vers une zone mémoire pouvant contenir au moins 11 caractères
    * @post Remplit date avec une date valide entrée par l'utilisateur au format "JJ/MM/AAAA"
    * @post Vérifie que la date est valide (jour ≤ 31, mois ≤ 12, taille exacte de 10 caractères)
    * Réalisé par Jordan
    */
    int jour = 0, mois = 0, annee = 0;
    printf("Veuillez entrer la date a laquelle vous avez ouvert ce programme. \n(format : 'JJ/MM/AAAA' Exemple:'01/05/2024') :\n");
    scanf("%s", date);
    sscanf(date, "%d/%d/%d", &jour, &mois, &annee); //On récupère les chiffres à part
    while((taille(date) != 10) || (mois > 12) || (jour > 31)){

        printf("Date invalide. Reessayez (format : JJ/MM/AAAA) : ");
        scanf("%s", date);
        sscanf(date, "%d/%d/%d", &jour, &mois, &annee);  // Relecture après chaque tentative
    }
}



void viderBuffer(){
    /**
     * @post Vide le buffer d'entrée standard
     Realisé par Jordan
     */
    int c = 0;
    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
}

void afficher_clients(Client *clients, int nb_clients) {
    /**
     * @param[in] clients: tableau de structures Client
     * @param[in] nb_clients: int
     * @pre nb_clients ≥ 0
     * @post Affiche les informations des nb_clients premiers éléments du tableau clients
     * Realisé par Jordan et Leia
     */
    for (int i = 0; i < nb_clients; i++) {
        printf("\nClient %d:\nPrenom: %s\nNom: %s\nVille: %s\nCode Postal: %s\nTelephone: %s\nEmail: %s\nMetier: %s\nDate Naisssance: %s (%s ans)\n",
            i + 1,
            clients[i].prenom,
            clients[i].nom,
            clients[i].ville,
            clients[i].cp,
            clients[i].telephone,
            clients[i].adresse_mel,
            clients[i].profession,
            clients[i].date_naissance,
            clients[i].age);
        }

}


int ajouter_client(Client *clients, int *nb_clients, int max_clients) {
    /**
     * @param[in,out] clients: tableau de structures Client
     * @param[in,out] nb_clients: pointeur vers un int
     * @param[in] max_clients: int
     * @pre nb_clients < max_clients
     * @post Ajoute un nouveau client dans clients et met à jour nb_clients
     * @post Les données du nouveau client sont ajoutées dans le fichier "annuaire_test.csv"
     * @return 1 si l'opération a réussi, 0 sinon
     * Realisé par Leia
     */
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

    printf("Ville : ");
    scanf(" %69[^\n]", clients[*nb_clients].ville);

    printf("CP : ");
    scanf(" %69[^\n]", clients[*nb_clients].cp);

    printf("Téléphone : ");
    scanf("%69s", clients[*nb_clients].telephone);

    printf("Adresse e-mail : ");
    scanf("%69s", clients[*nb_clients].adresse_mel);

    printf("Profession : ");
    scanf("%69s", clients[*nb_clients].profession);

    printf("Date de naissance (jj/mm/aaaa) : ");
    scanf("%69s", clients[*nb_clients].date_naissance);

     if (fic) {
        fprintf(fic, "%s,%s,%s %s,%s,%s,%s,%s\n",
                clients[*nb_clients].prenom,
                clients[*nb_clients].nom,
                clients[*nb_clients].ville,
                clients[*nb_clients].cp,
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



int recherche_textuelle(int n, int apparition[n], Client clients[], char num_tel[], char nom[], char prenom[], char email[]){
    /**
     * @param[in] n: int
     * @param[out] apparition: tableau d'entiers
     * @param[in] clients: tableau de structures Client
     * @param[in] num_tel: chaîne de caractères
     * @param[in] nom: chaîne de caractères
     * @param[in] prenom: chaîne de caractères
     * @param[in] email: chaîne de caractères
     * @pre n > 0
     * @post Remplit apparition avec les indices des clients correspondant aux critères de recherche
     * @return 0
     * Realisé par Jordan
     */
    int indice=0; //indice du tableau
    for(int i=0; i<n;i++){  //On parcourt les d'elements du tableau
        if((est_correspondant(clients[i].telephone, num_tel) && (est_correspondant(clients[i].nom, nom)) && (est_correspondant(clients[i].prenom, prenom)) && (est_correspondant(clients[i].adresse_mel, email)))){ //Si tous les caracteres du motif correspondent
            apparition[indice] = i+1;  //On enregistre les lignes d'apparition dans un tableau
            indice++;
        }
    }
    return 0;
}



int recherche_textuelle_FILTRE(int n, int apparition[n], Client clients[], char nom[], char prenom[], char metier[], char cp[], char age[]){
    /**
     * @param[in] n: int
     * @param[out] apparition: tableau d'entiers
     * @param[in] clients: tableau de structures Client
     * @param[in] nom: chaîne de caractères
     * @param[in] prenom: chaîne de caractères
     * @param[in] metier: chaîne de caractères
     * @param[in] cp: chaîne de caractères
     * @pre n > 0
     * @post Remplit apparition avec les indices des clients correspondant aux critères de recherche filtrés
     * @return 1
     * Realisé par Jordan
     */
    int indice=0; //indice du tableau
    for(int i=0; i<n;i++){  //On parcourt les d'elements du tableau
        if((est_correspondant_FILTRE(clients[i].nom, nom)) && (est_correspondant_FILTRE(clients[i].prenom, prenom)) && (est_correspondant_FILTRE(clients[i].profession, metier)) && (est_correspondant_FILTRE(clients[i].cp, cp)) && (est_correspondant_FILTRE(clients[i].age, age))){ //Si tous les caracteres du motif correspondent
            apparition[indice] = i+1;  //On enregistre les lignes d'apparition dans un tableau
            indice++;
        }
    }
    return 1;
}

void retirer_RLigne(char texte[]){
    /**
     * @param[in,out] texte: chaîne de caractères
     * @pre texte est une chaîne de caractères valide
     * @post Supprime le caractère '\n' final de texte s'il existe
     * Realisé par Jordan
     */
    int longueur = strlen(texte);

    if (longueur > 0 && texte[longueur - 1] == '\n') {    // Vérifier s'il y a un '\n' à la fin et le supprimer
        texte[longueur - 1] = '\0'; // Remplacer le retour à la ligne par '\0'
    }
}









