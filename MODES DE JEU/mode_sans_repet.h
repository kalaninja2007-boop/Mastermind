//
// Created by kalan on 03/01/2026.
//

#ifndef UNTITLED2_MODE_SANS_REPET_H
#define UNTITLED2_MODE_SANS_REPET_H
#ifndef MODE_SANS_REPET_H
#define MODE_SANS_REPET_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define CODE_TAILLE 4


void print_couleur_sr(char c);
int choix_timer_sr();
int timer_ecoule_sr(time_t debut, int temps_total);
int choix_couleur_sr();
int choix_tentatives_sr();
void genererCodeSecret_sr(char code_secret[], int nb_couleurs);
void saisir_tentative_sr(char tentative[], int nb_couleurs);
void calculerPions_sr(char code_secret[], char tentative[], int *noirs, int *blancs);
void jouer_mode_perso_sans_repetition();

#endif // MODE_SANS_REPET_H

#endif //UNTITLED2_MODE_SANS_REPET_H