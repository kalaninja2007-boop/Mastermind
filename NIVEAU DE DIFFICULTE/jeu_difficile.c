#include <stdio.h>
#include "retour_au_menu.h"
#include "partie_avance_prereglage.h"
#include "jeu_difficile.h"
#include "sauvegarde.h"
#include <stdlib.h>
#define CODE_TAILLE 4
#define NB_COULEURS 5
#define TENTATIVES_MAX 10

void genererCodeSecret_difficile(char code_secret[]) {
    char couleurs[5] = {'R','J','V','B','G'};
    for (int i = 0; i < CODE_TAILLE; i++) {
        code_secret[i] = couleurs[rand() % NB_COULEURS];
    }
}

//gere tte la saisie de chaque tentative les prblm plus les sauvgarde
void saisir_tentative_couleur_difficile(char tentative[], char code_secret[], char historique[][CODE_TAILLE],
    char historique_noir[], char historique_blanc[], int tour) {
    char couleurs_dispo[NB_COULEURS] = {'R', 'J', 'V', 'B', 'G'};

    while (1) {
        int valide = 1;
        printf("\nAttention, il y a des repetitions !\n");
        printf("Proposez votre code (4 lettres parmi ");
        printf("\033[34mB \033[34m"); // Bleu
        printf("\033[32mV \033[0m"); // Vert
        printf("\033[31mR \033[0m"); // Rouge
        printf("\033[93mJ \033[0m"); // Jaune clair
        printf("\033[90mG \033[0m"); // noir
        printf("sans espace) ou 's' pour sauvegarder : ");

        char entree[100];
        scanf("%s", entree);

        //GESTION DE LA SAUVEGARDE
        if ((entree[0] == 's' || entree[0] == 'S') && entree[1] == '\0') {
            sauvegarder_partie_difficile(code_secret, historique, historique_noir, historique_blanc, tour);
            printf("\nPartie sauvegardee ! Retour au menu.\n");
            attendre_retour_menu();
            tentative[0] = '\0';  // signal pour revenir au menu
            return;
        }

        // Vérif longueur \0 marque la fin de la chaine comme ca si caractere en trop le detecte automatiquement
        if (entree[0] == '\0' || entree[1] == '\0' || entree[2] == '\0' || entree[3] == '\0' || entree[4] != '\0') {
            printf("\033[31mErreur : vous devez entrer exactement 4 caracteres.\033[0m\n");
            continue;
        }

        // Lire les 4 lettres
        for (int i = 0; i < CODE_TAILLE; i++) {
            // convertir majuscule si nécessaire
            if (entree[i] >= 'a' && entree[i] <= 'z')
                tentative[i] = entree[i] - 32; //ici le -32 au lieu d utiliser fct que je connais pas permet de lire maj et min
            else
                tentative[i] = entree[i];

            int trouver = 0;
            for (int j = 0; j < NB_COULEURS; j++) {
                if (tentative[i] == couleurs_dispo[j]) {
                    trouver = 1;
                    break;
                }
            }
            if (!trouver) {
                printf("Erreur : chaque lettre doit etre R, J, V, B, G.\n");
                valide = 0;
            }
        }

        if (valide)
            break;
    }
// une fois que tte les conditions sont passé cest bon on accepte
    printf("\033[34mVotre proposition :\033[0m [ %c %c %c %c ]\n",
           tentative[0], tentative[1], tentative[2], tentative[3]);
}


void calculerPions_difficile(char code_secret[], char tentative[], int *noirs, int *blancs) {
    char codeRestant[CODE_TAILLE];
    char propRestant[CODE_TAILLE];
    int i, j;
    *noirs = 0;
    *blancs = 0;

    // compte les pions noirs
    // On vérif les positions (bien placé = pion noir)
    for (i = 0; i < CODE_TAILLE; i++) {
        if (tentative[i] == code_secret[i]) {
            (*noirs)++;
            // On marque comme utilisées mettant à 0
            // évite de les compter comme pions blanc.
            codeRestant[i] = propRestant[i] = 0;
            // Sinon on stocke  pr étapes 2
        } else {
            codeRestant[i] = code_secret[i];
            propRestant[i] = tentative[i];
        }
    }

    // Compter les blancs
    for (i = 0; i < CODE_TAILLE; i++) {
        // lettre déjà comptée comme noir  on la saute
        if (propRestant[i] == 0) continue;
        for (j = 0; j < CODE_TAILLE; j++) {
            if (codeRestant[j] == 0) continue;
            // Si on trouve la même couleur à une autre position blanc+1
            if (propRestant[i] == codeRestant[j]) {
                (*blancs)++;
                // marque couleur comme utilisée
                // pour éviter doublons
                codeRestant[j] = 0;
                break;
            }
        }
    }
}

// coeur du jeu tt le dérouler est ici
void jouer_mode_difficile() {
    char historique[TENTATIVES_MAX][CODE_TAILLE] = {{0}};
    char historique_blanc[TENTATIVES_MAX] = {0};
    char historique_noir[TENTATIVES_MAX] = {0};

    printf("\033[34m\n\n\n\n\n\n\n      Lancement du Jeu de Base     \n\033[0m");
    printf("\nAu joueur de deviner !\n");

    char code_secret[CODE_TAILLE];
    genererCodeSecret_difficile(code_secret);

    for (int tour = 1; tour <= TENTATIVES_MAX; tour++) {
        char tentative[CODE_TAILLE] = {0};

        saisir_tentative_couleur_difficile(tentative,code_secret,historique,historique_noir,historique_blanc,tour);

        // Si le joueur a sauvegardé et retourne au menu
        if (tentative[0] == '\0') return;

        int noirs = 0, blancs = 0;
        calculerPions_difficile(code_secret, tentative, &noirs, &blancs);

        // Mettre à jour l'historique
        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour - 1][i] = tentative[i];
        historique_noir[tour - 1] = noirs;
        historique_blanc[tour - 1] = blancs;

        // Afficher l'historique
        printf("\n\033[34m Historique des tentatives :\033[0m\n");
        for (int i = 0; i < tour; i++) {
            printf("\033[34m%d\033[0m : [ %c %c %c %c ] \033[32m %d pions noirs(bien place)\033[0m \033[31m%d pions blancs (mal place)\033[0m\n",
                   i + 1, historique[i][0], historique[i][1],
                   historique[i][2], historique[i][3],
                   historique_noir[i], historique_blanc[i]);
        }
        printf("Vous etes a la tentative %d sur %d \n", tour, TENTATIVES_MAX);

        if (noirs == CODE_TAILLE) {
            printf("\033[31mFelicitations ! Vous avez trouve le code en %d tentatives !\n\n\033[0m", tour);
            attendre_retour_menu();
            return;
        }
    }

    printf("\n Vous avez epuise vos %d tentatives.\n", TENTATIVES_MAX);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++) printf("%c ", code_secret[i]);
    attendre_retour_menu();
}

// une fois sauv ds le charger .c nous renvoie ici cest a dire pr reprendre exactement mm derouler que le jeu au dessus juste depuis autre menu
void reprendre_mode_difficile(char code_secret[],
                             char historique[][CODE_TAILLE],
                             char historique_noir[],
                             char historique_blanc[],
                             int tour_depart) {
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n REPRISE DU NIVEAU DIFFICILE");

    int tour = tour_depart;

    // Affichage de l'historique déjà joué
    if (tour > 0) {
        printf("\n\033[34mHistorique des tentatives :\033[0m\n");
        for (int i = 0; i < tour; i++) {
            printf("%d : [ %c %c %c %c ] \033[32m%d noirs\033[0m \033[31m%d blancs\033[0m\n",
                   i + 1,
                   historique[i][0], historique[i][1],
                   historique[i][2], historique[i][3],
                   historique_noir[i], historique_blanc[i]);
        }
    }

    while (tour < TENTATIVES_MAX) {
        char tentative[CODE_TAILLE] = {0};

        // Saisie tentative
        saisir_tentative_couleur_difficile(tentative, code_secret, historique, historique_noir, historique_blanc, tour + 1);

        // Si le joueur sauv retourne au menu
        if (tentative[0] == '\0') return;

        // Calcul des pions
        int noirs = 0, blancs = 0;
        calculerPions_difficile(code_secret, tentative, &noirs, &blancs);

        // Mettre à jour l'historique pour ce tour
        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour][i] = tentative[i];
        historique_noir[tour] = noirs;
        historique_blanc[tour] = blancs;

        // Affichage complet jusqu'au tour actuel
        printf("\n\033[34m Historique des tentatives :\033[0m\n");
        for (int i = 0; i <= tour; i++) {
            printf("\033[34m%d\033[0m : [ %c %c %c %c ] \033[32m %d pions noirs(bien place)\033[0m \033[31m%d pions blancs (mal place)\033[0m\n",
                   i + 1, historique[i][0], historique[i][1],
                   historique[i][2], historique[i][3],
                   historique_noir[i], historique_blanc[i]);
        }

        printf("Vous etes a la tentative %d sur %d \n", tour + 1, TENTATIVES_MAX);

        if (noirs == CODE_TAILLE) {
            printf("\033[31mFelicitations ! Vous avez trouve le code en %d tentatives !\n\n\033[0m", tour + 1);
            attendre_retour_menu();
            return;
        }

        tour++; // passe au tour suivant
    }

    printf("\nVous avez epuise vos %d tentatives.\n", TENTATIVES_MAX);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++)
        printf("%c ", code_secret[i]);
    attendre_retour_menu();
}


// gcc jeu_de_base_couleur.c main_menu_interactif.c partie_avancé.c Retour_au_menu.c Règles.c -o mastermind