//
// Created by kalan on 02/12/2025.
//

#ifndef UNTITLED2_PARTIE_PERSO_H
#define UNTITLED2_PARTIE_PERSO_H

#define CODE_TAILLE 4


void calculerPions_perso(char code_secret[], char tentative[], int *noirs, int *blancs);
void genererCodeSecret_perso(char code_secret[], int nb_couleurs);


void saisir_tentative_perso(char tentative[],
                            char code_secret[],
                            char historique[][CODE_TAILLE],
                            int historique_noir[],
                            int historique_blanc[],
                            int tour,
                            int nb_couleurs,
                            int tentatives_max,
                            int temps_total);

void reprendre_mode_perso(char code_secret[],
                          char historique[][CODE_TAILLE],
                          int historique_noir[],
                          int historique_blanc[],
                          int tour_depart,
                          int nb_couleurs,
                          int tentatives_max,
                          int temps_total);

void print_couleur(char c);
int choix_couleur();
int choix_tentatives();

#endif //UNTITLED2_PARTIE_PERSO_H