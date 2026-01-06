//
// Created by kalan on 06/12/2025.
//

#ifndef UNTITLED2_PARTIE_LOCAL_H
#define UNTITLED2_PARTIE_LOCAL_H
#include <time.h>

void jouer_mode_local();
void print_couleur_local(char c);
int choix_timer_local();
int timer_ecoule_local(time_t debut, int temps_total);
int choix_couleur_local();
int choix_tentatives_local();
void saisir_code_secret_local(char code_secret[], int nb_couleurs);
void saisir_tentative_local(char tentative[], int nb_couleurs);
void calculerPions_local(char code_secret[], char tentative[], int *noirs, int *blancs);


#endif //UNTITLED2_PARTIE_LOCAL_H