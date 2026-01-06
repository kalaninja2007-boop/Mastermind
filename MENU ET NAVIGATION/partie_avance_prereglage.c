#include <stdio.h>
#include "retour_au_menu.h"
#include "partie_avance_prereglage.h"
#include "mode_avance.h"
#define CODE_TAILLE 4
#define NB_COULEURS 6
#define TENTATIVES_MAX 10
void lancer_partie_avancee() {
    int choix_utilisateurs;

    while (1) {


        printf("\n\n\n\n\n\n\n\n\n");
        printf("         \033[34mPRE-REGLAGE\033[0m\n");
        printf("  1. \033[32mmode facile\033[0m (3 couleurs, 20 tentatives)\n");
        printf("  2. \033[33mmode intermediaire\033[0m (4 couleurs, 15 tentatives) \n");
        printf("  3. \033[90mmode difficile\033[0m  (5 couleurs, 10 tentatives)\n");
        printf("  4. \033[35mmode expert\033[0m (6 couleurs, 5 tentatives)\n");
        printf("  5. \033[31mRETOUR \n\033[0m");
        printf("\033[34m-----------------------------------------\n\033[0m");
        printf("Votre choix : ");


        scanf("%d", &choix_utilisateurs);

        // choix diffic
        switch (choix_utilisateurs) {

            case 1:
                jouer_mode_facile();
                break;

            case 2:
                jouer_mode_intermediaire();
                break;

            case 3:
                jouer_mode_difficile();
                break;

            case 4:
                jouer_mode_expert();
                break;


            case 5:
                return ;




            default:
                printf("\n");
                printf("\033[31m  Choix invalide. Veuillez reessayer.\n\033[0m");

                attendre_retour_menu();
                break;
        }
    }
}
// gcc jeu_de_base_couleur.c jeu_difficile.c jeu_expert.c jeu_facile.c jeu_intermediaire.c main_menu_interactif.c PARTIE_AVANCEE_TEST.c Retour_au_menu.c Règles.c -o a