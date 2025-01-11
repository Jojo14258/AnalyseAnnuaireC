#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "type.h"


int calculer_age(char date_execution[], char date_nais[]){
    /**
    * @param[in] date_execution: chaîne de caractères
    * @param[in] date_nais: chaîne de caractères
    * @pre date_execution est une chaîne valide représentant une date au format "JJ/MM/AAAA"
    * @pre date_nais est une chaîne valide représentant une date au format "JJ/MM/AAAA"
    * @post Calcule l'âge en années à partir de la date de naissance (date_nais) et de la date actuelle (date_execution)
    * @post Si l'anniversaire n'est pas encore passé dans l'année courante, l'âge est réduit de 1
    * @return int, représentant l'âge calculé
    * Réalisé par Jordan
    */

    int jour_aujourdhui, mois_aujourdhui, annee_aujourdhui;
    int jour_nais, mois_nais, annee_nais;

    // Extraction des dates
    sscanf(date_execution, "%d/%d/%d", &jour_aujourdhui, &mois_aujourdhui, &annee_aujourdhui);
    sscanf(date_nais, "%d/%d/%d", &jour_nais, &mois_nais, &annee_nais);
    int age = annee_aujourdhui - annee_nais;
    // cas ou l'anniv n'est pas encore passé
    if (mois_aujourdhui < mois_nais || (mois_aujourdhui == mois_nais && jour_aujourdhui < jour_nais)) {
        age--;  // Réduire l'âge de 1 an
    }

    return age;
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

    while((strlen(date) != 10) || (mois > 12) || (jour > 31)){
        printf("Date invalide. Reessayez (format : JJ/MM/AAAA) : ");
        scanf("%s", date);
        sscanf(date, "%d/%d/%d", &jour, &mois, &annee);  // Relecture après chaque tentative
    }
}

int compterLignesCSV(FILE *fic) {
    /**
     * @param[in] fic: pointeur vers un FILE
     * @pre fic est un fichier valide ouvert en lecture
     * @post Calcule et renvoie le nombre de lignes (y compris la dernière ligne si elle ne se termine pas par un saut de ligne) dans le fichier
     * @return int, représentant le nombre total de lignes dans le fichier
     * Réalisé par Jordan
     */

    int compteurLignes = 0;
    char caractere;
    int derniereLigneNonVide = 0;

    while ((caractere = fgetc(fic)) != EOF) {
        if (caractere == '\n') {
            compteurLignes++;
            derniereLigneNonVide = 0; // On a vu un saut de ligne
        } else {
            derniereLigneNonVide = 1; // On a vu un caractère non vide
        }
    }

    // Si le fichier ne se termine pas par un saut de ligne, compter la dernière ligne
    if (derniereLigneNonVide) {
        compteurLignes++;
    }

    return compteurLignes;
}

void enregistrer_csv (FILE *fic, Client *clients, int clients_maxi, char date_execution[]){
    /**
     * @param[in,out] fic: pointeur vers un fichier ouvert en mode lecture
     * @param[in,out] clients: tableau de structures Client
     * @param[in] clients_maxi: int, nombre maximal de clients pouvant être stockés
     * @param[in] date_execution: chaîne de caractères représentant une date
     * @pre fic est un fichier ouvert contenant des données CSV avec des colonnes
     *      prénom, nom, ville, code postal, téléphone, adresse email, profession,
     *      et date de naissance ; clients est un tableau initialisé avec
     *      une capacité suffisante ; clients_maxi > 0.
     * @post Met à jour le tableau clients avec les données du fichier fic.
     *       Calcule et ajoute l'âge basé sur la date de naissance et la date d'exécution
     *       pour chaque client.
     * Réalisé par Jordan
     */
    //Cette fonction ajoute par effet de bord les données de l'annuaire.csv à la structure client.

    char ligne[300];
    int client_index = 0;

    while (fgets(ligne, sizeof(ligne), fic) && client_index < clients_maxi) {
        int index = 0;
        char temp[70];
         int i = 0;

        // prenom
        while (ligne[index] != ',' && ligne[index] != '\n') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].prenom = calloc(strlen(temp) + 1, sizeof(char)); //Taille du tableau dynamique
        strcpy(clients[client_index].prenom, temp);
        index++;
        i = 0;

         //nom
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
            //ville
            while((ligne[index] != ' ') || ((ligne[index+1] > 'A') && (ligne[index+1] < 'Z'))) { //Cas spécial : recupérer les villes à plusieurs mots (ex : ST Etienne)
                temp[i++] = ligne[index++];
                }
            temp[i] = '\0';
            clients[client_index].ville = calloc(strlen(temp) + 1, sizeof(char));
            strcpy(clients[client_index].ville, temp);
            index++;
            i = 0;

            //code postal
            while (ligne[index] != ',' && ligne[index] != '\n') {   //
                temp[i++] = ligne[index++];
            }
            temp[i] = '\0';
            clients[client_index].cp = calloc(strlen(temp) + 1, sizeof(char));
            strcpy(clients[client_index].cp, temp);
            i = 0;

        }
        index++;

        //telephone
        while (ligne[index] != ',' && ligne[index] != '\n') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].telephone = calloc(strlen(temp) + 1, sizeof(char));
        strcpy(clients[client_index].telephone, temp);
        index++;
        i = 0;

        //email
        while (ligne[index] != ',' && ligne[index] != '\n') {   //
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].adresse_mel = calloc(strlen(temp) + 1, sizeof(char));
        strcpy(clients[client_index].adresse_mel, temp);
        index++;
        i = 0;

        //profession
        while (ligne[index] != ',' && ligne[index] != '\n') {   //
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        clients[client_index].profession = calloc(strlen(temp) + 1, sizeof(char));
        strcpy(clients[client_index].profession, temp);
        index++;
        i = 0;

        //date de naissance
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

void viderBuffer(){
    /**
     * @post Vide le buffer d'entrée standard
     * Realisé par Jordan
     */
    int c = 0;
    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
}

void afficher_client(Client *clients, int ligne){
    /**
    * @param[in] clients: tableau de structures Client
    * @param[in] ligne: int, numéro de la ligne du client à afficher (1-indexé)
    * @pre clients est un tableau contenant des structures Client initialisées.
    *      1 ≤ ligne ≤ nombre total de clients dans le tableau.
    * @post Affiche les informations du client spécifié par le paramètre ligne
    *       dans la console, y compris prénom, nom, ville, code postal,
    *       téléphone, email, profession, date de naissance, et âge.
    * Realisé par Jordan
    */

    printf("\nClient %d:\nPrenom: %s\nNom: %s\nVille: %s\nCode Postal: %s\nTelephone: %s\nEmail: %s\nMetier: %s\nDate Naisssance: %s (%s ans)\n",
    ligne,
    clients[ligne-1].prenom,
    clients[ligne-1].nom,
    clients[ligne-1].ville,
    clients[ligne-1].cp,
    clients[ligne-1].telephone,
    clients[ligne-1].adresse_mel,
    clients[ligne-1].profession,
    clients[ligne-1].date_naissance,
    clients[ligne-1].age);
}


int recherche_textuelle(int nb, Client clients[], char num_tel[], char nom[], char prenom[], char email[]){
    /**
     * @param[in] nb : int
     * @param[in] clients : [Client]
     * @param[in] num_tel, nom, prenom, email : [char]
     * @pre clients est un tableau de taille nb contenant des éléments de type Client.
     * Les champs de Client incluent `telephone`, `nom`, `prenom`, et `adresse_mel`, qui sont des chaînes de caractères valides.
     * Les paramètres num_tel, nom, prenom, et email sont des motifs de recherche (num_tel ne peut pas être vide, tandis
     * que les autres peuvent être vides (chaine de caractère ayant pour unique élément le caractere nul) pour ignorer un critère).
     * @post Renvoie la ligne (commençant à 1) du premier élément de clients correspondant à tous les critères fournis.
     * Si aucun élément ne correspond, renvoie -1.
     * Réalisé par Jordan
     */

    for(int i=0; i<nb;i++){  //On parcourt les d'elements du tableau
        if ((strcasecmp(clients[i].telephone, num_tel) == 0 || (num_tel[0] == '\0')) &&  //Remarque : On recherche sans numero de telephone dans ajouter_client() et modifier_client()
        ((strcasecmp(clients[i].nom, nom) == 0) || nom[0] == '\0') &&
        ((strcasecmp(clients[i].prenom, prenom) == 0) || prenom[0] == '\0') &&
        ((strcasecmp(clients[i].adresse_mel, email) == 0) || email[0] == '\0')) { // Si tous les critères correspondent
            return i + 1;  // Renvoie la ligne correspondante
        }
    }
    return -1;
}

int ajouter_client(Client **clients, int *nb_clients, char date_execution[]) {
    /**
     * @param[in,out] clients : [Client**]
     * @param[in,out] nb_clients : int*
     * @param[in] date_execution : [char]
     * @pre `clients` pointe vers un tableau de structures `Client` pré-alloué ou nul.
     *      `nb_clients` est un pointeur vers le nombre actuel de clients dans le tableau.
     *      `date_execution` est une chaîne de caractères valide au format "JJ/MM/AAAA".
     * @post Ajoute un nouveau client au tableau pointé par `clients`.
     *       Les informations du client sont saisies auprès de l'utilisateur :
     *       - `telephone` est obligatoire, tous les autres champs sont optionnels.
     *       - Les champs sont alloués dynamiquement pour stocker les données.
     *       - Si `date_naissance` est renseignée, le champ `age` est calculé et rempli.
     *       Renvoie `1` en cas de succès, `0` en cas d'échec (ouverture fichier, allocation mémoire, etc.).
     * Réalisé par Leia
    */

    int age;
    char num_tel[50], nom[50], prenom[50], email[50], metier[50], ville[51], cp[15], date_naissance[11];

    printf("Ajout d'un nouveau client :\n");

    // Réallocation de mémoire pour le tableau de clients
    Client *temp = realloc(*clients, (*nb_clients + 1) * sizeof(Client));
    if (temp == NULL) {
        printf("Echec de la reallocation memoire.\n");
        return 0;
    }
    *clients = temp;

    // Lecture des informations du nouveau client
    //telephone
    printf("Entrez le numero de telephone (obligatoire) :\n");
    viderBuffer();
    fgets(num_tel, sizeof(num_tel), stdin);
    while(num_tel[0] == '\n') { // Si l'utilisateur n'a pas saisi de numéro de téléphone
        printf("Vous devez saisir un numero de telephone :\n");
        fgets(num_tel, sizeof(num_tel), stdin);
    }
    retirer_RLigne(num_tel);
    while((recherche_textuelle(*nb_clients, *clients, num_tel, "","","")) != -1) { // Si l'utilisateur a saisi un numéro de téléphone qui existe déjà
        printf("Le numero de telephone existe deja ! Reecrivez le :\n");
        fgets(num_tel, sizeof(num_tel), stdin);
        retirer_RLigne(num_tel);
    }
    (*clients)[*nb_clients].telephone = calloc(strlen(num_tel) + 1, sizeof(char));
    if ((*clients)[*nb_clients].telephone == NULL) {
        printf("Echec d'allocation memoire pour le telephone.\n");
        return 0;
    }
    strcpy((*clients)[*nb_clients].telephone, num_tel);

    //email
    printf("Saisissez l'email (Optionnel - Faire 'Entree' pour ne rien saisir) :\n");
    fgets(email, sizeof(email), stdin);
    retirer_RLigne(email);
    while((recherche_textuelle(*nb_clients, *clients, "", "", "", email)) != -1) { // Si l'utilisateur a saisi un email qui existe déjà
        printf("L'email existe deja ! Reecrivez le :\n");
        fgets(email, sizeof(email), stdin);
        retirer_RLigne(email);
    }
    (*clients)[*nb_clients].adresse_mel = calloc(strlen(email) + 1, sizeof(char));
    if ((*clients)[*nb_clients].adresse_mel == NULL) {
        printf("Echec d'allocation memoire pour l'email.\n");
        return 0;
    }
    strcpy((*clients)[*nb_clients].adresse_mel, email);

    //nom
    printf("Saisissez le nom (Optionnel - Faire 'Entree' pour ne rien saisir) :\n");
    fgets(nom, sizeof(nom), stdin);
    retirer_RLigne(nom);
    (*clients)[*nb_clients].nom = calloc(strlen(nom) + 1, sizeof(char));
    if ((*clients)[*nb_clients].nom == NULL) {
        printf("Echec d'allocation memoire pour le nom.\n");
        return 0;
    }
    strcpy((*clients)[*nb_clients].nom, nom);

    //prenom
    printf("Saisissez le prenom (Optionnel - Faire 'Entree' pour ne rien saisir) :\n");
    fgets(prenom, sizeof(prenom), stdin);
    retirer_RLigne(prenom);
    (*clients)[*nb_clients].prenom = calloc(strlen(prenom) + 1, sizeof(char));
    if ((*clients)[*nb_clients].prenom == NULL) {
        printf("Echec d'allocation memoire pour le prenom.\n");
        return 0;
    }
    strcpy((*clients)[*nb_clients].prenom, prenom);

    //profession
    printf("Saisissez la profession (Optionnel - Faire 'Entree' pour ne rien saisir) :\n");
    fgets(metier, sizeof(metier), stdin);
    retirer_RLigne(metier);
    (*clients)[*nb_clients].profession = calloc(strlen(metier) + 1, sizeof(char));
    if ((*clients)[*nb_clients].profession == NULL) {
        printf("Echec d'allocation memoire pour la profession.\n");
        return 0;
    }
    strcpy((*clients)[*nb_clients].profession, metier);

    //code postal
    printf("Saisissez le code postal (Optionnel - Faire 'Entree' pour ne rien saisir) :\n");
    fgets(cp, sizeof(cp), stdin);
    retirer_RLigne(cp);
    (*clients)[*nb_clients].cp = calloc(strlen(cp) + 1, sizeof(char));
    if ((*clients)[*nb_clients].cp == NULL) {
        printf("Echec d'allocation memoire pour le code postal.\n");
        return 0;
    }
    strcpy((*clients)[*nb_clients].cp, cp);

    //ville
    printf("Saisissez la ville (Optionnel - Faire 'Entree' pour ne rien saisir) :\n");
    fgets(ville, sizeof(ville), stdin);
    retirer_RLigne(ville);
    (*clients)[*nb_clients].ville = calloc(strlen(ville) + 1, sizeof(char));
    if ((*clients)[*nb_clients].ville == NULL) {
        printf("Echec d'allocation memoire pour la ville.\n");
        return 0;
    }
    strcpy((*clients)[*nb_clients].ville, ville);

    //date de naissance
    printf("Saisissez la date de naissance (Optionnel - Faire 'Entree' pour ne rien saisir) :\n");
    fgets(date_naissance, sizeof(date_naissance), stdin);
    retirer_RLigne(date_naissance);
    strncpy((*clients)[*nb_clients].date_naissance, date_naissance, sizeof((*clients)[*nb_clients].date_naissance));
    strcpy((*clients)[*nb_clients].age, "NA"); // Par défaut, l'âge est initialisé comme non présent
    if(date_naissance[0] != '\0'){ //Si l'utilisateur a bien entré une date de naissance
        age = calculer_age(date_execution, (*clients)[*nb_clients].date_naissance);
        snprintf((*clients)[*nb_clients].age, 4, "%d", age); // Conversion de l'âge en chaine de caractere
    }

    // Mise à jour du compteur de clients
    (*nb_clients)++;
    printf("Client ajoute avec succes.\n");
    return 1;
}

void modifier_client(Client *clients, int nb_clients, char date_execution[]) {
    /**
     * @param[in,out] clients : [Client*]
     * @param[in] nb_clients : int
     * @param[in] date_execution : [char]
     * @pre `clients` est un tableau contenant `nb_clients` structures de type `Client`.
     *      Chaque champ de `Client` est correctement initialisé (allocation mémoire dynamique pour les chaînes de caractères, si applicable).
     *      `date_execution` est une chaîne valide au format "JJ/MM/AAAA".
     * @post Permet à l'utilisateur de modifier les informations d'un client identifié par son numéro de téléphone.
     *       - Si un champ n'est pas modifié, sa valeur actuelle est conservée.
     *       - Les champs modifiés sont réalloués dynamiquement avec `calloc`, et la mémoire précédemment allouée est libérée avec `free`.
     *       - Si une nouvelle date de naissance est fournie, le champ `age` est recalculé en fonction de `date_execution`.
     *       Si aucun client correspondant au numéro de téléphone saisi n'est trouvé, la fonction affiche un message d'erreur et termine sans modification.
     * Réalisé par Leia
     */

    int age;
    char telephone[15];
    int client_trouve = -1;

    viderBuffer();
    printf("Entrez le numero de telephone du client a modifier : ");
    fgets(telephone, sizeof(telephone), stdin);
    strtok(telephone, "\n");

    while(telephone[0] == '\n'){   //Si l'utilisateur n'a pas saisi de numero de telephone
        printf("Vous devez saisir un num de telephone : \n");
        fgets(telephone, 16, stdin);
    }
    retirer_RLigne(telephone);
    for (int i = 0; i < nb_clients; i++) {
        if (strcmp(clients[i].telephone, telephone) == 0) {
            client_trouve = i;
            break;
        }
    }

    if (client_trouve == -1) {
        printf("Aucun client trouve avec ce numero de telephone.\n");
        return;
    }

    printf("Client trouve : %s, %s\n", clients[client_trouve].prenom, clients[client_trouve].nom);

    // Modification des champs
    printf("Laissez vide pour ne pas modifier le champ.\n");

    char buffer[100];
    viderBuffer();

    //prenom
    printf("Nouveau prenom (%s) : ", clients[client_trouve].prenom);
    fgets(buffer, sizeof(buffer), stdin);
    if (strcmp(buffer, "\n") != 0) { // Vérifier si l'utilisateur n'a pas appuyé uniquement sur Entrée
        free(clients[client_trouve].prenom); // Libérer l'ancienne mémoire
        strtok(buffer, "\n");
        clients[client_trouve].prenom = calloc(strlen(buffer) + 1, sizeof(char));  // Réallocation de la mémoire avec calloc
        strcpy(clients[client_trouve].prenom, buffer);  // Copier le contenu de buffer dans prenom
    }

    //nom
    printf("Nouveau nom (%s) : ", clients[client_trouve].nom);
    fgets(buffer, sizeof(buffer), stdin);
    if (strcmp(buffer, "\n") != 0) {
        free(clients[client_trouve].nom);
        strtok(buffer, "\n");
        clients[client_trouve].nom = calloc(strlen(buffer) + 1, sizeof(char));
        strcpy(clients[client_trouve].nom, buffer);
    }

    //ville
    printf("Nouvelle ville (%s) : ", clients[client_trouve].ville);
    fgets(buffer, sizeof(buffer), stdin);
    if (strcmp(buffer, "\n") != 0) {
        free(clients[client_trouve].ville);
        strtok(buffer, "\n");
        clients[client_trouve].ville = calloc(strlen(buffer) + 1, sizeof(char));
        strcpy(clients[client_trouve].ville, buffer);
    }

    //code postal
    printf("Nouveau code postal (%s) : ", clients[client_trouve].cp);
    fgets(buffer, sizeof(buffer), stdin);
    if (strcmp(buffer, "\n") != 0) {
        free(clients[client_trouve].cp);
        strtok(buffer, "\n");
        clients[client_trouve].cp = calloc(strlen(buffer) + 1, sizeof(char));
        strcpy(clients[client_trouve].cp, buffer);
    }

    //email
    printf("Nouvelle adresse email (%s) : ", clients[client_trouve].adresse_mel);
    fgets(buffer, sizeof(buffer), stdin);
    retirer_RLigne(buffer);
    while((recherche_textuelle(nb_clients, clients, "", "", "", buffer)) != -1) { // Si l'utilisateur a saisi un email qui existe déjà
        printf("L'email existe deja ! Reecrivez le :\n");
        fgets(buffer, sizeof(buffer), stdin);
        retirer_RLigne(buffer);
    }
    if (strcmp(buffer, "\n") != 0) {
        free(clients[client_trouve].adresse_mel);
        strtok(buffer, "\n");
        clients[client_trouve].adresse_mel = calloc(strlen(buffer) + 1, sizeof(char));
        strcpy(clients[client_trouve].adresse_mel, buffer);
    }

    //profession
    printf("Nouvelle profession (%s) : ", clients[client_trouve].profession);
    fgets(buffer, sizeof(buffer), stdin);
    if (strcmp(buffer, "\n") != 0) {
        free(clients[client_trouve].profession);
        strtok(buffer, "\n");
        clients[client_trouve].profession = calloc(strlen(buffer) + 1, sizeof(char));
        strcpy(clients[client_trouve].profession, buffer);
    }

    //date de naissance
    printf("Nouvelle date de naissance (%s) : ", clients[client_trouve].date_naissance);
    fgets(buffer, sizeof(buffer), stdin);
    if (strcmp(buffer, "\n") != 0) {
        strtok(buffer, "\n");
        strncpy(clients[client_trouve].date_naissance, buffer, 11); // Copie jusqu'à 10 caractères pour la date (format DD/MM/YYYY)
        clients[client_trouve].date_naissance[10] = '\0';  // Assure que la chaîne est terminée par '\0'
        age = calculer_age(date_execution, clients[client_trouve].date_naissance);
        snprintf(clients[client_trouve].age, 4, "%d", age); // Conversion de l'âge en chaine de caractere
    }

    printf("Client modifie avec succes.\n");
}

void supprimer_client(Client **clients, int *nb_clients) {
    /**
     * @param[in,out] clients : [Client**]
     * @param[in,out] nb_clients : int*
     * @pre `clients` est un tableau contenant `*nb_clients` structures de type `Client`.
     *      Chaque champ des structures `Client` a été initialisé avec une allocation dynamique si nécessaire.
     * @post Supprime le client correspondant au numéro de téléphone saisi par l'utilisateur.
     *       - Si aucun client n'est trouvé, un message est affiché, et aucune suppression n'est effectuée.
     *       - La mémoire allouée dynamiquement pour les champs du client supprimé est libérée.
     *       - Les clients suivants dans le tableau sont décalés pour combler l'espace laissé par le client supprimé.
     *       - Le tableau est réalloué avec une taille réduite via `realloc`, et le compteur `*nb_clients` est décrémenté.
     *       - Si `*nb_clients` devient nul, le tableau `clients` est également mis à jour pour refléter la réallocation (ou libération).
     * Réalisé par Leia
     */

    char telephone[15];
    int client_trouve = -1;

    viderBuffer();
    printf("Entrez le numero de telephone du client a supprimer : ");
    fgets(telephone, sizeof(telephone), stdin);
    retirer_RLigne(telephone);

    // Recherche du client par numéro de téléphone
    for (int i = 0; i < (*nb_clients); i++) {
        if (strcmp((*clients)[i].telephone, telephone) == 0) {
            client_trouve = i;
            break;  // Client trouvé, on sort de la boucle
        }
    }
    if (client_trouve == -1) {
        printf("Aucun client trouve avec ce numero de telephone.\n");
        return;  // Si aucun client n'est trouvé, on arrête l'exécution
    }

    // Libération de la mémoire allouée dynamiquement pour le client trouvé
    free((*clients)[client_trouve].telephone);
    free((*clients)[client_trouve].adresse_mel);
    free((*clients)[client_trouve].nom);
    free((*clients)[client_trouve].prenom);
    free((*clients)[client_trouve].profession);
    free((*clients)[client_trouve].cp);
    free((*clients)[client_trouve].ville);

    // Supprimer le client en décalant les éléments
    for (int i = client_trouve; i < *nb_clients - 1; i++) {
        (*clients)[i] = (*clients)[i + 1];
    }
    (*nb_clients)--;

    // Réallocation du tableau pour ajuster la taille
    Client *temp = realloc(*clients, (*nb_clients) * sizeof(Client));
    if (temp == NULL && *nb_clients > 0) { // Si la réallocation échoue mais qu'il reste des clients, on conserve l'ancien tableau
        printf("Erreur de reallocation en memoire, mais suppression effectuee.\n");
        return;
    }

    // Si la réallocation est réussie ou si aucun client n'est laissé
    *clients = temp;

    printf("Client supprime avec succes.\n");
}




int est_correspondant_FILTRE(char carac1[], char motif[]){
    /**
    * @param[in] carac1: chaîne de caractères
    * @param[in] motif: chaîne de caractères
    * @pre carac1 et motif sont des chaînes de caractères valides
    * @post Renvoie 1 si motif correspond partiellement à carac1, 0 sinon
    * @return 1 ou 0
    * Réalisé par Jordan
    */

    int y = 0;
    int nb = 0;
    int longueur = strlen(carac1);
    int long_motif = strlen(motif);

    while((y < longueur) && (y < long_motif)){  //Tant que les caracteres des 2 chaines ne sont pas tous parcourus...
        if(carac1[y] == motif[y]){
            nb ++;
        }
        y++;
    }

    if(nb == long_motif){ //Si tous les caractères du motif correspondent
        return 1;
    }
    return 0; //False
}

void recherche_textuelle_FILTRE(int nb, int apparition[nb+1], Client clients[], char nom[], char prenom[], char metier[], char cp[], char age[]){
    /**
     * @param[in] nb : int
     * @param[in,out] apparition : [int]
     * @param[in] clients : [Client]
     * @param[in] nom, prenom, metier, cp, age : [char]
     * @pre apparition est un tableau de taille nb+1 ; clients est un tableau de taille nb contenant des éléments de type Client.
     * Les champs de Client incluent `nom`, `prenom`, `profession`, `cp`, et `age` qui sont des chaînes de caractères valides.
     * Les paramètres nom, prenom, metier, cp, et age contiennent les motifs de recherche (ou chaînes vides pour ignorer un filtre).
     * La fonction `est_correspondant_FILTRE` vérifie si un champ correspond à un motif donné.
     * @post Remplit le tableau apparition avec les lignes (commençant à 1) des éléments de clients correspondant à tous les critères fournis (nom, prenom, metier, cp, et age).
     * Réalisé par Jordan
     */

    int indice=0; //indice du tableau

    for(int i=0; i<nb;i++){  //On parcours les d'elements du tableau
        if((est_correspondant_FILTRE(clients[i].nom, nom)) &&  //On compare via une recherche type motif
           (est_correspondant_FILTRE(clients[i].prenom, prenom)) &&
           (est_correspondant_FILTRE(clients[i].profession, metier)) &&
           (est_correspondant_FILTRE(clients[i].cp, cp)) &&
           ((strcasecmp(clients[i].age, age) == 0) || age[0] == '\0')){ //Si les âges sont exactement les mêmes ou que rien n'a été saisi
            apparition[indice] = i+1;  //On enregistre les lignes d'apparition dans un tableau
            indice++;
        }
    }
}

void trier_clients(Client* clients, int nb_clients, const char* critere) {
    /**
     * @param[in,out] clients: tableau de structures Client
     * @param[in] nb_clients: int
     * @param[in] critere: chaîne de caractères
     * @pre nb_clients > 0
     * @pre clients est un tableau valide contenant nb_clients structures Client
     * @pre critere est l'une des valeurs suivantes : "nom", "code_postal", "profession", "date_naissance"
     * @post Trie le tableau clients en fonction du critère spécifié :
     *       - "nom" : tri insensible à la casse par ordre alphabétique des noms
     *       - "code_postal" : tri par ordre alphabétique des codes postaux
     *       - "profession" : tri insensible à la casse par ordre alphabétique des professions
     *       - "date_naissance" : tri chronologique des dates de naissance (jj/mm/aaaa)
     * Réalisé par Leia
     */

    for (int i = 0; i < nb_clients - 1; i++) {
        int indice_min = i;
        for (int j = i + 1; j < nb_clients; j++) {
            int comparaison = 0;
            if (strcmp(critere, "nom") == 0) {
                // insensible à la casse
                const char* str1 = clients[j].nom;
                const char* str2 = clients[indice_min].nom;

                while (*str1 && *str2) {
                    char c1 = tolower((unsigned char)*str1);
                    char c2 = tolower((unsigned char)*str2);

                    if (c1 != c2) {
                        comparaison = c1 - c2;
                        break;
                    }
                    str1++;
                    str2++;
                }

                if (comparaison == 0) {
                    comparaison = tolower((unsigned char)*str1) - tolower((unsigned char)*str2);
                }

            } else if (strcmp(critere, "code_postal") == 0) {
                comparaison = strcmp(clients[j].cp, clients[indice_min].cp);

            } else if (strcmp(critere, "profession") == 0) {
                // insensible a la casse
                const char* str1 = clients[j].profession;
                const char* str2 = clients[indice_min].profession;

                while (*str1 && *str2) {
                    char c1 = tolower((unsigned char)*str1);
                    char c2 = tolower((unsigned char)*str2);

                    if (c1 != c2) {
                        comparaison = c1 - c2;
                        break;
                    }
                    str1++;
                    str2++;
                }

                if (comparaison == 0) {
                    comparaison = tolower((unsigned char)*str1) - tolower((unsigned char)*str2);
                }

            } else if (strcmp(critere, "date_naissance") == 0) {
                int jour_a, mois_a, annee_a, jour_b, mois_b, annee_b;

                sscanf(clients[j].date_naissance, "%2d/%2d/%4d", &annee_a, &mois_a, &jour_a);
                sscanf(clients[indice_min].date_naissance, "%2d/%2d/%4d", &annee_b, &mois_b, &jour_b);

                if (jour_a != jour_b) {
                    comparaison = jour_a - jour_b;
                } else if (mois_a != mois_b) {
                    comparaison = mois_a - mois_b;
                } else {
                    comparaison = annee_a - annee_b;
                }
            }

            if (comparaison < 0) {
                indice_min = j;
            }
        }

        // echange des clients si nécessaire
        if (indice_min != i) {
            Client temp = clients[i];
            clients[i] = clients[indice_min];
            clients[indice_min] = temp;
        }
    }
}


void afficher_avec_tri(Client *clients, int nb_clients) {
    /**
     * @param[in,out] clients: tableau de structures Client
     * @param[in] nb_clients: int
     * @pre nb_clients > 0
     * @pre clients est un tableau valide contenant nb_clients structures Client
     * @post Affiche les clients triés selon un critère choisi par l'utilisateur :
     *       . 1 pour le tri par nom
     *       . 2 pour le tri par code postal
     *       . 3 pour le tri par profession
     *       . 4 pour le tri par date de naissance
     * @post Aucun tri n'est effectué si le choix est invalide
     * Réalisé par Leia
     */

    int choix;

    printf("\nChoisissez un critere de tri :\n");
    printf("1. Nom\n");
    printf("2. Code postal\n");
    printf("3. Profession\n");
    printf("4. Date de naissance\n");
    printf("Entrez votre choix : ");
    scanf("%d", &choix);
    getchar(); // Nettoyer le tampon

    switch (choix) {
        case 1:
            trier_clients(clients, nb_clients, "nom");
            break;
        case 2:
            trier_clients(clients, nb_clients, "code_postal");
            break;
        case 3:
            trier_clients(clients, nb_clients, "profession");
            break;
        case 4:
            trier_clients(clients, nb_clients, "date_naissance");
            break;
        default:
            printf("Choix invalide, aucun tri effectue.\n");
            return;
    }

    for(int i=1; i<= nb_clients; i++){
        afficher_client(clients, i);
    }
}



void recherche_donnee_vide(int nb, int apparition[nb+1], Client clients[]){
    /**
     * @param[in] nb : int
     * @param[in,out] apparition : [int]
     * @param[in] clients : [Client]
     * @pre apparition est un tableau de taille nb+1 ; clients est un tableau de taille nb contenant des éléments de type Client.
     * Chaque élément de clients a des champs `telephone`, `nom`, `prenom`, `adresse_mel`, `ville`, `profession`, et `date_naissance`
     * qui sont des chaînes de caractères valides.
     * @post Remplit le tableau apparition avec les indices (commençant à 1) des éléments de clients où au moins un champ est vide.
     * Réalisé par Jordan
     */

    int indice = 0;
    for(int i=0; i<nb; i++){
        if((clients[i].telephone[0] == '\0') || (clients[i].nom[0] == '\0') || (clients[i].prenom[0] == '\0') || (clients[i].adresse_mel[0] == '\0')  || (clients[i].ville[0] == '\0') || (clients[i].profession[0] == '\0') || (clients[i].date_naissance[0] == '\0')){
            apparition[indice] = i+1;
            indice++;
        }
    }
}

void sauvegarder_clients(FILE *fic, Client *clients, int nb_clients) {
    /**
     * @param[in,out] fic : FILE*
     * @param[in] clients : [Client*]
     * @param[in] nb_clients : int
     * @pre `fic` est un fichier ouvert en écriture (ou écriture/ajout).
     *      `clients` est un tableau contenant `nb_clients` structures de type `Client`.
     *      Chaque champ des structures `Client` a été initialisé.
     * @post Sauvegarde les données des clients dans le fichier spécifié, une ligne par client, au format CSV.
     *       - Les champs "NULL" dans les structures sont ignorés et remplacés par des chaînes vides.
     *       - Si une erreur survient lors de l'écriture, un message d'erreur est affiché, et l'opération s'arrête immédiatement.
     *       - Le fichier est fermé après la sauvegarde, sauf en cas d'erreur importante empêchant sa fermeture.
     *       Affiche un message confirmant la réussite de l'opération.
     * Réalisé par Leia
     */

    if (fic == NULL) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    printf("Sauvegarde des clients :\n");

    for (int i = 0; i < nb_clients; i++) {
        // Vérification et écriture des données
        int code_retour = fprintf(fic, "%s,%s,%s %s,%s,%s,%s,%s\n",
                strcmp(clients[i].prenom, "NULL") != 0 ? clients[i].prenom : "",
                strcmp(clients[i].nom, "NULL") != 0 ? clients[i].nom : "",
                strcmp(clients[i].ville, "NULL") != 0 ? clients[i].ville : "",
                strcmp(clients[i].cp, "NULL") != 0 ? clients[i].cp : "",
                clients[i].telephone,
                strcmp(clients[i].adresse_mel, "NULL") != 0 ? clients[i].adresse_mel : "",
                strcmp(clients[i].profession, "NULL") != 0 ? clients[i].profession : "",
                strcmp(clients[i].date_naissance, "NULL") != 0 ? clients[i].date_naissance : "");

        if (code_retour < 0) {
            perror("Erreur lors de l'ecriture dans le fichier");
            fclose(fic);
            return;
        }
    }

    fclose(fic);
    printf("Modifications sauvegardees dans le fichier\n");
}


