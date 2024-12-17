#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "type.h"




void enregister_csv (FILE *fic, CLIENT client[], int nb_client) {
    char ligne[300];

    while (fgets(ligne, sizeof(ligne), fic)) {

        int index = 0;
        char temp[70];  // Variable temporaire pour chaque champ

        // Lire le prénom
        int i = 0;
        while (ligne[index] != ',' && ligne[index] != '\0') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';  // Terminaison de la chaîne
        strcpy(client[nb_client].prenom, temp);
        index++;  // Passer la virgule

        // Lire le nom
        i = 0;
        while (ligne[index] != ',' && ligne[index] != '\0') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(client[nb_client].nom, temp);
        index++;

        //lire ville_cp
        i = 0;
        while (ligne[index] != ',' && ligne[index] != '\0') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(client[nb_client].ville_cp, temp);
        index++;

        // Lire le telephone
        i = 0;
        while (ligne[index] != ',' && ligne[index] != '\0') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(client[nb_client].telephone, temp);
        index++;

        // Lire l'adresse mel
        i = 0;
        while (ligne[index] != ',' && ligne[index] != '\0') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(client[nb_client].adresse_mel, temp);
        index++;

        // Lire le profession
        i = 0;
        while (ligne[index] != ',' && ligne[index] != '\0') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(client[nb_client].profession, temp);
        index++;

        // Lire la date de naissance
        i = 0;
        while (ligne[index] != ',' && ligne[index] != '\0') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(client[nb_client].date_naissance, temp);
        index++;

        (nb_client)++;
        //printf("%d : Prénom: %s\tNom: %s\tAdresse: %s\tTéléphone: %s\tAdresse mel: %s\tProfession: %s\tDate de naissance: %s\t\n ", nb_client, client.prenom, client.nom, client.ville_cp, client.telephone, client.adresse_mel, client.profession, client.date_naissance);
    }
}




void ajouter_client (CLIENT clients[], char *nomFichier) {
	printf("Entrer le prénom : ");
	fgets(clients.prenom, 51, stdin) ;
	
	printf("Entrer le nom : ");
	fgets(clients.nom, 51, stdin) ;
	
	printf("Entrer la ville et le code postale séparés d'un espace : ");
	fgets(clients.ville_cp, 51, stdin) ;
	
	
	printf("Entrer le telephone : "); //un entier ou une chaine de caractère???
	fgets(clients.telephone, 11, stdin) ;
	
	
	printf("Entrer l'adresse mel : ");
	fgets(clients.adresse_mel, 70, stdin) ;
	
	
	printf("Entrer la profession : ");
	fgets(clients.profession, 50, stdin) ;
	
	
	printf("Entrer la date de naissance (JJ/MM/YYYY) : ");
	fgets(clients.date_naissance, 11, stdin) ;
	
//écrire le client sur le fichier csv
	FILE *fichier = fopen(nomFichier, "w");
    if (!fichier) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    for (int i = 0; i < EOF; i++) {
        fprintf(fichier, "%s,%s,%s, %s,%s,%s,%s,%s\n",
                clients[i].prenom,
                clients[i].nom,
                clients[i].ville_cp,
                clients[i].telephone,
                clients[i].adresse_mel,
                clients[i].profession,
                clients[i].date_naissance);
    }
    fclose(fichier);
}
 

/** FONCTION QUI FONCTIONNE, J'AI FAIS QUELQUES CHANGEMENTS AU DFESSUS, IL FAUT QUE JE TESTE
 * DONC IL EST IMPORTANT DE GARDER LA VERSION QUI MARCHE (JECROIS...)
 * 
 * 
 void ecrireClients(const char *nomFichier, CLIENT *clients, int nombreClients) {
    FILE *fichier = fopen(nomFichier, "w");
    if (!fichier) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    for (int i = 0; i < nombreClients; i++) {
        fprintf(fichier, "%s,%s,%s, %s,%s,%s,%s,%s\n",
                clients[i].prenom,
                clients[i].nom,
                clients[i].ville_cp,
                clients[i].telephone,
                clients[i].adresse_mel,
                clients[i].profession,
                clients[i].date_naissance);
    }
    fclose(fichier);
}
 */



int recherche_textuelle(int n, CLIENT clients[], char motif[]){
    int longueur;
    int long_motif = taille(motif);
    int nb;
    for(int i=0; i<n;i++){  //On parcourt les d'elements du tableau
        printf("%s\n", clients[i].prenom);
        if(est_correspondant(clients[i].prenom, motif) == 0){ //Si tous les caracteres du motif correspondent
            return i+1;
        }

    }
    return -1;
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









