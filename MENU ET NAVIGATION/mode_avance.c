#include <stdio.h>
#include "retour_au_menu.h"
#include "mode_avance.h"
#include "mode_sans_repet.h"


void mode_avance() {

    int choix_utilisateure;

    while (1) {


        printf("\n");
        printf("\033[34m \n\n\n\n\n\n\n\n\n\n           MODE AVANCE \n\033[0m");
        printf("  1. Choisir le niveau (pre-reglages)\n");
        printf("  2. Niveau personnalise \n");
        printf("  3. BONUS : Niveau sans repetition \n");
        printf("\033[31m  4. RETOUR  \n\033[0m");
        printf("\033[34m-----------------------------------------\n\033[0m");
        printf("Votre choix : ");
        if (scanf("%d", &choix_utilisateure) != 1) {
            printf("\nErreur : entre un nombre valide.\n");
            while (getchar() != '\n');   // pour eviter la boucle infini sinon marche pas dcp
            attendre_retour_menu();
            continue;
        }
        if (choix_utilisateure>4 || choix_utilisateure<1) {
            printf("\nErreur : entre un nombre valide.\n");
            attendre_retour_menu();
            continue;
        }

        // choix
        switch (choix_utilisateure) {

            case 1:
                lancer_partie_avancee();
                break; //

            case 2:
                jouer_mode_perso();
                break; // Retourne au menu

            case 3:
                jouer_mode_perso_sans_repetition();
                break;

            case 4:
                printf("\033[31m\nAu revoir. Merci d'avoir joue !\n\n\033[0m");
                return ; // Quitte le programme

            default:
                printf("\n");
                printf("\033[31m  Choix invalide. Veuillez reessayer.\n\033[0m");

                attendre_retour_menu();
                break;
        }
    }
}