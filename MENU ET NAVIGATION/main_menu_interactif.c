#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jeu_de_base_couleur.h"
#include "mode_avance.h"
#include "règles.h"
#include "retour_au_menu.h"
#include "partie_local.h"
#include "charger_partie.h"
#include "jeu_difficile.h"
#include "jeu_facile.h"

#define CODE_TAILLE 4
#define NB_COULEURS 6
#define TENTATIVES_MAX 10
#define MODE_FACILE       1
#define MODE_INTERMEDIAIRE 2
#define MODE_DIFFICILE    3
#define MODE_EXPERT       4
#define MODE_PERSO        5

int main() {
    srand(time(NULL));

    int choix_utilisateur;

    while (1) {
        printf("\n\n\n\n\n\n\n\n\n");
        printf("\033[34m         MASTERMIND \n\033[0m");
        printf("  1. Lancer le Mode de Base\n");
        printf("  2. Lancer le Mode Avance \n");
        printf("  3. Lancer le Mode Local \n");
        printf("  4. Afficher les Regles\n");
        printf("  5. Charger derniere partie\n");
        printf("\033[31m  6. Quitter \n\033[0m");
        printf("\033[34m-----------------------------------------\n\033[0m");
        printf("Votre choix : ");
        if (scanf("%d", &choix_utilisateur) != 1) {
            printf("\nErreur : entre un nombre valide.\n");
            while (getchar() != '\n');   // pour eviter la boucle infini sinon marche pas dcp
            attendre_retour_menu();
            continue;
        }
        if (choix_utilisateur>6 || choix_utilisateur<1) {
            printf("\nErreur : entre un nombre valide.\n");
            attendre_retour_menu();
            continue;
        }


        //  Traitement du Choix
        switch (choix_utilisateur) {

            case 1:
                jouer_partie_base();
                break; //

            case 2:
                mode_avance();
                break; // Retourne au menu

            case 3:
                jouer_mode_local();
                break; // Retourne au menu

            case 4:
                afficher_regles();
                break; // Retourne au menu

            case 5: // Charger dernière partie difficile
                charger_partie();
                break;

                case 6:
                printf("\033[31m\nAu revoir. Merci d'avoir joue !\n\n\033[0m");
                return 0; // Quitte le programme

                default:
                printf("\n");
                printf("\033[31m  Choix invalide. Veuillez reessayer.\n\033[0m");

                attendre_retour_menu();
                break;

        }
    }
}