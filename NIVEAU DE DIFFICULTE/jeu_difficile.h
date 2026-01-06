//
// Created by kalan on 01/12/2025.
//

#ifndef UNTITLED2_JEU_DIFFICILE_H
#define UNTITLED2_JEU_DIFFICILE_H

#define CODE_TAILLE 4

#ifndef NB_COULEURS //permet de pas interferer avec les autres define des autres mode de difficulter
#define NB_COULEURS 5
#endif

#ifndef TENTATIVES_MAX
#define TENTATIVES_MAX 10
#endif

void calculerPions_difficile(char code_secret[], char tentative[], int *noirs, int *blancs);
void genererCodeSecret_difficile(char code_secret[]);
void saisir_tentative_couleur_difficile(char tentative[], char code_secret[], char historique[][CODE_TAILLE],
    char historique_noir[], char historique_blanc[], int tour);
void reprendre_mode_difficile(char code_secret[],char historique[][CODE_TAILLE],char historique_noir[],char historique_blanc[],
                             int tour_depart);

#endif // UNTITLED2_JEU_DIFFICILE_H
