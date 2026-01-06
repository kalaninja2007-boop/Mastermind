//
// Created by kalan on 01/12/2025.
//

#ifndef UNTITLED2_MODE_DE_JEU_H
#define UNTITLED2_MODE_DE_JEU_H
#define CODE_TAILLE 4

#ifndef NB_COULEURS
#define NB_COULEURS 3
#endif

#ifndef TENTATIVES_MAX
#define TENTATIVES_MAX 20
#endif



void calculerPions_facile(char code_secret[], char tentative[], int *noirs, int *blancs);
void genererCodeSecret_facile(char code_secret[]);
void saisir_tentative_couleur_facile(char tentative[],char code_secret[],char historique[][CODE_TAILLE],char historique_noir[],char historique_blanc[],
    int tour);


void reprendre_mode_facile(char code_secret[],char historique[][CODE_TAILLE],char historique_noir[],char historique_blanc[],
                           int tour_depart);
#endif //UNTITLED2_MODE_DE_JEU_H