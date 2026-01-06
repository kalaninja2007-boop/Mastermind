#ifndef CHARGER_PARTIE_H
#define CHARGER_PARTIE_H
//ensemble des fct du .c
void charger_partie();
int charger_derniere_partie_difficile(char code_secret[],
                                      char historique[][CODE_TAILLE],
                                      char historique_noir[],
                                      char historique_blanc[],
                                      int *tour);
int charger_derniere_partie_facile(char code_secret[],
                                   char historique[][CODE_TAILLE],
                                   char historique_noir[],
                                   char historique_blanc[],
                                   int *tour);

int charger_derniere_partie_intermediaire(char code_secret[],
                                          char historique[][CODE_TAILLE],
                                          char historique_noir[],
                                          char historique_blanc[],
                                          int *tour);
int charger_derniere_partie_expert(char code_secret[],
                                   char historique[][CODE_TAILLE],
                                   char historique_noir[],
                                   char historique_blanc[],
                                   int *tour);
int charger_partie_perso(char code_secret[],
                                  char historique[][CODE_TAILLE],
                                  int historique_noir[],
                                  int historique_blanc[],
                                  int *tour,
                                  int *nb_couleurs,
                                  int *tentatives_max,
                                  int *temps_total);

#endif
