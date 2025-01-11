#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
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
        int y = 0; (*compteur_op) +=1; //1 opération : initialisation de variable
        int nb = 0; (*compteur_op) +=1; //1 opération : initialisation de variable
        int longueur = strlen(carac1); (*compteur_op) +=2;  //2 opérations : initialisation de la variable et utilisation d'une fonction pré-programmé
        int long_motif = strlen(motif); (*compteur_op) +=2;  //2 opérations : initialisation de la variable et utilisation d'une fonction pré-programmé
        while((y < longueur) && (y < long_motif)){ (*compteur_op) +=3; //3 opérations : comparaisons '<' (x2) et '&&'
            if(carac1[y] == motif[y]){ (*compteur_op) +=3; //3 opérations : accès à la valeur d'un tableau (x2) et comparaison '=='
                nb++; (*compteur_op) +=1;   //1 opération : incrémentation de la variable
            }
            y++; (*compteur_op) +=1;   //1 opération : incrémentation de la variable
        }

        if(nb == long_motif){ (*compteur_op) +=1; //1 opération : comparaison '=='
            return 1;
        }
        return 0;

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








int recherche_textuelle(int nb, Client clients[], char num_tel[], char nom[], char prenom[], char email[], int *compteur_op) {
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
    *compteur_op = 1; //Déclaration de variable dans le for
    for (int i = 0; i < nb; i++) { (*compteur_op) += 2; //2 opérations répétées dans le if : la comparaison i < nb et l'incrémentation i++
        if ((strcasecmp(clients[i].telephone, num_tel) == 0 || (num_tel[0] == '\0')) && //8 opérations : accès indice/structure (x3), utilisation strcasecmp(), comparaison '==' (x2),  '&&' et '||'
            ((strcasecmp(clients[i].nom, nom) == 0) || nom[0] == '\0') &&  //8 opérations : accès indice/structure (x3), utilisation strcasecmp(), comparaison == (x2), '&&' et  '||'
            ((strcasecmp(clients[i].prenom, prenom) == 0) || prenom[0] == '\0') && //8 opérations : accès indice/structure (x3), utilisation strcasecmp(), comparaison == (x2), '&&' et '||'
            ((strcasecmp(clients[i].adresse_mel, email) == 0) || email[0] == '\0')) {  //7 opérations : accès indice/structure (x3), utilisation strcasecmp(), comparaison == (x2) et '||'
            return i + 1;
        } ( *compteur_op)+= 33; //addition des opérations de test L.248 à 251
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
    int indice = 0; (*compteur_op)+=2; //Initialisation de la variable ici et dans le for
    for (int i = 0; i < nb; i++) { (*compteur_op) += 2; //2 opérations répétées dans le if : i< nb et i++
        if ((est_correspondant_FILTRE(clients[i].nom, nom, compteur_op)) && //3+ Opérations : accès structure/indice (x2), omparaison &&, voir plus (dans est_correspondant)
            (est_correspondant_FILTRE(clients[i].prenom, prenom, compteur_op)) && //3+ Opérations : accès structure/indice (x2), omparaison &&, voir plus (dans est_correspondant)
            (est_correspondant_FILTRE(clients[i].profession, metier, compteur_op)) && //3+ Opérations : accès structure/indice (x2), omparaison &&, voir plus (dans est_correspondant)
            (est_correspondant_FILTRE(clients[i].cp, cp, compteur_op)) &&  //3+ Opérations : accès structure/indice (x2), omparaison &&, voir plus (dans est_correspondant)
            ((strcasecmp(clients[i].age, age) == 0) || age[0] == '\0')) { //7 Opérations : Utilisation de strcmp, accès à l'indice/structure (x3), comparaison '==' (x2) et '||'
            apparition[indice] = i + 1; //3 Opérations : Accès à l'indice du tableau, assignation et addition
            indice++;  //1 Opération Incrémentation
        } (*compteur_op) += 23; //Addition des opérations L.262 à 268
    }
}



void trier_clients(Client* clients, int nb_clients, const char* critere, int *compteur_op){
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
    (*compteur_op)++; //1 opération : initialisation de variable dans la boucle for
    for (int i = 0; i < nb_clients - 1; i++) { (*compteur_op)+= 3; //3 opérations : comparaison '<', soustraction, et incrémentation i
        int indice_min = i; (*compteur_op)++; // 1 opération : initialisation de variable*
        (*compteur_op) += 2; // Initialisation de variable et addition par 1 dans la boucle for
        for (int j = i + 1; j < nb_clients; j++) { (*compteur_op)+= 2;  (*compteur_op) += 2; // 2 Operations : comparaison '<' et incrémentation j
            int comparaison = 0; (*compteur_op) ++; // 1 Operations : initialisation de variable
            (*compteur_op)+= 2; // 2 Operations : Utilisation de strcmp et comparaison '==' (if du bas)
            if (strcmp(critere, "nom") == 0) {
                // insensible à la casse
                const char* str1 = clients[j].nom;  (*compteur_op)+= 3; // 3 Operations : initialisation de variable, accès indice/structure (x2)
                const char* str2 = clients[indice_min].nom; (*compteur_op)+= 3; // 3 Operations : initialisation de variable, accès indice/structure (x2)
                while (*str1 && *str2) {  (*compteur_op)+= 3; // 3 Operations : accès pointeurs (x2) et comparaison '&&'
                    char c1 = tolower((unsigned char)*str1); (*compteur_op)+= 2; // 2 Operations : initialisation de variable, Utilisation 'tolower'
                    char c2 = tolower((unsigned char)*str2); (*compteur_op)+= 2; // 2 Operations : initialisation de variable, Utilisation 'tolower'
                    (*compteur_op)++; // 1 Operation : comparaison '!='
                    if (c1 != c2) {
                        comparaison = c1 - c2;  (*compteur_op)++; // 1 Operation : soustraction '-'
                        break;
                    }
                    str1++; (*compteur_op)++; // 1 Operation : incrémentation
                    str2++; (*compteur_op)++; // 1 Operation : incrémentation
                }
                 (*compteur_op)++; // 1 Operation : comparaison '==' (if du bas)
                if (comparaison == 0) {
                    comparaison = tolower((unsigned char)*str1) - tolower((unsigned char)*str2); (*compteur_op)+= 4; // 4 Opérations : assignation de valeur, utilisation fonction tolower(x2), soustraction                 }
            }


            else if (strcmp(critere, "code_postal") == 0){ //2 Opérations : utilisation de strcmp et comparaison '==' (ajout à la fin des else if)
                comparaison = strcmp(clients[j].cp, clients[indice_min].cp); //On n'entre pas dans la condition (car le critère est le nom
            }

            else if (strcmp(critere, "profession") == 0){ //2 Opérations : utilisation de strcmp et comparaison '==' (ajout à la fin des else if)
                // insensible a la casse
                const char* str1 = clients[j].profession; //On n'entre pas dans la condition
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
            }

            else if (strcmp(critere, "date_naissance") == 0) {    //2 Opérations : utilisation de strcmp et comparaison '==' (ajout à la fin des else if)
                int jour_a, mois_a, annee_a, jour_b, mois_b, annee_b; //On n'entre pas dans la condition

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
            (*compteur_op)+= 3; // 6 Opérations : ajout du nombre total des comparaisons effectués dans les else if ci-dessus.

            (*compteur_op)++; // 1 Opération : Comparaison '<' (dans le if en bas)
            if (comparaison < 0) {
                indice_min = j; (*compteur_op)++; // 1 Opération : assignation d'une valeur
            }
        }
    }



        (*compteur_op)++; // 1 Opération : comparaison '!='  (if du bas)
        // echange des clients si nécessaire
        if (indice_min != i) {
            Client temp = clients[i];  (*compteur_op)+= 2; // 2 Opérations : assignation d'une valeur, accès indice
            clients[i] = clients[indice_min]; (*compteur_op)+= 3; // 3 Opérations : assignation d'une valeur, accès indice (x2)
            clients[indice_min] = temp; (*compteur_op)+= 2; // 2 Opérations : assignation d'une valeur, accès indice
        }
    }
}



