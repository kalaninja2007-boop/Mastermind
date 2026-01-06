#include <stdio.h>
#include "jeu_difficile.h"
#include "charger_partie.h"
#include "jeu_facile.h"
#include "jeu_intermediaire.h"
#include "jeu_expert.h"
#include "partie_perso.h"
#include "retour_au_menu.h"
#include "mode_avance.h"


void charger_partie() {
    int choix_utili;

    while (1) {
        printf("\n");
        printf("\033[34m\n\n\n\n\n\n\n\n\n\n           CHARGER PARTIE \n\033[0m");
        printf("  1. charger derniere partie facile \n");
        printf("  2. charger derniere partie intermediaire  \n");
        printf("  3. charger derniere partie difficile   \n");
        printf("  4. charger derniere partie expert   \n");
        printf("  5. charger derniere partie perso  \n");
        printf("\033[31m  6. RETOUR  \n\033[0m");
        printf("\033[34m-----------------------------------------\n\033[0m");
        printf("Votre choix : ");

        if (scanf("%d", &choix_utili) != 1) {
            printf("\nErreur : entre un nombre valide.\n");
            while (getchar() != '\n'); //permet de gerer les errueur type une lettre au lieu dun chiffre
            attendre_retour_menu();
            continue;
        }

        if (choix_utili < 1 || choix_utili > 6) {
            printf("\nErreur : entre un nombre valide.\n");
            attendre_retour_menu(); // permet de controler les chiffres trop grand
            continue;
        }
// tt ce menu permet de reprendre chaque parti ou on s est arreter si jamais yen a pas ca reprend nul part ca l indique
        switch (choix_utili) {

            case 1: { // Partie facile
                char code_secret[CODE_TAILLE];
                char historique[TENTATIVES_MAX][CODE_TAILLE];
                char historique_noir[TENTATIVES_MAX];
                char historique_blanc[TENTATIVES_MAX];
                int tour = 0;

                if (charger_derniere_partie_facile(code_secret, historique, historique_noir, historique_blanc, &tour)) {
                    printf("Sauvegarde chargee ! Reprise de la partie facile...\n");
                    reprendre_mode_facile(code_secret, historique, historique_noir, historique_blanc, tour);
                } else {
                    printf("Aucune sauvegarde disponible.\n");
                    attendre_retour_menu();
                }
                break;
            }

            case 2: { // Partie intermédiaire
                char code_secret[CODE_TAILLE];
                char historique[TENTATIVES_MAX][CODE_TAILLE];
                char historique_noir[TENTATIVES_MAX];
                char historique_blanc[TENTATIVES_MAX];
                int tour = 0;

                if (charger_derniere_partie_intermediaire(code_secret, historique, historique_noir, historique_blanc, &tour)) {
                    printf("Sauvegarde chargee ! Reprise de la partie intermediaire...\n");
                    reprendre_mode_intermediaire(code_secret, historique, historique_noir, historique_blanc, tour);
                } else {
                    printf("Aucune sauvegarde disponible.\n");
                    attendre_retour_menu();
                }
                break;
            }

            case 3: { // Partie difficile
                char code_secret[CODE_TAILLE];
                char historique[TENTATIVES_MAX][CODE_TAILLE];
                char historique_noir[TENTATIVES_MAX];
                char historique_blanc[TENTATIVES_MAX];
                int tour = 0;

                if (charger_derniere_partie_difficile(code_secret, historique, historique_noir, historique_blanc, &tour)) {
                    printf("Sauvegarde chargee ! Reprise de la partie difficile...\n");
                    reprendre_mode_difficile(code_secret, historique, historique_noir, historique_blanc, tour);
                } else {
                    printf("Aucune sauvegarde disponible.\n");
                    attendre_retour_menu();
                }
                break;
            }

            case 4: { // Partie expert
                char code_secret[CODE_TAILLE];
                char historique[TENTATIVES_MAX][CODE_TAILLE];
                char historique_noir[TENTATIVES_MAX];
                char historique_blanc[TENTATIVES_MAX];
                int tour = 0;

                if (charger_derniere_partie_expert(code_secret,historique,historique_noir,historique_blanc,&tour)) {
                    printf("Sauvegarde chargee ! Reprise de la partie expert...\n");
                    reprendre_mode_expert(code_secret,historique,historique_noir,historique_blanc,tour);
                } else {
                    printf("Aucune sauvegarde disponible.\n");
                    attendre_retour_menu();
                }
                break;
            }

            case 5: { // Partie Personnalisée
                char code_secret[CODE_TAILLE];
                char historique[25][CODE_TAILLE];
                int historique_noir[25];
                int historique_blanc[25];
                int tour = 0;
                int nb_couleurs = 0;
                int tentatives_max = 0;
                int temps_total = 0;

                if (charger_partie_perso(code_secret,historique,historique_noir,historique_blanc,&tour,&nb_couleurs,&tentatives_max,&temps_total)){
                    printf("Sauvegarde chargee ! Reprise de la partie personnalisee...\n");
                    reprendre_mode_perso(code_secret,historique,historique_noir,historique_blanc,tour,nb_couleurs,tentatives_max,temps_total);
                }
                else
                {
                    printf("Aucune sauvegarde disponible. Lancement d'une nouvelle partie.\n");
                    jouer_mode_perso();
                }

                break;
            }

            case 6: // Retour au menu précédent
                return;

            default:
                printf("\033[31mChoix invalide. Veuillez reessayer.\n\033[0m");
                attendre_retour_menu();
                break;
        }
    }
}


// ensemble des fct permettant de charger les parties pr chaque niveau de difficulter

int charger_derniere_partie_difficile(char code_secret[],
                                      char historique[][CODE_TAILLE],
                                      char historique_noir[],
                                      char historique_blanc[],
                                      int *tour) {
    FILE *f = fopen("sauvegarde_difficile.txt", "r");
    if (!f) return 0; // pas de sauvegarde

    fscanf(f, "%d", tour);

    for (int i = 0; i < CODE_TAILLE; i++)
        fscanf(f, " %c", &code_secret[i]);

    for (int t = 0; t < *tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fscanf(f, " %c", &historique[t][i]);
        fscanf(f, " %d %d", &historique_noir[t], &historique_blanc[t]);
    }

    fclose(f);
    return 1;
} //assez simple ca reprend juste les donnees du fichiers texte ou ca a garder quand on a sauvegarder


int charger_derniere_partie_facile(char code_secret[],
                                   char historique[][CODE_TAILLE],
                                   char historique_noir[],
                                   char historique_blanc[],
                                   int *tour) {
    FILE *f = fopen("sauvegarde_facile.txt", "r");
    if (!f) return 0; // pas de sauvegarde

    // Lire le tour actuel
    fscanf(f, "%d", tour);

    // Lire le code secret
    for (int i = 0; i < CODE_TAILLE; i++)
        fscanf(f, " %c", &code_secret[i]);

    // Lire l’historique et les pions
    for (int t = 0; t < *tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fscanf(f, " %c", &historique[t][i]);
        fscanf(f, " %d %d", &historique_noir[t], &historique_blanc[t]);
    }

    fclose(f);
    return 1; // succès
}

int charger_derniere_partie_intermediaire(char code_secret[],
                                          char historique[][CODE_TAILLE],
                                          char historique_noir[],
                                          char historique_blanc[],
                                          int *tour) {
    FILE *f = fopen("sauvegarde_intermediaire.txt", "r");
    if (!f) return 0; // pas de sauvegarde

    // Lire le tour actuel
    fscanf(f, "%d", tour);

    // Lire le code secret
    for (int i = 0; i < CODE_TAILLE; i++)
        fscanf(f, " %c", &code_secret[i]);

    // Lire l’historique et les pions
    for (int t = 0; t < *tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fscanf(f, " %c", &historique[t][i]);
        fscanf(f, " %d %d", &historique_noir[t], &historique_blanc[t]);
    }

    fclose(f);
    return 1; // succès
}

int charger_derniere_partie_expert(char code_secret[],
                                   char historique[][CODE_TAILLE],
                                   char historique_noir[],
                                   char historique_blanc[],
                                   int *tour) {
    FILE *f = fopen("sauvegarde_expert.txt", "r");
    if (!f) return 0; // pas de sauvegarde

    // Lire le tour actuel
    fscanf(f, "%d", tour);

    // Lire le code secret
    for (int i = 0; i < CODE_TAILLE; i++)
        fscanf(f, " %c", &code_secret[i]);

    // Lire l’historique et les pions
    for (int t = 0; t < *tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fscanf(f, " %c", &historique[t][i]);
        fscanf(f, " %d %d", &historique_noir[t], &historique_blanc[t]);
    }

    fclose(f);
    return 1; // succès
}
int charger_partie_perso(char code_secret[],
                         char historique[][CODE_TAILLE],
                         int historique_noir[],
                         int historique_blanc[],
                         int *tour,
                         int *nb_couleurs,
                         int *tentatives_max,
                         int *temps_total) {

    FILE *f = fopen("sauvegarde_perso.txt", "r");
    if (!f) return 0;

    fscanf(f, "%d %d %d", tour, nb_couleurs, tentatives_max);
    fscanf(f, "%d", temps_total);

    for (int i = 0; i < CODE_TAILLE; i++)
        fscanf(f, " %c", &code_secret[i]);

    for (int t = 0; t < *tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fscanf(f, " %c", &historique[t][i]);
        fscanf(f, " %d %d", &historique_noir[t], &historique_blanc[t]);
    }

    fclose(f);
    return 1;
}
