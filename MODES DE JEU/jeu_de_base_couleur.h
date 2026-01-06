
#ifndef MENU
#define MENU

#define CODE_TAILLE 4

#ifndef NB_COULEURS
#define NB_COULEURS 6
#endif

#define TENTATIVES_MAX 10

void jouer_partie_base();
void calculerPions(char code_secret[], char tentative[], int *noirs, int *blancs);
void genererCodeSecret(char code_secret[]);
void saisir_tentative_couleur(char tentative[]);

#endif
