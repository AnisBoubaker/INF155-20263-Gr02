#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int nb_lignes= 3;
    int nb_colonnes = 4;

    int** tab2d = NULL;

    tab2d = (int**)malloc(nb_lignes * sizeof(int*));
    if (tab2d == NULL) {
        printf("Erreur d'allocation.");
        exit(EXIT_FAILURE);
    }
    for (int i=0; i<nb_lignes; i++) {
        //tab2d[i] = (int*)malloc(nb_colonnes * sizeof(int));
        tab2d[i] = (int*)calloc( nb_colonnes, sizeof(int) );
        if (tab2d[i]==NULL) {
            for (int j=0; j<i; j++) { //On libere ceux qui ont fonctionne
                free(tab2d[j]);
            }
            free(tab2d);
            printf("Erreur d'allocation.");
            exit(EXIT_FAILURE);
        }
    }

    // for (int i=0; i<nb_lignes; i++) {
    //     for (int j=0; j<nb_colonnes; j++) {
    //         tab2d[i][j] = (i+5) * j;
    //     }
    // }

    for (int i=0; i<nb_lignes; i++) {
        for (int j=0; j<nb_colonnes; j++) {
            printf("%d\t", tab2d[i][j]);
        }
        printf("\n");
    }

    return 0;
}
