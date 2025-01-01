#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "fonctions.h"
#include "type.h"


#define NUM_FILES 4
const char *csv_files[NUM_FILES] = {
    "annuaire1.csv",
    "annuaire2.csv",
    "annuaire3.csv",
    "annuaire4.csv"
};


int main() {
    char date_ouverture[11] = "00/00/0000";
    int nb_donnees = 2500;
    for (int i = 0; i < NUM_FILES; i++) {
        int operation_recherche = 0;
        int operation_filtre = 0;
        FILE *fic = fopen(csv_files[i], "r");
        if (fic == NULL) {
            printf("Echec ouverture fichier %s.\n", csv_files[i]);
            continue;
        }

        int nb_clients = compterLignesCSV(fic);
        if (nb_clients <= 0) {
            printf("Aucun client trouvé dans le fichier %s.\n", csv_files[i]);
            fclose(fic);
            continue;
        }
        rewind(fic);

        Client clients[nb_clients];
        enregistrer_csv(fic, clients, nb_clients, date_ouverture);
        fclose(fic);



        // Count operations for search function
        char num_tel[50] = "66.66.66.66.66"; // Example phone number
        recherche_textuelle(nb_clients, clients, num_tel, "", "", "", &operation_recherche);

        // Count operations for filter function
        int ligne_apparition[nb_clients + 1];
        for (int j = 0; j <= nb_clients; j++) {
            ligne_apparition[j] = '\0';
        }

        recherche_textuelle_FILTRE(nb_clients, ligne_apparition, clients, "qzgqgzqgzqgzqgz", "qzggqzqzqzg", "qzgqzgqgzgq", "qgzzqgqgz", "qgzqgqgzqzg", &operation_filtre);
        printf("\nFichier : %s (%d donnees)\n\n", *(csv_files+i), nb_donnees);
        printf("Nombre total d'operation sur la fonction recherche sans filtre: %d\n", operation_recherche);
        printf("Nombre total d'operations sur la fonction recherche filtre: %d\n", operation_filtre);
        nb_donnees = nb_donnees*2;
    }



    return 0;
}
