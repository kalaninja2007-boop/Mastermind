#include <stdio.h>
#include "partie_avance_prereglage.h"
#include "retour_au_menu.h"
#include "jeu_expert.h"
#include "sauvegarde.h"
#define CODE_TAILLE 4
#define NB_COULEURS 6
#define TENTATIVES_MAX 5
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void genererCodeSecret_expert(char code_secret[]) {
    char couleurs[NB_COULEURS] = {'R','J','V','B','G','M'};
    for (int i = 0; i < CODE_TAILLE; i++) {
        code_secret[i] = couleurs[rand() % NB_COULEURS];
    }
}

void saisir_tentative_couleur_expert(char tentative[],
                                     char code_secret[],
                                     char historique[][CODE_TAILLE],
                                     char historique_noir[],
                                     char historique_blanc[],
                                     int tour) {
    char couleurs_dispo[NB_COULEURS] = {'R', 'J', 'V', 'B', 'G', 'M'};

    while (1) {
        int valide = 1;
        printf("\nAttention, il y a des repetitions !\n");
        printf("Proposez votre code (4 lettres parmi ");
        printf("\033[33mM \033[0m"); // Marron
        printf("\033[34mB \033[0m"); // Bleu
        printf("\033[32mV \033[0m"); // Vert
        printf("\033[31mR \033[0m"); // Rouge
        printf("\033[93mJ \033[0m"); // Jaune
        printf("\033[90mG \033[0m"); // Gris
        printf("sans espace) ou 's' pour sauvegarder : ");

        char entree[100];
        scanf("%s", entree);

        //SAUVEGARDE
        if ((entree[0] == 's' || entree[0] == 'S') && entree[1] == '\0') {
            sauvegarder_partie_expert(code_secret,historique,historique_noir,historique_blanc,tour);
            printf("\nPartie sauvegardee ! Retour au menu.\n");
            attendre_retour_menu();
            tentative[0] = '\0'; // signal retour menu
            return;
        }

        // Vérifier longueur exacte = 4
        int longueur = 0;
        while (entree[longueur] != '\0') {
            longueur++;
        }
        if (longueur != 4) {
            printf("\033[31mErreur : vous devez entrer exactement 4 caracteres.\033[0m\n");
            continue;
        } // /0 permet de s arreter fin dune ligne donc si les 4 sont fais plus possible den mettre plus ou moins

        // Lire les 4 lettres
        for (int i = 0; i < CODE_TAILLE; i++) {
            if (entree[i] >= 'a' && entree[i] <= 'z') tentative[i] = entree[i] - 32;
            else tentative[i] = entree[i]; //-32 prk evite fct que je connais pas prk ds les norme -32 reviens a la majuscule donc compte les deux

            int trouver = 0;
            for (int j = 0; j < NB_COULEURS; j++) {
                if (tentative[i] == couleurs_dispo[j]) {
                    trouver = 1;
                    break;
                }
            }

            if (!trouver) {
                printf("Erreur : chaque lettre doit etre R, J, V, B, G ou M.\n");
                valide = 0;
                break;
            }
        }

        if (valide)
            break;
    }

    printf("\033[34mVotre proposition :\033[0m [ %c %c %c %c ]\n",
           tentative[0], tentative[1], tentative[2], tentative[3]);
}


void calculerPions_expert(char code_secret[], char tentative[], int *noirs, int *blancs) {
    char codeRestant[CODE_TAILLE];
    char propRestant[CODE_TAILLE];
    int i, j;
    *noirs = 0;
    *blancs = 0;

    //  compte les pions noirs
    // On vérif les positions (bien placé = pion noir)
    for (i = 0; i < CODE_TAILLE; i++) {
        if (tentative[i] == code_secret[i]) {
            (*noirs)++;
            // On marque comme utilisées mettant à 0
            // évite de les compter comme pions blanc.
            codeRestant[i] = propRestant[i] = 0;
            // Sinon  stocke pr étapes 2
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


void jouer_mode_expert() {
    char historique[TENTATIVES_MAX][CODE_TAILLE];
    char historique_blanc[TENTATIVES_MAX];
    char historique_noir[TENTATIVES_MAX];
    printf("\033[34m\n\n\n\n\n\n\n      Lancement du Jeu de Base     \n\033[0m");
    printf("\nAu joueur de deviner !\n");
    char code_secret[CODE_TAILLE];
    genererCodeSecret_expert(code_secret);
    for (int tour = 1; tour <= TENTATIVES_MAX; tour++) {
        char tentative[CODE_TAILLE];
        saisir_tentative_couleur_expert(tentative,code_secret,historique,historique_noir,historique_blanc,tour);

        if (tentative[0] == '\0')
            return;

        int noirs, blancs;
        calculerPions_expert(code_secret, tentative, &noirs, &blancs);

        for (int i = 0; i < CODE_TAILLE; i++) {
            //"tour - 1" = parce que le tableau commence à 0 et tour a 1.
            //historique pr eviter d ecraser celle d avant genre historique 2 cest la deuxieme tentative
            historique[tour-1][i] = tentative[i];
        }

        //"tour - 1" prk le tableau commence à 0.
        // pareil permet de pas afficher la valeur d avant dcp obliger de creer un tableau intermediaire
        historique_noir[tour-1] = noirs;
        historique_blanc[tour-1] = blancs;

        printf("\n\033[34m Historique des tentatives :\033[0m\n");
        for (int i = 0; i < tour; i++) {
            printf("\033[34m%d\033[0m : [ %c %c %c %c ] \033[32m %d pions noirs(bien place)\033[0m \033[31m%d pions blancs (mal place)\033[0m\n",
                i + 1,historique[i][0], historique[i][1],
                historique[i][2], historique[i][3], historique_noir[i], historique_blanc[i]);
        } //historique[i][2] en gros le i cest le tour et [2] le deuxieme chiffre donc historique[2][2] ca renvoie deuxieme chiffre de la deuxieme tenta
        printf("Vous etes a la tentative %d sur %d \n", tour, TENTATIVES_MAX);



        if (noirs == CODE_TAILLE) {
            printf("\033[31mFelicitations ! Vous avez trouve le code en %d tentatives !\n\n\033[0m",tour);
            printf("\033[34m1.\033[0m Rejouer \n\033[34m2.\033[0m Retour au choix de difficulte : \n\033[34m3.\033[0m Quitter le jeu \n\n");
            printf("votre choix : ");
            int fin = 4;
            while (fin != 1 || fin != 2 || fin != 3) {
                scanf("%d", &fin);
                if (fin != 1 && fin != 2 && fin != 3) {
                    printf("\033[31mTouche invalide. Appuyez sur 0 ou 1 : \033[0m");
                }
                if (fin == 1) {
                    srand(time(NULL));
                    tour = 0;
                    genererCodeSecret_expert(code_secret);
                    break;
                }
                if (fin == 2) {
                    return;
                }
                if (fin == 3) {
                    exit(0);
                }

            }

        }
    }
    printf("\n Vous avez epuise vos %d tentatives.\n", TENTATIVES_MAX);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++) {
        printf("%c ", code_secret[i]);
    }

    attendre_retour_menu();

}
// permet de reprendre viens depuis charger.c recup cte fct
void reprendre_mode_expert(char code_secret[],
                           char historique[][CODE_TAILLE],
                           char historique_noir[],
                           char historique_blanc[],
                           int tour_depart) {

    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n REPRISE DU MODE EXPERT\n");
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

        // saisie du tour suivant
        saisir_tentative_couleur_expert(tentative,code_secret,historique,historique_noir,historique_blanc,tour + 1);

        // sauvegarde retour menu
        if (tentative[0] == '\0')
            return;

        int noirs = 0, blancs = 0;
        calculerPions_expert(code_secret, tentative, &noirs, &blancs);

        // stockage à l’indice du tour
        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour][i] = tentative[i];

        historique_noir[tour] = noirs;
        historique_blanc[tour] = blancs;

        // affichage complet jusqu'au tour actuel
        printf("\n\033[34m Historique des tentatives :\033[0m\n");
        for (int i = 0; i <= tour; i++) {
            printf("\033[34m%d\033[0m : [ %c %c %c %c ] "
                   "\033[32m %d pions noirs(bien place)\033[0m "
                   "\033[31m%d pions blancs (mal place)\033[0m\n",
                   i + 1,
                   historique[i][0], historique[i][1],
                   historique[i][2], historique[i][3],
                   historique_noir[i], historique_blanc[i]);
        }

        printf("Vous etes a la tentative %d sur %d\n", tour + 1, TENTATIVES_MAX);


        if (noirs == CODE_TAILLE) {
            printf("\033[32mBravo ! Code trouve en %d tentatives !\033[0m\n", tour + 1);
            attendre_retour_menu();
            return;
        }

        tour++;
    }


    printf("\nVous avez epuise vos %d tentatives.\n", TENTATIVES_MAX);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++)
        printf("%c ", code_secret[i]);

    attendre_retour_menu();
} // rien de compliqué reprend le coeur du jeu la dedans juste en initilalisant le debut la ou on sest arreter


// gcc jeu_de_base_couleur.c main_menu_interactif.c partie_avancé.c Retour_au_menu.c Règles.c -o mastermind