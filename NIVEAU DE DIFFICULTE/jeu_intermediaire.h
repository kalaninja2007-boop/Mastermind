#ifndef JEU_INTERMEDIAIRE_H
#define JEU_INTERMEDIAIRE_H

#define CODE_TAILLE 4
#ifndef NB_COULEURS
#define NB_COULEURS 4
#endif

#ifndef TENTATIVES_MAX
#define TENTATIVES_MAX 15
#endif

void genererCodeSecret_intermediaire(char code_secret[]);
void saisir_tentative_couleur_intermediaire(char tentative[], char code_secret[],char historique[][CODE_TAILLE],char historique_noir[],
                                             char historique_blanc[],
                                             int tour);
void calculerPions_intermediaire(char code_secret[], char tentative[], int *noirs, int *blancs);
void jouer_mode_intermediaire();
void reprendre_mode_intermediaire(char code_secret[],char historique[][CODE_TAILLE],char historique_noir[],char historique_blanc[],
                                 int tour_depart);

#endif
