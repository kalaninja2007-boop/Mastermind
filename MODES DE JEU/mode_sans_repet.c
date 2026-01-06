//
// Mode Mastermind personnalisé sans répétition
//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include "retour_au_menu.h"
#include "mode_sans_repet.h"

#define CODE_TAILLE 4

// Affichage couleur
void print_couleur_sr(char c) {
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

// Lire un entier avec nettoyage du buffer
int lire_entier() {
    int n;
    while (scanf("%d", &n) != 1) {
        while (getchar() != '\n'); // vider buffer
        n = 0;
        printf("Entree invalide, reessayez : ");
    }
    while (getchar() != '\n'); // vider le '\n' restant
    return n;
} // mode fais en dernier dcp nouvelle technoque de protection au lieu de getchar partt pr verif si le truc attendu est taper
// autant en faire une fonction

// Choix du chrono
int choix_timer_sr() {
    char rep;
    int temps = 0;

    do {
        printf("Voulez-vous activer un chronometre par tentative ? (o/n) : ");
        rep = getchar();
        while (getchar() != '\n'); // vider buffer
        if (rep != 'o' && rep != 'O' && rep != 'n' && rep != 'N')
            printf("Erreur : repondez par 'o' ou 'n'.\n"); // de meme ici si le mauvais truc est taper ca le detecte
    } while (rep != 'o' && rep != 'O' && rep != 'n' && rep != 'N');

    if (rep == 'o' || rep == 'O') {
        do {
            printf("Combien de secondes par tentative ? (25 a 250) : ");
            temps = lire_entier();
            if (temps < 25 || temps > 250)
                printf("Erreur : choisissez un nombre entre 25 et 250.\n");
        } while (temps < 25 || temps > 250);
    }

    return temps;
}

// Vérifier si le temps est écoulé
int timer_ecoule_sr(time_t debut, int temps_total) {
    return (time(NULL) - debut) >= temps_total;
}

// Choix du nombre de couleurs
int choix_couleur_sr() {
    int nb;
    do {
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\033[34m MODE SANS REPETITION \033[0m\n\nCombien de couleurs voulez-vous utiliser (2 a 8) ? ");
        nb = lire_entier();
        if (nb < 2 || nb > 8)
            printf("Erreur : choisissez un nombre entre 2 et 8.\n");
    } while (nb < 2 || nb > 8);

    printf("Vous jouerez avec %d couleurs : ", nb);
    char couleurs[8] = {'R','J','V','B','G','M','C','N'};
    for (int i = 0; i < nb; i++) { print_couleur_sr(couleurs[i]); printf(" "); }
    printf("\n\n");
    return nb;
}

// Choix du nombre de tentatives
int choix_tentatives_sr() {
    int t;
    do {
        printf("Combien de tentatives voulez-vous ? (1 a 25) : ");
        t = lire_entier();
        if (t < 1 || t > 25)
            printf("Erreur : choisissez entre 1 et 25 tentatives.\n");
    } while (t < 1 || t > 25);
    printf("Vous jouerez avec %d tentatives !\n\n", t);
    return t;
}

// Génération code secret sans répétition
void genererCodeSecret_sr(char code_secret[], int nb_couleurs) {
    char couleurs[8] = {'R','J','V','B','G','M','C','N'}; // toutes les couleurs possibles
    int indices[8]; // tableau pour mélanger les couleurs

    // mettre 0,1,2,... dans le tableau
    for (int i = 0; i < nb_couleurs; i++)
        indices[i] = i;

    // mélanger le tableau pour que ce soit aléatoire
    for (int i = nb_couleurs - 1; i > 0; i--) {
        int j = rand() % (i + 1); // choisir un nombre au hasard
        int tmp = indices[i];      // échanger les deux valeurs
        indices[i] = indices[j];
        indices[j] = tmp;
    }

    // remplir le code secret avec les couleurs mélangées
    for (int i = 0; i < CODE_TAILLE; i++)
        code_secret[i] = couleurs[indices[i]];
}


// Saisie de tentative sans répétition
void saisir_tentative_sr(char tentative[], int nb_couleurs) {
    char couleurs_dispo[8] = {'R','J','V','B','G','M','C','N'};
    tentative[0] = '\0';

    while (1) {
        int valide = 1;
        printf("Proposez votre code (4 lettres parmi ");
        for (int i = 0; i < nb_couleurs; i++) { print_couleur_sr(couleurs_dispo[i]); printf(" "); }
        printf("sans repetition) : ");

        char entree[100];
        scanf("%s", entree);
        while (getchar() != '\n'); // de meme pour verif les entrees

        int longueur = 0;
        while (entree[longueur] != '\0') {
            longueur++;
        }
        if (longueur != 4) {
            printf("\033[31mErreur : vous devez entrer exactement 4 caracteres.\033[0m\n");
            continue;
        }

        for (int i = 0; i < CODE_TAILLE; i++)
            if (entree[i] >= 'a' && entree[i] <= 'z')
                tentative[i] = entree[i] - 32;  //permet de passer du majuscule au mein sans utiliser fct compliqué
            else
                tentative[i] = entree[i];        // sinon on garde tel quel


        // Vérifier lettres valides et uniques
        for (int i = 0; i < CODE_TAILLE; i++) {
            int ok = 0;
            for (int j = 0; j < nb_couleurs; j++)
                if (tentative[i] == couleurs_dispo[j]) ok = 1;
            if (!ok) { valide = 0; break; }

            for (int j = i+1; j < CODE_TAILLE; j++)
                if (tentative[i] == tentative[j]) { valide = 0; break; }
        }

        if (!valide) { printf("Erreur : lettres invalides ou repetitions detectees.\n"); continue; }
        break;
    }

    printf("Votre proposition : [ %c %c %c %c ]\n",
           tentative[0], tentative[1], tentative[2], tentative[3]);
}

// Calcul des pions
void calculerPions_sr(char code_secret[], char tentative[], int *noirs, int *blancs) {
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

// Fonction principale
void jouer_mode_perso_sans_repetition() {
    srand(time(NULL));

    int nb_couleurs = choix_couleur_sr();
    int tentatives_max = choix_tentatives_sr();
    int temps_total = choix_timer_sr();

    char code_secret[CODE_TAILLE];
    genererCodeSecret_sr(code_secret, nb_couleurs);

    char historique[25][CODE_TAILLE];
    int historique_noir[25];
    int historique_blanc[25];
    int etat_temps[25];

    printf("\nLancement du Mode Personnalise SANS REPETITION\n\n");

    for (int tour = 0; tour < tentatives_max; tour++) {
        time_t debut = time(NULL);

        char tentative[CODE_TAILLE];
        saisir_tentative_sr(tentative, nb_couleurs);

        int noirs, blancs;
        calculerPions_sr(code_secret, tentative, &noirs, &blancs);

        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour][i] = tentative[i];
        historique_noir[tour] = noirs;
        historique_blanc[tour] = blancs;

        if (temps_total > 0 && timer_ecoule_sr(debut, temps_total))
            etat_temps[tour] = 0;
        else
            etat_temps[tour] = 1;

        printf("\nHistorique des tentatives :\n");
        for (int i = 0; i <= tour; i++) {
            printf("\033[34m%d\033[0m : [ %c %c %c %c ] \033[32m%d noirs\033[0m \033[31m%d blancs\033[0m ",
                   i+1,
                   historique[i][0], historique[i][1],
                   historique[i][2], historique[i][3],
                   historique_noir[i], historique_blanc[i]);

            // Ajout de l'état du chrono
            if (temps_total > 0) {
                if (etat_temps[i])
                    printf("\033[32m[A TEMPS]\033[0m\n");
                else
                    printf("\033[31m[EN RETARD]\033[0m\n");
            } else {
                printf("\n");
            }
        }

        printf("Vous etes a la tentative %d sur %d\n", tour + 1, tentatives_max);

        if (noirs == CODE_TAILLE) {
            printf("Felicitations ! Vous avez trouve le code !\n");
            attendre_retour_menu();
            return;
        }
    }

    printf("\nVous avez epuise vos %d tentatives.\n", tentatives_max);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++) printf("%c ", code_secret[i]);
    printf("\n");
    attendre_retour_menu();
}
