#include "retour_au_menu.h"
#include "partie_local.h"
#define CODE_TAILLE 4

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void print_couleur_local(char c) {
    switch (c) {
        case 'R': printf("\033[31mR\033[0m"); break;
        case 'J': printf("\033[33mJ\033[0m"); break;
        case 'V': printf("\033[32mV\033[0m"); break;
        case 'B': printf("\033[34mB\033[0m"); break;
        case 'G': printf("\033[35mG\033[0m"); break;
        case 'M': printf("\033[95mM\033[0m"); break;
        case 'C': printf("\033[36mC\033[0m"); break;
        case 'N': printf("\033[90mN\033[0m"); break;
        default: printf("%c", c); break;
    }
}

int choix_timer_local() {
    char rep;
    int temps = 0;

    while (1) { // boucle jusqu'à ce qu'on ait 'o' ou 'n'
        printf("Voulez-vous activer un chronometre par tentative ? (o/n) : ");
        scanf(" %c", &rep);
        while (getchar() != '\n'); //getchar premet de refuser les truc invalide

        if (rep == 'o') {
            // demander le temps
            do {
                printf("Combien de secondes par tentative ? (25 a 250) : ");
                if (scanf("%d", &temps) != 1) {
                    while (getchar() != '\n'); //tjrs permet de verif
                    temps = 0;
                }
                if (temps < 25 || temps > 250) {
                    printf("Erreur : choisissez un temps entre 25 et 250 secondes.\n");
                }
            } while (temps < 25 || temps > 250);
            while (getchar() != '\n');
            return temps; // on sort avec le temps choisi
        }
        else if (rep == 'n') {
            return 0; // pas de chronometre
        }
        else {
            printf("Réponse invalide ! Entrez 'o' ou 'n'.\n");
        }
    }
}


int timer_ecoule_local(time_t debut, int temps_total) {
    return (time(NULL) - debut) >= temps_total;
}

int choix_couleur_local() {
    int nb;
    do {
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\033[34m LANCEMENT PARTIE PERSO \n\n\n\033[0m Combien de couleurs voulez-vous utiliser (2 a 8) ? ");
        if (scanf("%d", &nb) != 1) {
            while (getchar() != '\n');
            nb = 0;
        }
        if (nb < 2 || nb > 8)
            printf("Erreur : choisissez un nombre entre 2 et 8.\n");
    } while (nb < 2 || nb > 8);
    while (getchar() != '\n');

    printf("\nVous jouerez avec %d couleurs : ", nb);
    char couleurs[8] = {'R','J','V','B','G','M','C','N'};
    for (int i = 0; i < nb; i++) {
        print_couleur_local(couleurs[i]);
        printf(" ");
    }
    printf("\n\n");
    return nb;
}

int choix_tentatives_local() {
    int t = 0;
    do {
        printf("Combien de tentatives voulez-vous ? (1 a 25) : ");
        if (scanf("%d", &t) != 1) {
            while (getchar() != '\n');
            t = 0;
        }
        if (t < 1 || t > 25)
            printf("Erreur : choisissez entre 1 et 25 tentatives.\n");
    } while (t < 1 || t > 25);
    while (getchar() != '\n');

    printf("\nVous jouerez avec %d tentatives !\n\n", t);
    return t;
}

void saisir_code_secret_local(char code_secret[], int nb_couleurs) {
    char couleurs_dispo[8] = {'R','J','V','B','G','M','C','N'}; // toutes les couleurs possibles
    while (1) {  // boucle jusqu'à ce que le code soit valide
        int valide = 1;  // on suppose que la saisie est correcte
        // instructions pour le joueur 1
        printf("\nJoueur 1, saisissez le code secret (%d lettres parmi ", CODE_TAILLE);
        for (int i = 0; i < nb_couleurs; i++) {
            print_couleur_local(couleurs_dispo[i]);
            printf(" ");
        }
        printf(") : ");
        char entree[100];
        scanf("%s", entree);
        while (getchar() != '\n');

        // vérifier la longueur
        int longueur = 0;
        while (entree[longueur] != '\0') longueur++;  // compter les caractères
        if (longueur != CODE_TAILLE) {
            printf("\033[31mErreur : vous devez entrer exactement %d caracteres.\033[0m\n", CODE_TAILLE);
            continue;  // redemander la saisie
        }

        // parcourir chaque caractère pour le convertir en majuscule et vérifier
        for (int i = 0; i < CODE_TAILLE; i++) {
            // convertir minuscule en majuscule si besoin
            if (entree[i] >= 'a' && entree[i] <= 'z') {
                code_secret[i] = entree[i] - 32;
            } else {
                code_secret[i] = entree[i];
            }

            // vérifier que la lettre est dans les couleurs disponibles
            int trouver = 0;
            for (int j = 0; j < nb_couleurs; j++) {
                if (code_secret[i] == couleurs_dispo[j]) {
                    trouver = 1; // couleur valide
                    break;
                }
            }
            if (!trouver) {
                printf("Erreur : chaque lettre doit etre parmi les couleurs disponibles.\n");
                valide = 0;  // la saisie n'est pas valide
            }
        }

        if (valide) break;  // si tout est bon, sortir de la boucle
    }

    printf("\033[H\033[J"); // effacer écran pour le joueur 2
}


void saisir_tentative_local(char tentative[], int nb_couleurs) {
    char couleurs_dispo[8] = {'R','J','V','B','G','M','C','N'};
    while (1) {
        int valide = 1;
        printf("\nProposez votre code (4 lettres parmi ");
        for (int i = 0; i < nb_couleurs; i++) {
            print_couleur_local(couleurs_dispo[i]);
            printf(" ");
        }
        printf(") : ");

        char entree[100];
        scanf("%s", entree);
        while (getchar() != '\n');

        if (strlen(entree) != CODE_TAILLE) {
            printf("\033[31mErreur : vous devez entrer exactement 4 caracteres.\033[0m\n");
            continue;
        }

        for (int i = 0; i < CODE_TAILLE; i++) {
            tentative[i] = toupper(entree[i]);
            int trouver = 0;
            for (int j = 0; j < nb_couleurs; j++) {
                if (tentative[i] == couleurs_dispo[j]) {
                    trouver = 1;
                    break;
                }
            }
            if (!trouver) {
                printf("Erreur : chaque lettre doit etre parmi les couleurs disponibles.\n");
                valide = 0;
            }
        }

        if (valide) break;
    }

    printf("\033[34mVotre proposition :\033[0m [ %c %c %c %c ]\n",
           tentative[0], tentative[1], tentative[2], tentative[3]);
}

void calculerPions_local(char code_secret[], char tentative[], int *noirs, int *blancs) {
    char codeRestant[CODE_TAILLE];
    char propRestant[CODE_TAILLE];
    *noirs = *blancs = 0;

    for (int i = 0; i < CODE_TAILLE; i++) {
        if (tentative[i] == code_secret[i]) {
            (*noirs)++;
            codeRestant[i] = propRestant[i] = 0;
        } else {
            codeRestant[i] = code_secret[i];
            propRestant[i] = tentative[i];
        }
    }

    for (int i = 0; i < CODE_TAILLE; i++) {
        if (propRestant[i] == 0) continue;
        for (int j = 0; j < CODE_TAILLE; j++) {
            if (codeRestant[j] == 0) continue;
            if (propRestant[i] == codeRestant[j]) {
                (*blancs)++;
                codeRestant[j] = 0;
                break;
            }
        }
    }
}

void jouer_mode_local() {
    int nb_couleurs = choix_couleur_local();
    int tentatives_max = choix_tentatives_local();
    char code_secret[CODE_TAILLE];
    saisir_code_secret_local(code_secret, nb_couleurs);

    char historique[25][CODE_TAILLE];
    int historique_noir[25];
    int historique_blanc[25];
    int temps_total = choix_timer_local();
    int etat_temps[25];

    printf("\n\n\n\n\n\n\n\n  \033[34mLancement du Mode Personnalise\033[0m\n");

    for (int tour = 1; tour <= tentatives_max; tour++) {
        time_t debut = time(NULL);
        char tentative[CODE_TAILLE];
        saisir_tentative_local(tentative, nb_couleurs);

        if (temps_total > 0 && timer_ecoule_local(debut, temps_total)) {
            printf("\n\033[31mTemps ecoule pendant la tentative !\033[0m\n");
            printf("Votre proposition est quand meme prise en compte.\n\n");
            etat_temps[tour-1] = 0;
        } else {
            etat_temps[tour-1] = 1;
        }

        int noirs, blancs;
        calculerPions_local(code_secret, tentative, &noirs, &blancs);

        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour-1][i] = tentative[i];

        historique_noir[tour-1] = noirs;
        historique_blanc[tour-1] = blancs;

        printf("\n    Historique :\n");
        for (int i = 0; i < tour; i++) {
            printf("\033[34m%d\033[0m : [ %c %c %c %c ] \033[32m%d pions noirs(bien place)\033[0m \033[31m%d pions blancs(mal place)\033[0m ",
                   i+1,
                   historique[i][0], historique[i][1],
                   historique[i][2], historique[i][3],
                   historique_noir[i], historique_blanc[i]);

            if (temps_total > 0) {
                if (etat_temps[i])
                    printf("\033[32m[A TEMPS]\033[0m\n");
                else
                    printf("\033[31m[EN RETARD]\033[0m\n");
            } else {
                printf("\n");
            }
        }

        printf("\n Vous etes a la tentative %d sur %d \n", tour, tentatives_max);

        if (noirs == CODE_TAILLE) {
            printf("Felicitations ! Vous avez trouve le code en %d tentatives !\n\n", tour);
            attendre_retour_menu();
            return;
        }
    }

    printf("\n Vous avez epuise vos %d tentatives.\n", tentatives_max);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++)
        printf("%c ", code_secret[i]);

    attendre_retour_menu();
}
