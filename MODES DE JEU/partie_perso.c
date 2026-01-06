#include <stdio.h>
#include "retour_au_menu.h"
#include "mode_avance.h"
#include "partie_perso.h"
#include "sauvegarde.h"
#define CODE_TAILLE 4

#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void print_couleur(char c) {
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

int choix_timer() {
    char rep;
    int temps = 0;
    int c;
    while ((c = getchar()) != '\n');  // on s'arrête au '\n'

    // demander si on veut activer le chronomètre
    do {
        printf("Voulez-vous activer un chronometre par tentative ? (o/n) : ");
        rep = getchar();


        while ((c = getchar()) != '\n'); // permet de controler le o et le n

        // vérifier que la réponse est valide
        if (rep != 'o' && rep != 'O' && rep != 'n' && rep != 'N')
            printf("Erreur : repondez par 'o' ou 'n'.\n");

    } while (rep != 'o' && rep != 'O' && rep != 'n' && rep != 'N');

    // si le joueur a choisi 'o', demander le temps
    if (rep == 'o' || rep == 'O') {
        do {
            printf("Combien de secondes par tentative ? (25 a 250) : ");
            if (scanf("%d", &temps) != 1) {  // saisie invalide
                temps = 0;
            }

            // vider le buffer après scanf
            while ((c = getchar()) != '\n');

            // vérifier que le temps est dans la plage
            if (temps < 25 || temps > 250)
                printf("Erreur : choisissez un nombre entre 25 et 250.\n");

        } while (temps < 25 || temps > 250);
    }

    return temps;  // renvoyer le temps choisi (0 si non activé)
}


int timer_ecoule(time_t debut, int temps_total) {
    return (time(NULL) - debut) >= temps_total;
}

int choix_couleur() {
    int nb;
    do {
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\033[34m LANCEMENT PARTIE PERSO \n\033[0m \n\n\nCombien de couleurs voulez-vous utiliser (2 a 8) ? ");
        if (scanf("%d", &nb) != 1) { // si ce n’est pas un entier
            while (getchar() != '\n');
            nb = 0; // valeur invalide pour retester
        }

        if (nb < 2 || nb > 8) {
            printf("Erreur : choisissez un nombre entre 2 et 8.\n");
        }
    } while (nb < 2 || nb > 8);

    printf("\nVous jouerez avec %d couleurs : ", nb);

    char couleurs[8] = {'R','J','V','B','G','M','C','N'};
    for (int i = 0; i < nb; i++) {
        print_couleur(couleurs[i]);
        printf(" ");
    }
    printf("\n\n");
    return nb;
}

int choix_tentatives() {
    int t;
    do {
        printf("Combien de tentatives voulez-vous ? (1 a 25) : ");
        if (scanf("%d", &t) != 1) {
            while (getchar() != '\n');
            t = 0;
        }
        if (t < 1 || t > 25) {
            printf("Erreur : choisissez entre 1 et 25 tentatives.\n");
        }
    } while (t < 1 || t > 25);

    printf("\nVous jouerez avec %d tentatives !\n\n", t);
    return t;
}

void genererCodeSecret_perso(char code_secret[], int nb_couleurs) {
    char couleurs[8] = {'R','J','V','B','G','M','C','N'};
    for (int i = 0; i < CODE_TAILLE; i++) {
        code_secret[i] = couleurs[rand() % nb_couleurs];
    }
}

void saisir_tentative_perso(char tentative[],
                            char code_secret[],
                            char historique[][CODE_TAILLE],
                            int historique_noir[],
                            int historique_blanc[],
                            int tour,
                            int nb_couleurs,
                            int tentatives_max,
                            int temps_total) {

    char couleurs_dispo[8] = {'R','J','V','B','G','M','C','N'};

    time_t debut = time(NULL);

    while (1) {
        int valide = 1;

        printf("\nAttention, il y a des repetitions !\n");
        printf("Proposez votre code (4 lettres parmi ");
        for (int i = 0; i < nb_couleurs; i++) {
            print_couleur(couleurs_dispo[i]);
            printf(" ");
        }
        printf("sans espace) ou 's' pour sauvegarder : ");

        char entree[100];
        scanf("%s", entree);

        // SAUVEGARDE
        if ((entree[0] == 's' || entree[0] == 'S') && entree[1] == '\0') {
            sauvegarder_partie_perso(code_secret,historique,historique_noir,historique_blanc,tour - 1,nb_couleurs,tentatives_max,
                                     temps_total);
            printf("\nPartie sauvegardee ! Retour au menu.\n");
            attendre_retour_menu();
            tentative[0] = '\0';
            return;
        }

        if (strlen(entree) != CODE_TAILLE) {
            printf("\033[31mErreur : 4 caracteres requis.\033[0m\n");
            continue;
        }

        for (int i = 0; i < CODE_TAILLE; i++) {
            if (entree[i] >= 'a' && entree[i] <= 'z') {
                tentative[i] = entree[i] - 32;
            } else {
                tentative[i] = entree[i];       // sinon on garde tel quel
            }
            int ok = 0;
            for (int j = 0; j < nb_couleurs; j++) {
                if (tentative[i] == couleurs_dispo[j]) ok = 1;
            }
            if (!ok) {
                valide = 0;
                printf("\033[31mLettre invalide.\033[0m\n");
                break;
            }
        }

        if (valide) break;
    }

    if (temps_total > 0 && timer_ecoule(debut, temps_total)) {
        printf("\033[31mTemps ecoule !\033[0m\n");
    }

    printf("\033[34mVotre proposition :\033[0m [ %c %c %c %c ]\n",
           tentative[0], tentative[1], tentative[2], tentative[3]);
}



void calculerPions_perso(char code_secret[], char tentative[], int *noirs, int *blancs) {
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

void jouer_mode_perso() {
    int nb_couleurs = choix_couleur();
    int tentatives_max = choix_tentatives();

    char code_secret[CODE_TAILLE];
    genererCodeSecret_perso(code_secret, nb_couleurs);

    char historique[25][CODE_TAILLE];
    int historique_noir[25];
    int historique_blanc[25];
    int temps_total = choix_timer(); // chrono par tentative
    int etat_temps[25]; // 1 = a temps, 0 = en retard

    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n \033[34mLancement du Mode Personnalise \033[0m \n");

    for (int tour = 1; tour <= tentatives_max; tour++) {

        time_t debut = time(NULL);

        char tentative[CODE_TAILLE];
        saisir_tentative_perso(tentative,code_secret,historique,historique_noir,historique_blanc,tour + 1,nb_couleurs,tentatives_max,
                               temps_total);

        if (tentative[0] == '\0')
            return;

        // Vérification chrono
        if (temps_total > 0 && timer_ecoule(debut, temps_total)) {
            printf("\n\033[31mTemps ecoule pendant la tentative !\033[0m\n");
            printf("Votre proposition est quand meme prise en compte \n\n");
            etat_temps[tour-1] = 0; // en retard
        } else {
            etat_temps[tour-1] = 1; // a temps
        }

        int noirs, blancs;
        calculerPions_perso(code_secret, tentative, &noirs, &blancs);

        // Sauvegarde de la tentative
        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour-1][i] = tentative[i];

        historique_noir[tour-1] = noirs;
        historique_blanc[tour-1] = blancs;

        // Affichage historique identique à ton interface
        printf("\n    Historique :\n");
        for (int i = 0; i < tour; i++) {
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

        printf("\n Vous etes a la tentative %d sur %d \n", tour, tentatives_max);

        if (noirs == CODE_TAILLE) {
            printf("\033[31mFelicitations ! Vous avez trouve le code en %d tentatives !\n\n\033[0m",tour);
            attendre_retour_menu();
            return;
        }
    }

    printf("\n Vous avez epuise vos %d tentatives.\n", tentatives_max);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++) {
        printf("%c ", code_secret[i]);
    }

    attendre_retour_menu();
}

void reprendre_mode_perso(char code_secret[],
                          char historique[][CODE_TAILLE],
                          int historique_noir[],
                          int historique_blanc[],
                          int tour_depart,
                          int nb_couleurs,
                          int tentatives_max,
                          int temps_total) {

    int tour = tour_depart;
    int etat_temps[25] = {0}; // 1 = A TEMPS, 0 = EN RETARD

    printf("\n\033[34mREPRISE DU MODE PERSONNALISE\033[0m\n");

    // Affichage historique déjà joué (on considère tous les tours précédents A TEMPS par défaut)
    if (tour > 0) {
        printf("\n\033[34mHistorique des tentatives :\033[0m\n");
        for (int i = 0; i < tour; i++) {
            etat_temps[i] = 1; // par défaut
            printf("%d : [ %c %c %c %c ] \033[32m%d noirs\033[0m \033[31m%d blancs\033[0m ",
                   i + 1,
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
    }

    while (tour < tentatives_max) {
        char tentative[CODE_TAILLE] = {0};
        time_t debut = time(NULL);

        saisir_tentative_perso(tentative,
                               code_secret,
                               historique,
                               historique_noir,
                               historique_blanc,
                               tour,
                               nb_couleurs,
                               tentatives_max,
                               temps_total);

        if (tentative[0] == '\0') return;

        int noirs, blancs;
        calculerPions_perso(code_secret, tentative, &noirs, &blancs);

        // Sauvegarde de la tentative
        for (int i = 0; i < CODE_TAILLE; i++)
            historique[tour][i] = tentative[i];
        historique_noir[tour] = noirs;
        historique_blanc[tour] = blancs;

        // Vérification chrono
        if (temps_total > 0 && (time(NULL) - debut) >= temps_total)
            etat_temps[tour] = 0; // EN RETARD
        else
            etat_temps[tour] = 1; // A TEMPS

        // Affichage complet
        printf("\n\033[34mHistorique des tentatives :\033[0m\n");
        for (int i = 0; i <= tour; i++) {
            printf("%d : [ %c %c %c %c ] \033[32m%d noirs\033[0m \033[31m%d blancs\033[0m ",
                   i + 1,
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

        printf("Vous etes a la tentative %d sur %d\n", tour + 1, tentatives_max);

        if (noirs == CODE_TAILLE) {
            printf("\033[32mBravo ! Code trouve !\033[0m\n");
            attendre_retour_menu();
            return;
        }

        tour++;
    }

    printf("\nVous avez epuise vos %d tentatives.\n", tentatives_max);
    printf("Le code secret etait : ");
    for (int i = 0; i < CODE_TAILLE; i++)
        printf("%c ", code_secret[i]);
    attendre_retour_menu();
}

