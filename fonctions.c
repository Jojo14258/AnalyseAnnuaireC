#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "type.h"


void enregistrer_csv (FILE *fic) {
	char ligne[300];
    CLIENT clients[7];


	while (fgets(ligne, sizeof(ligne), fic)) {
		int index = 0;
		char temp[70];
		
		//lire le prenom
		int i = 0;
		while (ligne[index] != ',' && ligne[index] != '\n') {
			temp[i++] = ligne[index++];
		}
		temp[i] = '\0';
		strcpy(clients.prenom, temp);
		index++;
		
		
		printf("Prenom: %s\t\n", clients.prenom);
    }
}


void ajouter_client (CLIENT clients[]) {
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
	
}