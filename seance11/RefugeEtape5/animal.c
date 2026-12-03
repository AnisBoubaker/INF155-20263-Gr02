//
// Created by Anis Boubaker on 2026-11-26.
//
#include "animal.h"

//Constructeur: créer un animal de façon dynamique
Animal* animal_creer(int id, const char* nom) {
    Animal* nouv_animal = NULL;

    nouv_animal = (Animal*)malloc(sizeof(Animal));
    if (nouv_animal == NULL) {
        return NULL;
    }

    nouv_animal->nom = (char*)malloc(sizeof(char)*(strlen(nom)+1));
    if (nouv_animal->nom == NULL) {
        free(nouv_animal); //Cette allocation a fonctionné! Il faut la libérer d'abord.
        return NULL;
    }
    nouv_animal->id = id;
    strcpy(nouv_animal->espece, "");
    strcpy(nouv_animal->nom, nom);
    nouv_animal->date_naiss.jour = 0;
    nouv_animal->date_naiss.mois = 0;
    nouv_animal->date_naiss.annee = 0;
    nouv_animal->poids = 0;
    nouv_animal->est_disponible = 0;

    return nouv_animal;
}

//Fonction destructeur
void animal_liberer(Animal* animal) {
    free(animal->nom);
    free(animal);
}

void animal_afficher(const Animal* animal) {
    printf("[%d] %s (%s), Ne le: %d/%d/%d, %.2lf Kg, ",
        animal->id,
        animal->nom,
        animal->espece,
        animal->date_naiss.jour,
        animal->date_naiss.mois,
        animal->date_naiss.annee,
        animal->poids);
    switch (animal->est_disponible) {
        case NON_DISPO: printf("Non disponible"); break;
        case DISPO: printf("Disponible"); break;
        case DISPO_URGENCE: printf("Disponible en urgence"); break;
        case DISPO_2SEM: printf("Disponible dans 2 semaines"); break;
        default: printf("Disponibilite inconnue.");
    }
    printf("\n");
}

int animal_sauvegarder(const Animal* animal, FILE* fichier) {
    if (animal==NULL || fichier==NULL) {
        return 0;
    }
    fprintf(fichier, "%d,%s,%s,%d/%d/%d,%.2lf,%d\n",
        animal->id,
        animal->nom,
        animal->espece,
        animal->date_naiss.jour,
        animal->date_naiss.mois,
        animal->date_naiss.annee,
        animal->poids,
        animal->est_disponible
        );
    return 1;
}

Animal* animal_ouvrir(FILE* fichier) {
    if (fichier == NULL) {
        return NULL;
    }
    int id, dispo;
    char nom[2000];
    char espece[2000];
    Date date_naiss;
    double poids;
    int nb_lectures;
    nb_lectures = fscanf(fichier, "%d,%[^,],%[^,],%d/%d/%d,%lf,%d",
        &id,
        nom,
        espece,
        &date_naiss.jour,
        &date_naiss.mois,
        &date_naiss.annee,
        &poids,
        &dispo
        );
    if (nb_lectures!=8) {
        return NULL;
    }
    Animal* animal_lu = animal_creer(id, nom);
    if (animal_lu == NULL) {
        return NULL;
    }
    strcpy(animal_lu->espece, espece);
    animal_lu->date_naiss = date_naiss;
    animal_lu->poids = poids;
    animal_lu->est_disponible = dispo;
    return animal_lu;
}

double** allouer_tableau_nourriture(int nb_mois, int nb_jours) {

}

void liberer_tableau_nourriture(double** tab) {

}