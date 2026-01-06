#include <stdio.h>
#include "jeu_difficile.h"
#include "jeu_facile.h"
#include "sauvegarde.h"
// ensemble des fct or chaque mode servant a sauv tt
void sauvegarder_partie_difficile(char code_secret[],
                                  char historique[][CODE_TAILLE],
                                  char historique_noir[],
                                  char historique_blanc[],
                                  int tour) {
    FILE *f = fopen("sauvegarde_difficile.txt", "w");
    if (!f) {
        printf("Erreur : impossible de sauvegarder la partie.\n");
        return;
    }

    // sauvegarder le tableau
    fprintf(f, "%d\n", tour - 1);

    // sauvegarder le code secret
    for (int i = 0; i < CODE_TAILLE; i++)
        fprintf(f, "%c", code_secret[i]);
    fprintf(f, "\n");

    // sauvegarder l'historique et les pions
    for (int t = 0; t < tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fprintf(f, "%c", historique[t][i]);
        fprintf(f, " %d %d\n", historique_noir[t], historique_blanc[t]);
    }

    fclose(f);
}

void sauvegarder_partie_facile(char code_secret[],
                               char historique[][CODE_TAILLE],
                               char historique_noir[],
                               char historique_blanc[],
                               int tour) {
    FILE *f = fopen("sauvegarde_facile.txt", "w");
    if (!f) {
        printf("Erreur : impossible de sauvegarder la partie.\n");
        return;
    }


    fprintf(f, "%d\n", tour - 1);

    // code secret
    for (int i = 0; i < CODE_TAILLE; i++)
        fprintf(f, "%c", code_secret[i]);
    fprintf(f, "\n");

    // historique
    for (int t = 0; t < tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fprintf(f, "%c", historique[t][i]);
        fprintf(f, " %d %d\n", historique_noir[t], historique_blanc[t]);
    }

    fclose(f);
}

void sauvegarder_partie_intermediaire(char code_secret[],
                                      char historique[][CODE_TAILLE],
                                      char historique_noir[],
                                      char historique_blanc[],
                                      int tour) {
    FILE *f = fopen("sauvegarde_intermediaire.txt", "w");
    if (!f) {
        printf("Erreur : impossible de sauvegarder la partie.\n");
        return;
    }


    fprintf(f, "%d\n", tour - 1);

    // code secret
    for (int i = 0; i < CODE_TAILLE; i++)
        fprintf(f, "%c", code_secret[i]);
    fprintf(f, "\n");

    // historique des tentatives et pions
    for (int t = 0; t < tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fprintf(f, "%c", historique[t][i]);
        fprintf(f, " %d %d\n", historique_noir[t], historique_blanc[t]);
    }

    fclose(f);
}

void sauvegarder_partie_expert(char code_secret[],
                               char historique[][CODE_TAILLE],
                               char historique_noir[],
                               char historique_blanc[],
                               int tour) {
    FILE *f = fopen("sauvegarde_expert.txt", "w");
    if (!f) {
        printf("Erreur : impossible de sauvegarder la partie.\n");
        return;
    }


    fprintf(f, "%d\n", tour - 1);

    // code secret
    for (int i = 0; i < CODE_TAILLE; i++)
        fprintf(f, "%c", code_secret[i]);
    fprintf(f, "\n");

    // historique des tentatives et pions
    for (int t = 0; t < tour; t++) {
        for (int i = 0; i < CODE_TAILLE; i++)
            fprintf(f, "%c", historique[t][i]);
        fprintf(f, " %d %d\n", historique_noir[t], historique_blanc[t]);
    }

    fclose(f);
}

void sauvegarder_partie_perso(char code_secret[],
                              char historique[][CODE_TAILLE],
                              int historique_noir[],
                              int historique_blanc[],
                              int tour,           // dernier tour joué (1-based)
                              int nb_couleurs,
                              int tentatives_max,
                              int temps_total) {

    FILE *f = fopen("sauvegarde_perso.txt", "w");
    if (!f) {
        printf("Erreur : impossible de sauvegarder la partie.\n");
        return;
    }


    fprintf(f, "%d %d %d\n", tour - 1, nb_couleurs, tentatives_max);
    fprintf(f, "%d\n", temps_total);

    // Code secret
    for (int i = 0; i < CODE_TAILLE; i++)
        fprintf(f, "%c", code_secret[i]);
    fprintf(f, "\n");

    // Historique des tentatives et pions
    for (int t = 0; t < tour; t++) {   // seulement les tentatives déjà jouées
        for (int i = 0; i < CODE_TAILLE; i++)
            fprintf(f, "%c", historique[t][i]);
        fprintf(f, " %d %d\n", historique_noir[t], historique_blanc[t]);
    }

    fclose(f);
}
