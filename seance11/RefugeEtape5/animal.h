//
// Created by Anis Boubaker on 2026-11-26.
//

#ifndef REFUGEETAPE2_ANIMAL_H
#define REFUGEETAPE2_ANIMAL_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct date {
    int jour;
    int mois;
    int annee;
} Date;

typedef enum Disponibilite {
    NON_DISPO,
    DISPO,
    DISPO_URGENCE,
    DISPO_2SEM
} Disponibilite;

typedef struct animal {
    int id;
    char *nom;
    char espece[20];
    Date date_naiss;
    double poids;
    Disponibilite est_disponible;
    //double nourriture[12][31];
    double** nourriture; //Tableau 2D dynamique de doubles
} Animal;


Animal* animal_creer(int id, const char* nom);
void animal_liberer(Animal* animal);
void animal_afficher(const Animal* animal);
int animal_sauvegarder(const Animal* animal, FILE* fichier);
Animal* animal_ouvrir(FILE* fichier);


#endif //REFUGEETAPE2_ANIMAL_H
