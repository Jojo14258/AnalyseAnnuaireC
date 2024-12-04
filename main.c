#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"
#include "type.h"

#define CHEMIN "annuaire_exemple.csv"

int main() {
    // Ouvrir le fichier CSV
    FILE * fic = fopen(CHEMIN, "r");
    if (fic == NULL) {
        printf("Échec ouverture fichier.\n");
        exit(EXIT_FAILURE);
    }

    enregistrer_csv (fic);


    fclose(fic);
    return 0;
}

    
