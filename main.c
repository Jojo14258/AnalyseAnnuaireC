#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"
#include "type.h"

#define CHEMIN "annuaire_exemple.csv"

int main() {
    CLIENT clients[10];  //Nombre de client dans le tableau de structure, ici 10
    // Ouvrir le fichier CSV
    FILE * fic = fopen(CHEMIN, "r");
    if (fic == NULL) {
        printf("Échec ouverture fichier.\n");
        exit(EXIT_FAILURE);
    }

    enregistrer_csv (fic, clients);
    printf("%d", recherche_textuelle(10, clients, "Remy"));

    fclose(fic);
    return 0;
}




