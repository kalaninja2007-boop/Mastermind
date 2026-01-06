#include <stdio.h>
#define CODE_TAILLE 4
#define NB_COULEURS 6
#define TENTATIVES_MAX 10
#include <stdlib.h>

void attendre_retour_menu() {
    int retour = 1;
    printf("\nAppuyez sur 0 (zero) pour retourner au menu : ");

    while (retour != 0) {

        if (scanf("%d", &retour) != 1) {
            printf("Entree invalide. Appuyez sur 0 pour retourner : ");
            while (getchar() != '\n'); //permet de gerer les mauvaises saisie
            continue;
        }

        if (retour != 0) {
            printf("Touche invalide. Appuyez sur 0 pour retourner : ");
        }
    }
}
