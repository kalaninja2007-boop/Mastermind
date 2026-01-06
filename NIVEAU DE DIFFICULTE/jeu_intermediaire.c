#include <stdio.h>
#include "retour_au_menu.h"
#include "partie_avance_prereglage.h"
#include "jeu_intermediaire.h"
#include "sauvegarde.h"
#define CODE_TAILLE 4
#define NB_COULEURS 4
#define TENTATIVES_MAX 15
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void genererCodeSecret_intermediaire(char code_secret[]) {
    char couleurs[NB_COULEURS] = {'R','J','V','B'};
    for (int i = 0; i < CODE_TAILLE; i++) {
        code_secret[i] = couleurs[rand() % NB_COULEURS];
    }
}
void saisir_tentative_couleur_intermediaire(char tentative[], char code_secret[],
                                             char historique[][CODE_TAILLE],
                                             char historique_noir[],
                                             char historique_blanc[],
                                             int tour) {
    char couleurs_dispo[NB_COULEURS] = {'R', 'J', 'V', 'B'}; // Couleurs dispo en intermédiaire

    while (1) {
        int valide = 1;
        printf("\nAttention, il y a des repetitions !\n");
        printf("Proposez votre code (4 lettres parmi ");
        printf("\033[34mB \033[0m"); // Bleu
        printf("\033[32mV \033[0m"); // Vert
        printf("\033[31mR \033[0m"); // Rouge
        printf("\033[93mJ \033[0m"); // Jaune clair
        printf("sans espace) ou 's' pour sauvegarder : ");

        char entree[100];
        scanf("%s", entree);

        //GESTION DE LA SAUVEGARDE
        if ((entree[0] == 's' || entree[0] == 'S') && entree[1] == '\0') {
            sauvegarder_partie_intermediaire(code_secret, historique, historique_noir, historique_blanc, tour);
            printf("\nPartie sauvegardee ! Retour au menu.\n");
            attendre_retour_menu();
            tentative[0] = '\0';  // signal pour revenir au menu
            return;
        }

        // Vérifier la longueur (4 caractères uniquement)
        int longueur = 0;
        while (entree[longueur] != '\0') { // /0 premet de marquer la fin donc si plus du caractere au moins ca va pas marcher ca en attend pile 4
            longueur++;
        }

        if (longueur != 4) {
            printf("\033[31mErreur : vous devez entrer exactement 4 caracteres.\033[0m\n");
            continue;
        }

        // Lire les 4 lettres et vérifier
        for (int i = 0; i < CODE_TAILLE; i++) {
            if (entree[i] >= 'a' && entree[i] <= 'z')
                tentative[i] = entree[i] - 32;  // -32 permet de passer maj en min sinon fct existe mais je la connais pas donc prefere mettre ca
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
                printf("Erreur : chaque lettre doit etre R, J, V ou B.\n");
                valide = 0;
            }
        }

        if (valide)
            break;
    }

    printf("\033[34mVotre proposition :\033[0m [ %c %c %c %c ]\n",
           tentative[0], tentative[1], tentative[2], tentative[3]);
}

void calculerPions_intermediaire(char code_secret[], char tentative[], int *noirs, int *blancs) {
    char codeRestant[CODE_TAILLE];
    char propRestant[CODE_TAILLE];
    int i, j;
    *noirs = 0;
    *blancs = 0;

    // étape 1 on compte les pions noirs
    // On vérif les positions (bien placé = pion noir)
    for (i = 0; i < CODE_TAILLE; i++) {
        if (tentative[i] == code_secret[i]) {
            (*noirs)++;
            // On marque les deux lettres comme utilisées mettant à 0
            // évite de les compter comme pions blanc.
            codeRestant[i] = propRestant[i] = 0;
            // Sinon on stocke les lettres pr étapes 2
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


void jouer_mode_intermediaire() {
    char historique[TENTATIVES_MAX][CODE_TAILLE];
    char historique_blanc[TENTATIVES_MAX];
    char historique_noir[TENTATIVES_MAX];

    printf("\033[34m\n\n\n\n\n\n\n      Lancement du Jeu Intermediaire     \n\033[0m");
    printf("\nAu joueur de deviner !\n");


    char code_secret[CODE_TAILLE];
    genererCodeSecret_intermediaire(code_secret);

    for (int tour = 1; tour <= TENTATIVES_MAX; tour++) {
        char tentative[CODE_TAILLE];

        //Saisie de la tentative
        saisir_tentative_couleur_intermediaire(tentative, code_secret,historique, historique_noir,historique_blanc, tour);

        if (tentative[0] == '\0') return;// permet de retourner au menu apres la sauvegarde

        int noirs, blancs;
        calculerPions_intermediaire(code_secret, tentative, &noirs, &blancs);

        // Mise à jour de l'historique
        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour - 1][i] = tentative[i];

        historique_noir[tour - 1] = noirs;
        historique_blanc[tour - 1] = blancs;

        // Affichage de l'historique
        printf("\n\033[34m Historique des tentatives :\033[0m\n");
        for (int i = 0; i < tour; i++) {
            printf("\033[34m%d\033[0m : [ %c %c %c %c ] "
                   "\033[32m%d pions noirs(bien place)\033[0m "
                   "\033[31m%d pions blancs (mal place)\033[0m\n",
                   i + 1,
                   historique[i][0], historique[i][1],
                   historique[i][2], historique[i][3],
                   historique_noir[i], historique_blanc[i]);
        }

        printf("Vous etes a la tentative %d sur %d \n", tour, TENTATIVES_MAX);

        // Si le code est trouvé
        if (noirs == CODE_TAILLE) {
            printf("\033[31mFelicitations ! Vous avez trouvé le code en %d tentatives !\n\n\033[0m", tour);
            printf("\033[34m1.\033[0m Rejouer \n\033[34m2.\033[0m Retour au choix de difficulte \n\033[34m3.\033[0m Quitter le jeu \n\n");
            printf("Votre choix : ");

            int fin = 0;
            while (fin != 1 && fin != 2 && fin != 3) {
                scanf("%d", &fin);
                if (fin != 1 && fin != 2 && fin != 3) {
                    printf("\033[31mTouche invalide. Reessayez : \033[0m");
                }
            }

            if (fin == 1) {
                srand(time(NULL));
                tour = 0;
                genererCodeSecret_intermediaire(code_secret);
                continue; // recommence la boucle
            }
            if (fin == 2) return; // retour menu
            if (fin == 3) exit(0); // quitter
        }
    }

    printf("\nVous avez épuisé vos %d tentatives.\n", TENTATIVES_MAX);
    printf("Le code secret était : ");
    for (int i = 0; i < CODE_TAILLE; i++) {
        printf("%c ", code_secret[i]);
    }
    printf("\n");

    attendre_retour_menu();
}

// premet de reprendre apres sauvegarde chercher depuis chercher depuis charger.c
void reprendre_mode_intermediaire(char code_secret[],
                                  char historique[][CODE_TAILLE],
                                  char historique_noir[],
                                  char historique_blanc[],
                                  int tour_depart) {
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n REPRISE DU MODE INTERMEDIAIRE\n");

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

        // Saisie de la tentative avec possibilité de sauvegarder
        saisir_tentative_couleur_intermediaire(tentative, code_secret, historique,
                                               historique_noir, historique_blanc, tour + 1);

        // Si le joueur a sauvegardé et retourne au menu
        if (tentative[0] == '\0') return;

        // Calcul des pions
        int noirs = 0, blancs = 0;
        calculerPions_intermediaire(code_secret, tentative, &noirs, &blancs);

        // Mettre à jour l'historique pour ce tour
        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour][i] = tentative[i];
        historique_noir[tour] = noirs;
        historique_blanc[tour] = blancs;

        // Affichage complet de l'historique jusqu'au tour actuel
        printf("\n\033[34m Historique des tentatives :\033[0m\n");
        for (int i = 0; i <= tour; i++) {
            printf("\033[34m%d\033[0m : [ %c %c %c %c ] "
                   "\033[32m%d pions noirs\033[0m "
                   "\033[31m%d pions blancs\033[0m\n",
                   i + 1,
                   historique[i][0], historique[i][1],
                   historique[i][2], historique[i][3],
                   historique_noir[i], historique_blanc[i]);
        }

        printf("Vous etes a la tentative %d sur %d\n", tour + 1, TENTATIVES_MAX);

        // Victoire
        if (noirs == CODE_TAILLE) {
            printf("\033[32mFelicitations ! Vous avez trouve le code en %d tentatives !\033[0m\n", tour + 1);
            attendre_retour_menu();
            return;
        }

        tour++; // Passe au tour suivant
    }

    // Si toutes les tentatives sont épuisées
    printf("\nVous avez epuise vos %d tentatives.\n", TENTATIVES_MAX);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++)
        printf("%c ", code_secret[i]);
    printf("\n");

    attendre_retour_menu();
}


// gcc jeu_de_base_couleur.c main_menu_interactif.c partie_avancé.c Retour_au_menu.c Règles.c -o mastermind