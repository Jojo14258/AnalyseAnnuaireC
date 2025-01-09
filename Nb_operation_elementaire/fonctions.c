#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "type.h"



int compterLignesCSV(FILE *fichier) {
    /**
     * @param[in] fichier: pointeur vers un FILE
     * @pre fichier est un fichier valide ouvert en lecture
     * @post Calcule et renvoie le nombre de lignes (y compris la dernière ligne si elle ne se termine pas par un saut de ligne) dans le fichier
     * @return int, représentant le nombre total de lignes dans le fichier
     * Réalisé par Jordan
     */
    int compteurLignes = 0;
    char caractere;
    int derniereLigneNonVide = 0;

    while ((caractere = fgetc(fichier)) != EOF) {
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



int est_correspondant_FILTRE(char carac1[], char motif[], int *compteur_op){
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
            (*compteur_op)++;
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





int recherche_textuelle(int nb, Client clients[], char num_tel[], char nom[], char prenom[], char email[], int *compteur_op) {
    /**
     * @param[in] nb : int
     * @param[in] clients : [Client]
     * @param[in] num_tel, nom, prenom, email : [char]
     * @pre clients est un tableau de taille nb contenant des éléments de type Client.
     * Les champs de Client incluent `telephone`, `nom`, `prenom`, et `adresse_mel`, qui sont des chaînes de caractères valides.
     * Les paramètres num_tel, nom, prenom, et email sont des motifs de recherche (num_tel ne peut pas être vide, tandis que les autres peuvent être vides pour ignorer un filtre).
     * @post Renvoie la ligne (commençant à 1) du premier élément de clients correspondant à tous les critères fournis.
     * Si aucun élément ne correspond, renvoie -1.
     * Réalisé par Jordan
     */
    *compteur_op = 0;
    for (int i = 0; i < nb; i++) { (*compteur_op) += 2; //2 opérations répétées dans le if : la comparaison i < nb et l'incrémentation i++
        if ((strcasecmp(clients[i].telephone, num_tel) == 0) && //4 opérations : accès indice, utilisation strcasecmp(), comparaison '==' et '&&'
            ((strcasecmp(clients[i].nom, nom) == 0) || nom[0] == '\0') &&  //6 opérations : accès indice (x2), utilisation strcasecmp(), comparaison == (x2) et '&&'
            ((strcasecmp(clients[i].prenom, prenom) == 0) || prenom[0] == '\0') && //6 opérations : accès indice (x2), utilisation strcasecmp(), comparaison == (x2) et '&&'
            ((strcasecmp(clients[i].adresse_mel, email) == 0) || email[0] == '\0')) {  //5 opérations : accès indice (x2), utilisation strcasecmp(), comparaison == (x2)
             printf("T%dT", (*compteur_op));
            return i + 1;
        } ( *compteur_op)+= 23; //addition des opérations de test L.248 à 251
    }
    return -1;
}

void recherche_textuelle_FILTRE(int nb, int apparition[nb+1], Client clients[], char nom[], char prenom[], char metier[], char cp[], char age[], int *compteur_op) {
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
    *compteur_op = 0;
    int indice = 0; (*compteur_op)+=2; //création d'un entier et assignation
    for (int i = 0; i < nb; i++) { (*compteur_op) += 2; //2 opérations répétées dans le if : i< nb et i++
        if ((est_correspondant_FILTRE(clients[i].nom, nom, compteur_op)) && //3+ Opérations : incrémentation dans est_correspondant + comparaison &&
            (est_correspondant_FILTRE(clients[i].prenom, prenom, compteur_op)) && // 3+ Opérations : incrémentation dans est_correspondant + comparaison &&
            (est_correspondant_FILTRE(clients[i].profession, metier, compteur_op)) && // 3+ Opération : incrémentation dans est_correspondant + comparaison &&
            (est_correspondant_FILTRE(clients[i].cp, cp, compteur_op)) &&  // 3+ Opération : incrémentation dans est_correspondant + comparaison &&
            ((strcasecmp(clients[i].age, age) == 0) || age[0] == '\0')) { //6 Opérations : Utilisation de strcmp, accès à l'indice du tableau (x2), comparaison '==' (x2) et '||'
            apparition[indice] = i + 1; //3 Opérations : Accès à l'indice du tableau, assignation et addition
            indice++;  //1 Opération Incrémentation
        } (*compteur_op) += 22; //Addition des opérations L.275 281
    }
}

void recherche_donnee_vide(int nb, int apparition[nb+1], Client clients[]){
    /**
     * @param[in] nb : int
     * @param[in,out] apparition : [int]
     * @param[in] clients : [Client]
     * @pre apparition est un tableau de taille nb+1 ; clients est un tableau de taille nb contenant des éléments de type Client.
     * Chaque élément de clients a des champs `telephone`, `nom`, `prenom`, `adresse_mel`, `ville`, `profession`, et `date_naissance` qui sont des chaînes de caractères valides.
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









