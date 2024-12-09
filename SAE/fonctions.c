#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "type.h"

void enregistrer_csv(FILE *fic, CLIENT *clients);
void ajouter_client (CLIENT clients[]);

int recherche_textuelle(int n, CLIENT *clients, char motif[]);
int taille(char motif[]);
int est_correspondant(char carac1[], char carac2[]);




void enregistrer_csv(FILE *fic, CLIENT *clients) {
    //Cette fonction ajoute par effet de bord les données de l'annuaire.csv à la structure client.
    char ligne[300];

    int client_index = 0;

    while (fgets(ligne, sizeof(ligne), fic) && client_index < 10) {
        int index = 0;
        char temp[70];

        // Recupération du premier champ (prenom)
        int i = 0;
        while (ligne[index] != ',' && ligne[index] != '\n') {
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(clients[client_index].prenom, temp);
        index++;



        i = 0;
         // Recupération du 2ème champ (nom)
        while (ligne[index] != ',' && ligne[index] != '\n') {   //
            temp[i++] = ligne[index++];
        }
        temp[i] = '\0';
        strcpy(clients[client_index].nom, temp);
        index++;


        //printf("Prenom: %s\n", clients[client_index].prenom);
        //printf("Nom: %s\n", clients[client_index].nom);



        client_index++;
    }
}


void ajouter_client (CLIENT clients[]) {
	printf("Entrer le prénom : ");
	fgets(clients[1].prenom, 51, stdin) ;

	printf("Entrer le nom : ");
	fgets(clients[1].nom, 51, stdin) ;

	printf("Entrer la ville et le code postale séparés d'un espace : ");
	fgets(clients[1].ville_cp, 51, stdin) ;


	printf("Entrer le telephone : "); //un entier ou une chaine de caractère???
	fgets(clients[1].telephone, 11, stdin) ;


	printf("Entrer l'adresse mel : ");
	fgets(clients[1].adresse_mel, 70, stdin) ;


	printf("Entrer la profession : ");
	fgets(clients[1].profession, 50, stdin) ;


	printf("Entrer la date de naissance (JJ/MM/YYYY) : ");
	fgets(clients[1].date_naissance, 11, stdin) ;

}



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
