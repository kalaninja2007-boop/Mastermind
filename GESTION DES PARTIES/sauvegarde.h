#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#ifndef CODE_TAILLE
#define CODE_TAILLE 4
#endif

#ifndef NB_COULEURS
#define NB_COULEURS 5
#endif

#ifndef TENTATIVES_MAX
#define TENTATIVES_MAX 10
#endif

void sauvegarder_partie_difficile(char code_secret[], char historique[][CODE_TAILLE],
                                  char historique_noir[], char historique_blanc[], int tour);

void sauvegarder_partie_facile(char code_secret[],
                               char historique[][CODE_TAILLE],
                               char historique_noir[],
                               char historique_blanc[],
                               int tour);

void sauvegarder_partie_intermediaire(char code_secret[],
                                      char historique[][CODE_TAILLE],
                                      char historique_noir[],
                                      char historique_blanc[],
                                      int tour);

void sauvegarder_partie_expert(char code_secret[],
                               char historique[][CODE_TAILLE],
                               char historique_noir[],
                               char historique_blanc[],
                               int tour);
void sauvegarder_partie_perso(char code_secret[],
                              char historique[][CODE_TAILLE],
                              int historique_noir[],
                              int historique_blanc[],
                              int tour,
                              int nb_couleurs,
                              int tentatives_max,
                              int temps_total);

#endif