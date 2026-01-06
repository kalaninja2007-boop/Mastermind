#include <stdio.h>

#define CODE_TAILLE 4
#define NB_COULEURS 6
#define TENTATIVES_MAX 10
#include "retour_au_menu.h"
#include "règles.h"



void afficher_regles() {
    printf("\n\n\n\n\n\n\n\n\n\n\n");
    printf("\033[34m           REGLES DU MASTERMIND          \n\033[0m");
    printf("* BUT DU JEU :\n");
    printf("Deviner un code secret de %d couleurs.\n\n", CODE_TAILLE);

    printf("\033[34m *CONTRAINTES \n\033[0m");
    printf("- Vous avez %d TENTATIVES maximum.\n\n", TENTATIVES_MAX);

    printf("\033[34m *COULEURS DISPONIBLES \n\033[0m");
    printf("- Le code est compose de %d couleurs (1 a %d).\n\n", NB_COULEURS, NB_COULEURS);

    printf("\033[34m *INDICES FOURNIES  \n\033[0m");
    printf("- 1 PION NOIR : 1 couleur est");
    printf("\033[31m correcte \033[0m");
    printf("ET ");
    printf("\033[31m bien placee \n\033[0m");
    printf("- 1 PION BLANC : 1 couleur est");
    printf("\033[31m correcte \033[0m");
    printf("MAIS");
    printf("\033[31m mal placee \n\n\033[0m");

    printf("\033[34m *FIN DE PARTIE \n\033[0m");
    printf("\033[32m-Victoire \033[0m");
    printf(": Vous trouvez le code.\n");
    printf("\033[31m-Defaite \033[0m");
    printf(": Vous epuisez vos %d tentatives.\n", TENTATIVES_MAX);

    attendre_retour_menu();
}