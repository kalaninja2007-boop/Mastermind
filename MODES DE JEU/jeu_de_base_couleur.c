#include <stdio.h>
#include "jeu_de_base_couleur.h"
#include "retour_au_menu.h"
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define CODE_TAILLE 4
#define NB_COULEURS 6
#define TENTATIVES_MAX 10

//genere le code secret rand pr aleatoir avc un srand ds le jeu pr que ce soit vrm aleatoire
void genererCodeSecret(char code_secret[]) {
    char couleurs[NB_COULEURS] = {'R','J','V','B','G','M'};
    for (int i = 0; i < CODE_TAILLE; i++) {
        code_secret[i] = couleurs[rand() % NB_COULEURS];
    }
}


void saisir_tentative_couleur(char tentative[]) {
    char couleurs_dispo[NB_COULEURS] = {'R', 'J', 'V', 'B', 'G', 'M'};

    while (1) {
        int valide = 1;
        printf("\nAttention, il y a des repetitions !\n");
        printf("Proposez votre code (4 lettres parmi ");
        printf("\033[33mM \033[0m"); // Marron
        printf("\033[34mB \033[34m"); // Bleu
        printf("\033[32mV \033[0m"); // Vert
        printf("\033[31mR \033[0m"); // Rouge
        printf("\033[93mJ \033[0m"); // Jaune clair
        printf("\033[90mG \033[0m"); //gris
        printf("sans espace) : ");

        //100 au cas ou l utilisateur tape bcp de chiffre
        char entree[100];
        //%s prk lire une chaîne de caractères
        scanf("%s", entree);
        //strln permet de mettre les lettres en chiffre en gros ca compte cmb ya de lettre pr voir si cest 4 cest bon
        if (strlen(entree) != 4) {
            printf("\033[31mErreur : vous devez entrer exactement 4 caracteres.\033[0m\n");
            continue;
        }


        // lire les 4 lettres une par une
        for (int i = 0; i < CODE_TAILLE; i++) {
            //tentative ca devient le entree de haut dessus et en gros le toupper cest pr passer les minuscules en majuscule au cas ou
            tentative[i] = toupper(entree[i]);
            //scanf(" %c", &tentative[i]); // espace avant %c pour ignorer les espaces ou \n
            // vérifier si la lettre est valide
            int trouver = 0;
            for (int j = 0; j < NB_COULEURS; j++) {
                if (tentative[i] == couleurs_dispo[j]) {
                    trouver = 1;
                    break;
                }
            }
            //si la lettre est pas bonne ca veut dire "trouver" est pas passer a 1 dcp on rentre ds cettte boucle
            if (trouver == 0) {
                printf("Erreur : chaque lettre doit etre R, J, V, B, G ou M.\n");
                valide = 0;
            }
        }
        if (valide == 1)
            break;
    }

    printf("\033[34mVotre proposition :\033[0m [ %c %c %c %c ]\n",
           tentative[0], tentative[1], tentative[2], tentative[3]);
}

void calculerPions(char code_secret[], char tentative[], int *noirs, int *blancs) {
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


void jouer_partie_base() {
    char historique[TENTATIVES_MAX][CODE_TAILLE];
    char historique_blanc[TENTATIVES_MAX];
    char historique_noir[TENTATIVES_MAX];
    printf("\033[34m\n\n\n\n\n\n\n      Lancement du Jeu de Base     \n\033[0m");
    printf("\nAu joueur de deviner !\n");
    char code_secret[CODE_TAILLE];
    genererCodeSecret(code_secret);
    for (int tour = 1; tour <= TENTATIVES_MAX; tour++) {
        char tentative[CODE_TAILLE];
        saisir_tentative_couleur(tentative);
        int noirs, blancs;
        calculerPions(code_secret, tentative, &noirs, &blancs);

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
            printf("\033[34m1.\033[0m Rejouer \n\033[34m2.\033[0m Retourner au menu \n\033[34m3.\033[0m Quitter le jeu \n\n");
            printf("votre choix : ");

            int c;
            int fin = 4;
            while (fin != 1 || fin != 2 || fin != 3) {
                if (scanf("%d", &fin) != 1) {  // si ce n'est pas un entier
                    fin = 0;                    // réinitialiser
                    while ((c = getchar()) != '\n');
                    printf("\033[31mTouche invalide. Entrez un chiffre.\033[0m\n");
                    continue;
                }
                if (fin != 1 && fin != 2 && fin != 3) {
                    printf("\033[31mTouche invalide. Appuyez sur 1 2 ou 3 : \033[0m");
                }
                if (fin == 1) {
                    srand(time(NULL));
                    tour = 0;
                    genererCodeSecret(code_secret);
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

// gcc jeu_de_base_couleur.c main_menu_interactif.c partie_avancé.c Retour_au_menu.c Règles.c -o mastermind