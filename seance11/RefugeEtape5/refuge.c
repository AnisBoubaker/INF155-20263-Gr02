//
// Created by Anis Boubaker on 2026-11-26.
//

#include "refuge.h"

#define INCR_AGRANDISSEMENT 10

Refuge* refuge_creer(int capacite_initiale) {
    Refuge* refuge;

    refuge = (Refuge*)malloc(sizeof(Refuge));
    if (refuge == NULL) {
        return NULL;
    }
    refuge->animaux = (Animal**)malloc(sizeof(Animal*)*capacite_initiale);
    if (refuge->animaux == NULL) {
        free(refuge);
        return NULL;
    }
    refuge->nbre_animaux = 0;
    refuge->capacite = capacite_initiale;
    return refuge;
}

//Libere le refuge et TOUS LES ANIMAUX qu'il contient
void refuge_liberer(Refuge* refuge) {
    for (int i=0; i<refuge->nbre_animaux; i++) {
        animal_liberer(refuge->animaux[i]);
    }
    free(refuge->animaux);
    free(refuge);
}

void refuge_afficher(const Refuge *refuge) {
    printf("Nombre d'animaux: %d / %d\n", refuge->nbre_animaux, refuge->capacite);
    for (int i=0; i<refuge->nbre_animaux; i++) {
        animal_afficher(refuge->animaux[i]);
    }
}

/*
 *Ajouter un animal au refuge.
 *Vérifier d'abord si la capacité du refuge le permet. Sinon, elle doit agrandir la
 *capacité du refuge (agrandir le tableau d'animaux).
 *Elle retourne une valeur vraie si l'animal a bien été ajouté, faux sinon.
 */
int refuge_ajouter(Refuge *refuge, Animal *animal) {
    if (refuge==NULL || animal==NULL) {
        return 0;
    }
    if (refuge->nbre_animaux >= refuge->capacite) {
        Animal **adr_tmp = NULL;
        adr_tmp = (Animal**)realloc(refuge->animaux, (refuge->capacite+INCR_AGRANDISSEMENT)*sizeof(Animal*));
        if (adr_tmp == NULL) {
            return 0;
        }
        refuge->animaux = adr_tmp;
        refuge->capacite += INCR_AGRANDISSEMENT;
    }
    refuge->animaux[ refuge->nbre_animaux ] = animal;
    refuge->nbre_animaux++;
    return 1;
}

int refuge_sauvegarder(const Refuge* refuge, const char *nom_fichier) {
    if (refuge==NULL || nom_fichier==NULL) {
        return 0;
    }
    FILE* fichier = fopen(nom_fichier, "w");
    if (fichier==NULL) {
        return 0;
    }
    fprintf(fichier, "%d\n", refuge->nbre_animaux);
    for (int i=0; i<refuge->nbre_animaux; i++) {
        if (! animal_sauvegarder(refuge->animaux[i], fichier) ) {
            fclose(fichier);
            return 0;
        }
    }
    fclose(fichier);
    return 1;
}

Refuge* refuge_ouvrir(const char* nom_fichier) {
    if (nom_fichier == NULL) {
        return NULL;
    }
    FILE* fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        return NULL;
    }
    int nb_animaux;
    if ( fscanf(fichier, "%d", &nb_animaux) != 1 ) {
        fclose(fichier);
        return NULL;
    }
    Refuge* refuge = refuge_creer(nb_animaux);
    if (refuge == NULL) {
        fclose(fichier);
        return NULL;
    }
    for (int i=0; i<nb_animaux; i++) {
        Animal* animal = animal_ouvrir(fichier);
        if (animal==NULL) {
            fclose(fichier);
            refuge_liberer(refuge);
            return NULL;
        }
        refuge_ajouter(refuge, animal);
    }
    fclose(fichier);
    return refuge;
}







