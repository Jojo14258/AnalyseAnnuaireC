#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fonctions.h"
#include "type.h"
#define NUM_FILES 6


int main() {

    const char *csv_files[NUM_FILES] = {
        "annuaire_10_entrees.csv",
        "annuaire_50_entrees.csv",
        "annuaire_100_entrees.csv",
        "annuaire_500_entrees.csv",
        "annuaire_1000_entrees.csv",
        "annuaire_5000_entrees.csv"
    };

    const char *nombre[NUM_FILES] = {
        "10",
        "50",
        "100",
        "500",
        "1000",
        "5000"
    };

    char date_ouverture[11] = "00/00/0000";
    for (int i = 0; i < NUM_FILES; i++) {
        int operation_recherche = 0;
        int operation_filtre = 0;
        int operation_trie = 0;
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



        // Nombre d'opération pour la recherche sur un client
        char num_tel[50] = "66.66.66.66.66"; // Numéro de téléphone introuvable (pire cas)
        recherche_textuelle(nb_clients, clients, num_tel, "", "", "", &operation_recherche);

        // Nombre d'operation pour la fonction de recherche avec filtre
        int ligne_apparition[nb_clients + 1];
        for (int j = 0; j <= nb_clients; j++) {
            ligne_apparition[j] = -1;
        }
        recherche_textuelle_FILTRE(nb_clients, ligne_apparition, clients, "qzgqgzqgzqgzqgz", "qzggqzqzqzg", "qzgqzgqgzgq", "qgzzqgqgz", "qgzqgqgzqzg", &operation_filtre);

        //Nombre d'opération pour le trie (par nom)
        trier_clients(clients, nb_clients, "nom", &operation_trie);


        printf("\nFichier : %s (%s donnees)\n\n", *(csv_files+i), *(nombre+i));
        printf("Nombre total d'operation sur la fonction recherche sans filtre: %d\n", operation_recherche);
        printf("Nombre total d'operations sur la fonction recherche filtre: %d\n", operation_filtre);
        printf("Nombre total d'operations sur la fonction recherche de trie: %d\n", operation_trie);
    }



    return 0;
}
