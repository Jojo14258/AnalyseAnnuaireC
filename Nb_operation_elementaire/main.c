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
    int total_search_operations = 0;
    int total_filter_operations = 0;

    for (int i = 0; i < NUM_FILES; i++) {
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

        int search_operations = 0;
        int filter_operations = 0;

        // Count operations for search function
        char num_tel[50] = "01.25.41.52.12"; // Example phone number
        recherche_textuelle(nb_clients, clients, num_tel, "", "", "", &search_operations);
        total_search_operations += search_operations;

        // Count operations for filter function
        int ligne_apparition[nb_clients + 1];
        for (int j = 0; j <= nb_clients; j++) {
            ligne_apparition[j] = '\0';
        }
        recherche_textuelle_FILTRE(nb_clients, ligne_apparition, clients, "", "", "", "", "", &filter_operations);
        total_filter_operations += filter_operations;
    }

    printf("Total search operations: %d\n", total_search_operations);
    printf("Total filter operations: %d\n", total_filter_operations);

    return 0;
}
