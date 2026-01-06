//
// Created by kalan on 01/12/2025.
//

#ifndef UNTITLED2_JEU_EXPERT_H
#define UNTITLED2_JEU_EXPERT_H
#define CODE_TAILLE 4
#ifndef NB_COULEURS
#define NB_COULEURS 6
#endif
#ifndef TENTATIVES_MAX
#define TENTATIVES_MAX 5
#endif

void calculerPions_expert(char code_secret[], char tentative[], int *noirs, int *blancs);
void genererCodeSecret_expert(char code_secret[]);
void saisir_tentative_couleur_expert(char tentative[],char code_secret[],char historique[][CODE_TAILLE],char historique_noir[],char historique_blanc[],
                                     int tour);
void reprendre_mode_expert(char code_secret[],char historique[][CODE_TAILLE],char historique_noir[],char historique_blanc[],
                           int tour_depart);



#endif //UNTITLED2_JEU_EXPERT_H